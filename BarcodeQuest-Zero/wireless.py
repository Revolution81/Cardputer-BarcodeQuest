"""Wireless duels over the local Wi-Fi. No internet needed.

Another Cardputer: both repeat the engine's small packet by UDP.
A phone: this device serves one page, and the phone plays as player 2."""
import ctypes as C
import http.server
import json
import pathlib
import secrets
import socket
import struct
import threading
import time
import urllib.parse
import zlib
import numpy as np

PORT = 42101
WEB = 8000
MAGIC = 0x31575142
WIRE = '<IIIIHBBBBBB'
PAGE = pathlib.Path(__file__).resolve().parent / 'phone.html'


def fnv(data):
    h = 2166136261
    for b in data:
        h = ((h ^ b) * 16777619) & 0xffffffff
    return h


def packet(ident, peer, seed, turn, home, pick, flags=0):
    body = struct.pack(WIRE, MAGIC, ident, peer, seed, turn, home, 255, pick, 255, flags, 0)
    return body + struct.pack('<I', fnv(body))


def address():
    """This device's address on the network, without sending anything."""
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
        for probe in ('10.255.255.255', '192.168.255.254'):
            try:
                s.connect((probe, 1))
                ip = s.getsockname()[0]
                if not ip.startswith(('127.', '0.')):
                    return ip
            except OSError:
                pass
    return None


def png(raw, w=320, h=170):
    p = np.frombuffer(raw, '<u2').reshape(h, w)
    rows = np.zeros((h, w*3+1), np.uint8)
    rows[:, 1::3], rows[:, 2::3], rows[:, 3::3] = (p >> 11) << 3, ((p >> 5) & 63) << 2, (p & 31) << 3
    def part(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind+data))
    return (b'\x89PNG\r\n\x1a\n' + part(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0))
            + part(b'IDAT', zlib.compress(rows.tobytes(), 1)) + part(b'IEND', b''))


class Phone:
    """A browser acting as the rival. Web threads only touch this object, never the game."""
    def __init__(self, port):
        self.pin = f'{secrets.randbelow(9000)+1000}'
        self.token = None
        self.wrong = 0
        self.heard = 0
        self.serial = 0
        self.seed = self.home = 0
        self.pick = (-1, 255)
        self.leaving = 0
        self.picture = None
        self.fresh = threading.Condition()
        self.viewer = 0
        self.now = dict(ask=0, gems=0, turn=0, linked=False)
        phone = self

        class Handler(http.server.BaseHTTPRequestHandler):
            timeout = 10

            def log_message(self, *args):
                pass

            def reply(self, data, kind='application/json', status=200):
                if not isinstance(data, bytes):
                    data = json.dumps(data).encode()
                self.send_response(status)
                self.send_header('Content-Type', kind)
                self.send_header('Content-Length', str(len(data)))
                self.send_header('Cache-Control', 'no-store')
                self.end_headers()
                self.wfile.write(data)

            def handle_any(self):
                url = urllib.parse.urlsplit(self.path)
                args = {k: v[0] for k, v in urllib.parse.parse_qs(url.query).items()}
                size = int(self.headers.get('Content-Length') or 0)
                if not 0 <= size <= 4_000_000:
                    return self.reply({}, status=413)
                if url.path == '/' and self.command == 'GET':
                    return self.reply(PAGE.read_bytes(), 'text/html; charset=utf-8')
                if url.path == '/join':
                    return self.reply(*phone.join(args.get('pin', '')))
                if not phone.token or not secrets.compare_digest(args.get('t', '').encode(), phone.token.encode()):
                    return self.reply({}, status=403)
                phone.heard = time.monotonic()
                if url.path == '/frame':
                    return self.reply(png(phone.picture), 'image/png') if phone.picture else self.reply({}, status=404)
                if url.path == '/stream':
                    return phone.stream(self)
                if url.path == '/state':
                    return self.reply(dict(phone.now, picked=phone.pick[0] == phone.now['turn'], summoned=bool(phone.seed)))
                body = self.rfile.read(size)
                if url.path == '/summon':
                    return self.reply(phone.summon(body, args.get('world', '0')))
                if url.path == '/pick':
                    return self.reply(phone.choose(args.get('move', '')))
                if url.path == '/leave':
                    phone.leave()
                    return self.reply({})
                if url.path == '/photo':
                    return self.reply(phone.read_photo(body, args))
                self.reply({}, status=404)

            def do_GET(self):
                try:
                    self.handle_any()
                except ConnectionError:
                    pass  # the phone closed the page
                except (ValueError, OSError) as exc:
                    print('Phone:', exc)
            do_POST = do_GET

        self.server = None
        for number in range(port, port+10):
            try:
                self.server = http.server.ThreadingHTTPServer(('', number), Handler)
                break
            except OSError:
                continue
        if self.server:
            self.server.daemon_threads = True
            self.port = self.server.server_address[1]
            threading.Thread(target=self.server.serve_forever, daemon=True).start()

    def show(self, frame):
        with self.fresh:
            self.picture = frame
            self.fresh.notify_all()

    def stream(self, web):
        """Live view: one endless zlib stream of 8 status bytes plus the pixels that changed."""
        self.viewer = mine = self.viewer + 1  # a newer page replaces an older one
        web.connection.setsockopt(socket.SOL_SOCKET, socket.SO_SNDBUF, 32768)  # late frames are skipped, not queued
        web.connection.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        web.close_connection = True
        web.send_response(200)
        web.send_header('Content-Type', 'application/octet-stream')
        web.send_header('Cache-Control', 'no-store')
        web.end_headers()
        pack = zlib.compressobj(1)
        seen, old = None, np.zeros(320*170, np.uint16)
        while self.server and self.viewer == mine:
            started = time.monotonic()
            with self.fresh:
                self.fresh.wait_for(lambda: self.picture is not seen, 1)
                seen = self.picture
            new = np.frombuffer(seen, np.uint16) if seen else old
            now = self.now
            head = bytes([now['ask'], now['gems'], now['linked'], now.get('busy', False), self.pick[0] == now['turn'], 0, 0, 0])
            web.wfile.write(pack.compress(head+(new ^ old).tobytes())+pack.flush(zlib.Z_SYNC_FLUSH))
            old = new
            self.heard = time.monotonic()
            time.sleep(max(0, .033-(time.monotonic()-started)))

    def join(self, pin):
        if self.wrong >= 10:
            return {'error': 'Too many tries. Reopen the wireless screen on the Cardputer.'}, 'application/json', 403
        if not secrets.compare_digest(pin.encode(), self.pin.encode()):
            self.wrong += 1
            return {'error': 'Wrong code'}, 'application/json', 403
        self.leave()
        self.token = secrets.token_hex(8)
        self.heard = time.monotonic()
        return ({'token': self.token},)

    def leave(self):
        if self.seed:
            self.leaving = 6
        self.seed = 0

    def summon(self, body, world):
        body = body.strip(b'\r\n')
        if not 0 < len(body) <= 8000 or world not in list('012345'):
            return {'error': 'Type a code first'}
        self.leave()
        self.home, self.pick = int(world), (-1, 255)
        self.seed = fnv(body) | 1  # the same rule as every other scan
        return {'ok': True}

    def choose(self, move):
        now = self.now
        ok = move in list('0123') and now['ask'] == (1 if move == '3' else 2) and not (move == '1' and now['gems'] != 3)
        if ok:
            self.pick = (now['turn'], int(move))
        return {'ok': ok}

    def read_photo(self, body, args):
        w, h = int(args.get('w', 0)), int(args.get('h', 0))
        if not (100 <= w <= 2000 and 100 <= h <= 2000) or len(body) != w*h:
            return {'error': 'Could not read that photo'}
        import scanner
        gray = np.frombuffer(body, np.uint8).reshape(h, w)
        for view in (gray, np.ascontiguousarray(gray[::2, ::2]), np.ascontiguousarray(np.rot90(gray))):
            code, _ = scanner.decode(view)
            if code:
                return {'code': code.decode('utf-8', 'replace')}
        return {'error': 'No code found. Fill more of the photo with it.'}

    def packet(self, me):
        """What the phone would send this frame if it were a Cardputer."""
        ident = 0xfffffff0 + self.serial % 15
        if self.leaving:
            self.leaving -= 1
            if not self.leaving:
                self.serial += 1
            return packet(ident, me, 1, 0, 0, 255, 1)
        if not self.seed or time.monotonic()-self.heard > 12:
            return None
        turn = self.now['turn']
        return packet(ident, me, self.seed, turn, self.home, self.pick[1] if self.pick[0] == turn else 255)

    def close(self):
        if self.server:
            server, self.server = self.server, None
            threading.Thread(target=self._stop, args=(server,), daemon=True).start()

    @staticmethod
    def _stop(server):
        server.shutdown()
        server.server_close()


class Wireless:
    def __init__(self, game, broadcast='255.255.255.255', port=PORT, web=WEB):
        self.g, self.broadcast, self.port, self.web = game, broadcast, port, web
        game.wireOut.restype = C.c_void_p
        game.wireIn.argtypes = [C.c_char_p, C.c_int]
        game.wireId.restype = game.wirePeer.restype = C.c_uint32
        game.setWireInfo.argtypes = [C.c_int, C.c_char_p]
        game.setWireless(1)
        self.sock = self.phone = self.friend = None
        self.count = 0

    def open(self):
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        s.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)
        s.setblocking(False)
        try:
            s.bind(('', self.port))
        except OSError as exc:
            print('Wireless:', exc)
        self.sock, self.friend, self.count = s, None, 0
        self.phone = Phone(self.web)

    def describe(self):
        ip = address()
        lines = (f'PHONE {ip}:{self.phone.port}', f'CODE {self.phone.pin}') if ip and self.phone.server else \
                ('CONNECT TO WI-FI FIRST', '') if not ip else ('', '')
        for i, text in enumerate(lines):
            self.g.setWireInfo(i, text.encode())

    def step(self):
        """Once per frame, from the game loop."""
        g = self.g
        if g.wireActive() and not self.sock:
            self.open()
        if not self.sock:
            return
        if g.wireActive() and self.count % 50 == 0:
            self.describe()
        self.count += 1
        for _ in range(40):
            try:
                data, source = self.sock.recvfrom(64)
            except OSError:
                break
            if len(data) == g.wireSize() and g.wireIn(data, len(data)):
                self.friend = source[0]
        if not g.wirePeer():
            self.friend = None
        if self.count % 3 == 0:
            out = g.wireOut()
            if out:
                data = C.string_at(out, g.wireSize())
                # A phone duel is not announced to the network.
                targets = [] if g.wirePeer() >= 0xfffffff0 else [self.broadcast]+([self.friend] if self.friend else [])
                for host in targets:
                    try:
                        self.sock.sendto(data, (host, self.port))
                    except OSError:
                        pass
            elif not g.wireActive():
                self.close()
                return
        if g.wireActive():
            linked = g.wirePeer() >= 0xfffffff0
            self.phone.now = dict(ask=g.wireAsk() if linked else 0, gems=g.wireGems(1), turn=g.wireTurnNow(),
                                  linked=linked, busy=bool(g.wirePeer()) and not linked)
            if not linked:
                self.phone.pick = (-1, 255)
            data = self.phone.packet(g.wireId())
            if data:
                g.wireIn(data, len(data))

    def show(self, frame):
        if self.phone and self.phone.token:
            self.phone.show(frame)

    def close(self):
        if self.sock:
            self.sock.close()
            self.phone.close()
        self.sock = self.phone = None
