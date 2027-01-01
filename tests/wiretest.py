"""Wireless duels between separate copies of the real engines, with bad networks, and a phone."""
import ctypes as C, json, pathlib, random, subprocess, sys, tempfile, time, urllib.error, urllib.request
import numpy as np
root=pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0,str(root/'BarcodeQuest-Zero'))
import wireless
tmp=tempfile.TemporaryDirectory()
where=pathlib.Path(tmp.name)
subprocess.run(['g++','-std=c++17','-O2','-shared','-fPIC','-DZERO','-I'+str(root/'BarcodeQuest-Zero'),'-x','c++','-','-o',where/'zero.so'],input=b'#include "engine/engine.h"\n',check=True)
subprocess.run(['g++','-std=c++17','-O2','-shared','-fPIC','-I'+str(root/'BarcodeQuest-ADV/BarcodeQuestADV'),'-x','c++','-','-o',where/'adv.so'],input=b'#include "engine.h"\n',check=True)
count=0
def device(kind,code,world=0):
    global count
    count+=1;copy=where/f'{count}.so';copy.write_bytes((where/(kind+'.so')).read_bytes())
    g=C.CDLL(str(copy));g.wireOut.restype=g.render.restype=C.c_void_p;g.wireIn.argtypes=[C.c_char_p,C.c_int]
    g.wireId.restype=g.wirePeer.restype=C.c_uint32
    g.randomize(random.getrandbits(31));g.palette(0);g.setWireless(1);g.restoreTheme(world)
    tap(g,'\r'+code+'\rw');assert g.state()==15
    return g
def tap(g,text):
    for k in text:g.press(ord(k))
def out(g):
    p=g.wireOut();return C.string_at(p,g.wireSize()) if p else None
def picture(g,name,w=320,h=170):
    (where/name).write_bytes(wireless.png(C.string_at(g.render(),w*h*2),w,h));return where/name
LOBBY,FIGHT,RESULT,PROFILE=15,5,6,3

def duel(a,b,loss,rng,turns=400):
    """Random play on both sides. Returns the pairs of results seen."""
    queue=[];wins=0;seen=[]
    last=[a.state(),b.state()]
    for frame in range(60000):
        for i,g in enumerate((a,b)):
            g.step()
            if g.state()!=RESULT or rng.random()<.1:
                s=g.state()
                if s in(LOBBY,RESULT):tap(g,'\r')
                elif s==FIGHT and rng.random()<.3:tap(g,rng.choice('aaasd'))
            if frame%3==i%3:
                p=out(g)
                if p:
                    for _ in range(rng.choice((1,1,2))):  # lost, late, repeated and reordered
                        if rng.random()>=loss:queue.append((frame+rng.randrange(0,9),1-i,p))
        for item in [q for q in queue if q[0]<=frame]:
            queue.remove(item);(a,b)[item[1]].wireIn(item[2],len(item[2]))
        for i,g in enumerate((a,b)):
            if g.state()==RESULT and last[i]!=RESULT:seen.append((i,g.wireTurnNow(),g.wireGems(0),g.wireGems(1)))
            last[i]=g.state()
            assert g.state()!=LOBBY or frame<400,('dropped out',frame)
        if len(seen)>=turns:break
    assert len(seen)>=turns
    one=[s[1:] for s in seen if s[0]==0];two=[s[1:] for s in seen if s[0]==1]
    n=min(len(one),len(two));assert n>=turns//2-2 and one[:n]==two[:n],'devices disagree'
    return n
rng=random.Random(5)
for kinds in (('zero','zero'),('zero','adv'),('adv','zero')):
    a,b=device(kinds[0],'1234'),device(kinds[1],'321',world=5)
    n=duel(a,b,.3,rng,60)
print('Wireless: Zero and ADV stay in step, 30% of packets lost')

# leaving, losing the connection, and a third device nearby
a,b,c=device('zero','1234'),device('zero','55'),device('zero','77')
def air(frames,group):
    for _ in range(frames):
        for g in group:
            g.step();p=out(g)
            if p:
                for h in group:
                    if h is not g:h.wireIn(p,len(p))
air(20,(a,b));air(40,(a,b,c))
assert a.wirePeer()==b.wireId() and b.wirePeer()==a.wireId() and not c.wirePeer()
if len(sys.argv)>1:picture(a,'lobby.png').rename(pathlib.Path(sys.argv[1])/'lobby.png')
tap(a,'\r');air(5,(a,b,c));assert a.state()==LOBBY;tap(b,'\r');air(5,(a,b,c));assert a.state()==b.state()==FIGHT
if len(sys.argv)>1:picture(a,'wirefight.png').rename(pathlib.Path(sys.argv[1])/'wirefight.png')
tap(a,'a');air(5,(a,b,c));tap(a,'d')
tap(b,'\x1b');air(5,(a,b));assert b.state()==PROFILE and a.state()==LOBBY and not a.wirePeer()
air(20,(a,c));assert a.wirePeer()==c.wireId()
for _ in range(330):a.step()
assert a.state()==LOBBY and not a.wirePeer()
# junk from the network is ignored
good=out(c);a2=device('zero','9')
for bad in (b'',good[:-1],good+b'x',b'\0'*28,bytes([good[0]^1])+good[1:],good[:20]+b'\x09'+good[21:]):a2.wireIn(bad,len(bad))
for _ in range(20000):
    bad=bytearray(good);bad[rng.randrange(28)]^=1<<rng.randrange(8);a2.wireIn(bytes(bad),28)
assert not a2.wirePeer()
for turn in (0,1,65535):
    for pick in range(256):
        p=wireless.packet(5,a2.wireId(),77,turn,rng.randrange(256),pick);a2.wireIn(p,28);a2.step();tap(a2,'\ra');a2.render()
print('Wireless: leaving, dropouts, a third player and junk packets OK')

# the real sockets and the phone page
import socket
def free():
    with socket.socket() as s:s.bind(('',0));return s.getsockname()[1]
port=free()
a,b=device('zero','1234'),device('zero','321')
ra,rb=(wireless.Wireless(g,'127.255.255.255',port,free()) for g in (a,b))
def run(seconds,done=lambda:False):
    end=time.time()+seconds
    while time.time()<end and not done():
        for g,r in ((a,ra),(b,rb)):
            g.step();r.step();r.show(C.string_at(g.render(),320*170*2))
        time.sleep(.005)
    return done()
assert run(5,lambda:a.wireAsk()==b.wireAsk()==1 and a.wirePeer()==b.wireId()),'no pairing over UDP'
tap(a,'\r');tap(b,'\r');assert run(5,lambda:a.state()==b.state()==FIGHT)
tap(b,'\x1b');run(1);assert a.state()==LOBBY
import threading
stop=False
def loop():
    while not stop:run(.05)
worker=threading.Thread(target=loop);worker.start()
web=f'http://127.0.0.1:{ra.phone.port}'
def call(path,body=None,**args):
    import urllib.parse
    try:
        with urllib.request.urlopen(web+path+'?'+urllib.parse.urlencode(args),data=body,timeout=10) as f:data=f.read()
    except urllib.error.HTTPError as exc:return exc.code
    return json.loads(data) if data[:1]==b'{' else data
def until(f):
    for _ in range(600):
        if f():return True
        time.sleep(.02)
    return False
assert b'PLAYER 2' in call('/')
assert call('/state',t='')==403 and call('/join',b'',pin='0')==403
t=call('/join',b'',pin=ra.phone.pin)['token']
assert call('/summon',b'',t=t,world=0).get('error') and call('/summon',b'5',t=t,world=9).get('error')
assert call('/summon',b'1007',t=t,world=5)['ok']
assert until(lambda:call('/state',t=t)['ask']==1)
assert call('/pick',b'',t=t,move=3)['ok'];tap(a,'\r');assert until(lambda:a.state()==FIGHT)
assert call('/frame',t=t)[:4]==b'\x89PNG'
# the live view: rebuild frames from the changed pixels
import zlib
with urllib.request.urlopen(web+'/stream?t='+t,timeout=10) as f:
    unpack=zlib.decompressobj();raw=b'';began=time.time();wire_bytes=0
    while len(raw)<30*108808:
        piece=f.read1(65536);wire_bytes+=len(piece);raw+=unpack.decompress(piece)
    spent=time.time()-began
view=np.zeros(54400,np.uint16)
for i in range(30):
    part=raw[i*108808:(i+1)*108808];view^=np.frombuffer(part[8:],np.uint16)
assert part[0]==2 and part[2]==1 and part[4]==0
assert (view==np.frombuffer(C.string_at(a.render(),108800),np.uint16)).mean()>.8
assert wire_bytes<30*108808*.25,'stream is too big'
print(f'Live view: {30/spent:.0f} frames a second, {wire_bytes/30/1024:.1f} KB each')
if len(sys.argv)>1:(pathlib.Path(sys.argv[1])/'phoneview.png').write_bytes(call('/frame',t=t))
assert not call('/pick',b'',t=t,move=1)['ok']  # no gems yet
def play():
    for _ in range(3000):
        if a.state()==RESULT:return True
        s=call('/state',t=t)
        if s['ask']==2 and not s['picked']:call('/pick',b'',t=t,move=1 if s['gems']==3 else 0)
        tap(a,'a');time.sleep(.01)
assert play() and until(lambda:call('/state',t=t)['ask']==1)
call('/pick',b'',t=t,move=3);tap(a,'\r');assert until(lambda:a.state()==FIGHT)
call('/leave',b'',t=t);assert until(lambda:a.state()==LOBBY)
# a photo from the phone summons the same creature as the camera
from PIL import Image
sheet=Image.open(root/'BarcodeQuest-Zero/Scanner-test.png').convert('L');w,h=sheet.size
found=call('/photo',sheet.tobytes(),t=t,w=w,h=h);assert found.get('code'),found
assert call('/photo',b'12',t=t,w=500,h=500).get('error')
call('/summon',found['code'].encode(),t=t,world=0);assert until(lambda:call('/state',t=t)['ask']==1)
for _ in range(10):call('/join',b'',pin='1')
assert call('/join',b'',pin=ra.phone.pin)==403  # guessing is locked out
tap(a,'\x1b');assert until(lambda:ra.phone is None)
stop=True;worker.join();rb.close()
time.sleep(.6)
try:call('/');raise SystemExit('page still served after leaving')
except urllib.error.URLError:pass
print('Wireless: UDP pairing and phone player OK')
