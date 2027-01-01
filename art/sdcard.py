"""Pack fusion, evolution and boss art into BarcodeQuest-ADV/sdcard/bq/art.bin for the ADV's microSD card.
16-byte header, then one record per tile: 256 colors (RGB565) and 76x76 color numbers."""
import array, pathlib, re, struct
root = pathlib.Path(__file__).resolve().parent.parent
src = root/'BarcodeQuest-ADV/BarcodeQuestADV'
S = 76
def load(name):
    text = (src/name).read_text()
    return [list(map(int, re.findall(r'\d+', body))) for body in re.findall(r'=\{(.*?)\};', text, re.S)]
fpal, fidx = load('forge.h')
lpal, lidx = load('league.h')
records = []
for t in range(61):
    records.append((fpal[t*256:t*256+256], fidx[t*S*S:(t+1)*S*S]))
for t in range(125):
    rows = []
    for o in range(S*S):
        i = t*4096+(o//S*64//S)*64+(o % S)*64//S
        at = i*6//8
        rows.append(((lidx[at] | lidx[at+1] << 8) >> (i*6 & 7)) & 63)
    records.append((lpal[t*64:t*64+64]+[0]*192, rows))
out = root/'BarcodeQuest-ADV/sdcard/bq/art.bin'
out.parent.mkdir(parents=True, exist_ok=True)
import gzip
extra=gzip.decompress((root/'BarcodeQuest-Zero/fusions.gz').read_bytes())
assert len(extra)==817*(512+S*S)
with out.open('wb') as f:
    f.write(struct.pack('<4sIII', b'BQA1', len(records)+817, S, 0))
    for pal, idx in records:
        assert len(pal) == 256 and len(idx) == S*S
        f.write(array.array('H', pal).tobytes()+bytes(idx))
    f.write(extra)
print(out.stat().st_size, 'bytes,', len(records)+817, 'pictures')
