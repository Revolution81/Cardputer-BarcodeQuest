"""Zero launcher. Uses the same game engine as the ADV."""
import argparse, ctypes as C, os, pathlib, signal, sys, time, threading, json, queue
root=pathlib.Path(__file__).resolve().parent
parser=argparse.ArgumentParser()
parser.add_argument('--dmg',action='store_true')
parser.add_argument('--fullscreen',action='store_true')
parser.add_argument('--fb',nargs='?',const='auto',help='Draw on the built-in LCD. Finds it unless given a path')
parser.add_argument('--scale',type=int,default=1)
parser.add_argument('--test',action='store_true')
args=parser.parse_args()
from build_zero import build
lib=build()
import pygame as pg
import numpy as np
import zero_io
from wireless import Wireless
g=C.CDLL(str(lib))
# Stream directly into the fixed bank. Reading through EOF also checks the gzip CRC.
import gzip
g.artDest.restype=C.c_void_p
art_size=g.artBytes()
with gzip.open(root/'fusions.gz','rb') as bank:
    count=bank.readinto((C.c_uint8*art_size).from_address(g.artDest()))
    if bank.read(1) or not g.useArt(count):
        sys.exit('Incomplete fusion artwork. Run BQ Update again.')
g.render.restype=g.dataPtr.restype=C.c_void_p
g.randomize(int(time.time()*1000)&0x7fffffff)
g.palette(args.dmg)
save=pathlib.Path.home()/'.barcode_quest_eclipse.json'
from products import Matches
slots=('data','pantry','farm','ocean','cyber','jurassic')
g.worldPtr.restype=g.pantryPtr.restype=g.eclipsePtr.restype=C.c_void_p
g.pendingGtin.restype=C.c_char_p
g.takeSeed.restype=C.c_uint32
g.applyMatch.argtypes=[C.c_uint32,C.c_int]
g.archivePtr.restype=C.c_void_p
cache={}
if save.exists() and not args.test:
    try:
        record=json.loads(save.read_text())
        for i,name in enumerate(slots):
            try:
                raw=bytes.fromhex(record.get(name,''))
                if len(raw)==g.dataSize(): C.memmove(g.worldPtr(i),raw,len(raw))
            except (ValueError,TypeError):
                print('Invalid world save',name)
        g.validate()
        try:
            raw=bytes.fromhex(record.get('dex',''))
            if g.archiveFits(len(raw)):
                C.memmove(g.archivePtr(),raw,len(raw))
                if len(raw)!=g.archiveSize():  # older versions cannot read the new size
                    save.with_name(save.name+'.before-update').write_text(json.dumps(record))
        except (TypeError,ValueError):
            print('Invalid Dex record')
        mode=record.get('theme',0)
        if type(mode) is int and 0<=mode<6:g.restoreTheme(mode)
        for key,kind in list(record.get('matches',{}).items())[-128:]:
            if key.isdigit() and 0<int(key)<2**32 and type(kind)==int and 0<=kind<=7:cache[key]=kind
    except (ValueError,KeyError,TypeError,OSError,AttributeError):
        print('Could not read save')
matches=Matches(g,cache)
g.restoreArchive()
def today():
    now=time.localtime()
    return int((time.time()+(now.tm_gmtoff or 0))//86400)
g.setDay(today())
def save_game():
    record={name:C.string_at(g.worldPtr(i),g.dataSize()).hex() for i,name in enumerate(slots)}
    record.update(theme=g.theme(),matches=cache,dex=C.string_at(g.archivePtr(),g.archiveSize()).hex())
    tmp=save.with_suffix('.tmp')
    tmp.write_text(json.dumps(record))
    tmp.replace(save)
if args.fb or args.test: os.environ['SDL_VIDEODRIVER']='dummy'
if args.test:os.environ['SDL_AUDIODRIVER']='dummy'
pg.mixer.pre_init(22050,-16,1,512)
pg.init()
screen=pg.display.set_mode((320*args.scale,170*args.scale),pg.FULLSCREEN if args.fullscreen else 0)
pg.display.set_caption('Barcode Quest')
try:
    scan_font=pg.font.Font(None,17)
except (AttributeError, OSError, pg.error, NotImplementedError):
    scan_font=None
tones={}
if pg.mixer.get_init():
    for i,hz in enumerate([0,640,988,330,130,220,98,1320]):
        if i in (0,3,4,5):continue
        a=np.arange(2200 if i!=1 else 600)
        wave=(np.sign(np.sin(2*np.pi*a*hz/22050))*3000*(1-a/len(a))).astype(np.int16)
        if pg.mixer.get_init()[2]==2: wave=np.stack([wave,wave],1)
        tones[i]=pg.sndarray.make_sound(wave)
g.combatPCM.restype=C.c_void_p
def play_effect(effect):
    if not effect or not tones:
        return
    if effect not in tones:
        ptr=g.combatPCM(effect)
        if not ptr:
            return
        # Copy the transient engine buffer before the next turn.
        pcm=np.frombuffer(C.string_at(ptr,g.combatSize()),dtype=np.int8)
        rate,_,channels=pg.mixer.get_init()
        times=np.arange(round(len(pcm)*rate/g.combatRate()))*(g.combatRate()/rate)
        wave=(np.interp(times,np.arange(len(pcm)),pcm)*112).astype(np.int16)
        if channels==2:
            wave=np.stack([wave,wave],axis=1)
        tones[effect]=pg.sndarray.make_sound(wave)
    tones[effect].play()
results=queue.SimpleQueue()
preview=None
aim_tips=('HOLD 12 INCHES AWAY','FIT BARS BETWEEN MARKS','HOLD STILL','MOVE BACK SLOWLY','AVOID GLARE')
mono=args.dmg
def camera(cancel):
    from scanner import scan
    started=time.monotonic()
    def show(pic):
        global preview
        preview=(cancel,pic,aim_tips[int((time.monotonic()-started)//3)%len(aim_tips)])
    try:
        code=scan(cancel,show)
    except Exception as exc:
        print('Scanner:',exc)
        code=None
    results.put((cancel,code))
g.submitCode.argtypes=[C.c_char_p,C.c_int]
def frame():
    data=bytes((C.c_uint16*54400).from_address(g.render()))
    surface=pg.Surface((320,170),depth=16,masks=(63488,2016,31,0))
    surface.get_buffer().write(data)
    if g.scanning() and preview and preview[0] is job:
        pic=preview[1]
        if mono:
            palette=np.array([[8,28,24],[48,104,72],[144,220,104],[224,252,160]],dtype=np.uint8)
            rgb=palette[pic//64]
        else:
            rgb=np.repeat(pic[:,:,None],3,axis=2)
        view=pg.image.frombuffer(rgb.tobytes(),(pic.shape[1],pic.shape[0]),'RGB')
        if view.get_height()!=144:
            view=pg.transform.scale(view,(192,144))
        rect=view.get_rect(center=(160,74))
        surface.fill((8,28,24) if mono else (7,12,25))
        surface.blit(view,rect)
        ink=(224,252,160) if mono else (255,203,74)
        pg.draw.rect(surface,ink,rect.inflate(2,2),1)
        # Brackets show the priority strip without covering the bars.
        for side in (-1,1):
            x=160+side*(rect.width*11//64)
            for vertical in (-1,1):
                y=74+vertical*18
                for color,width in [((0,0,0),4),(ink,2)]:
                    pg.draw.lines(surface,color,False,[(x-side*9,y),(x,y),(x,y-vertical*7)],width)
        if scan_font:
            label=scan_font.render(preview[2]+'    /    ENTER CANCEL',True,ink)
            surface.blit(label,label.get_rect(center=(160,158)))
    if radio:radio.show(data)
    if args.fb:lcd.show(surface)
    else:
        screen.blit(pg.transform.scale(surface,screen.get_size()),(0,0));pg.display.flip()
job=None
radio=None
if args.test:
    for k in '\r1234\r\rtas':
        g.press(ord(k));g.step();frame()
    assert g.state()==5
    import scanner
    scanner.reader()
    for cue in (3,16,55,175):
        play_effect(cue)
        assert not tones or .63 < tones[cue].get_length() < .65
    pg.quit();sys.exit()
signal.signal(signal.SIGTERM,lambda *_:sys.exit())  # holding ESC on the Zero
keypad=old=None
if args.fb:
    import termios, tty, select
    lock=zero_io.take_screen()
    lcd=zero_io.Screen(args.fb)
    try:keypad=zero_io.Keypad()
    except (OSError,RuntimeError) as exc:print('Keypad:',exc)
    if sys.stdin and sys.stdin.isatty():
        old=termios.tcgetattr(0);tty.setcbreak(0)
    if not keypad and not old:sys.exit('No keyboard available')
clock=pg.time.Clock()
STEP=.04  # the rules run 25 times a second, drawing runs at 50
before=time.monotonic();lag=0
radio=Wireless(g,os.environ.get('BQ_BROADCAST','255.255.255.255'))
job=None
try:
    while True:
        keys=[]
        for event in pg.event.get():
            if event.type==pg.QUIT:sys.exit()
            if event.type==pg.KEYDOWN:
                k={pg.K_LEFT:44,pg.K_RIGHT:47,pg.K_UP:59,pg.K_DOWN:46,pg.K_KP_ENTER:13}.get(event.key,event.key)
                keys.append(ord(event.unicode) if event.unicode else k)
        if keypad:keys.extend(keypad.read(arrows=g.state() in (2,5,9,10)))
        if old and select.select([0],[],[],0)[0]:
            buf=os.read(0,128)
            for a,b in zip(b'ABCD',b';./,'):buf=buf.replace(b'\x1b['+bytes([a]),bytes([b]))
            keys.extend(buf)
        for k in keys:
            if k in (27,96) and g.state()==0 and g.onlineMode()!=2:sys.exit()
            if k in (67,99) and g.state()==0:mono=not mono
            g.press(k)
        if g.scanning() and job is None:
            job=threading.Event()
            threading.Thread(target=camera,args=(job,),daemon=True).start()
        if not g.scanning() and job is not None:job.set();job=None;preview=None
        while not results.empty():
            token,code=results.get()
            if job is token and g.scanning():
                if not code or not g.submitCode(code,len(code)):g.failed()
        if g.state()==0:g.setDay(today())
        now=time.monotonic();lag=min(lag+now-before,STEP*3);before=now
        while lag>=STEP:
            g.step();radio.step();lag-=STEP
        g.setBlend(int(lag/STEP*256))
        if matches.poll() | g.changed():save_game()
        effect=g.audioEvent()
        play_effect(effect)
        frame()
        clock.tick(25 if g.scanning() else 50)  # leave the processor to the barcode reader
finally:
    if job:job.set()
    radio.close()
    if old:termios.tcsetattr(0,termios.TCSADRAIN,old)
    if keypad:keypad.close()
    if args.fb:lcd.close()
    pg.quit()
