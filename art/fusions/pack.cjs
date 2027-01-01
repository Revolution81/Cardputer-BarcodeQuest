// Compile 8x8 magenta sprite sheets into the indexed RGB565 format used by both handhelds.
// "node pack.cjs artin packs" updates changed sheets. Add "finish" to write the game asset.
const fs=require('fs'),run=require('child_process').execFileSync,path=require('path'),zlib=require('zlib');
const [src,out,finish]=process.argv.slice(2);
const root=path.resolve(__dirname,'../..');
fs.mkdirSync(out,{recursive:true});
const side=76, nbytes=512+side*side;
function sheet(file){
 const [w,h]=run('identify',['-format','%w %h',file]).toString().split(' ').map(Number);
 const raw=run('convert',[file,'-alpha','on','-fuzz','30%','-transparent','#ff00ff','-depth','8','rgba:-'],{maxBuffer:3e7});
 const cells=Array.from({length:64},()=>[]),seen=new Uint8Array(w*h);
 for(let p=0;p<w*h;p++){
  if(seen[p]||!raw[p*4+3])continue;
  let q=[p],sx=0,sy=0;seen[p]=1;
  for(let i=0;i<q.length;i++){
   let k=q[i];sx+=k%w;sy+=Math.floor(k/w);
   for(let d of [1,-1,w,-w]){
    let t=k+d;
    if(t>=0&&t<w*h&&!seen[t]&&raw[t*4+3]&&Math.abs(t%w-k%w)<=1){seen[t]=1;q.push(t);}
   }
  }
  if(q.length<30)continue;
  let id=Math.floor(8*sy/q.length/h)*8+Math.floor(8*sx/q.length/w);
  cells[id].push(q);
 }
 let packed=[],preview=Buffer.alloc(side*side*3*64,45);
 for(let id=0;id<64;id++){
  let pixels=cells[id].flat();
  let a=w,b=h,c=0,d=0;
  function bounds(){for(let p of pixels){let x=p%w,y=Math.floor(p/w);a=Math.min(a,x);b=Math.min(b,y);c=Math.max(c,x);d=Math.max(d,y);}}
  bounds();
  if(pixels.length<w*h/64*.12||c-a>1.31*w/8||d-b>1.3*h/8){
   console.log('grid',file,id);
   pixels=[];a=w;b=h;c=d=0;
   for(let y=Math.floor(id/8)*h/8|0;y<((Math.floor(id/8)+1)*h/8|0);y++)
    for(let x=id%8*w/8|0;x<((id%8+1)*w/8|0);x++)if(raw[(y*w+x)*4+3])pixels.push(y*w+x);
   bounds();
  }
  let width=c-a+1,height=d-b+1;
  const input=Buffer.alloc(width*height*4);
  for(let p of pixels)input.writeUInt32LE(raw.readUInt32LE(4*p),4*((Math.floor(p/w)-b)*width+p%w-a));
  const data=run('convert',['-size',width+'x'+height,'-depth','8','rgba:-','-filter','Lanczos','-resize','73x72',
   '-gravity','South','-background','none','-extent','76x76','-channel','A','-threshold','48%','+channel',
   '+dither','-colors','248','-depth','8','rgba:-'],{input});
  const palette=[0],tile=Buffer.alloc(nbytes);
  for(let p=0;p<data.length;p+=4){
   if(data[p+3]<128)continue;
   const col=((data[p]>>3)<<11 | (data[p+1]>>2)<<5 | data[p+2]>>3)||1;
   if(!palette.includes(col))palette.push(col);
   tile[512+p/4]=palette.indexOf(col);
   let j=p/4,x=id%8*side+j%side,y=Math.floor(id/8)*side+Math.floor(j/side);
   data.copy(preview,3*(y*8*side+x),p,p+3);
  }
  if(palette.length<16||palette.length>256)throw Error(file+' '+id);
  palette.forEach((v,i)=>tile.writeUInt16LE(v,2*i));packed.push(tile);
 }
 return [Buffer.concat(packed),Buffer.concat([Buffer.from('P6 608 608 255\n'),preview])];
}
for(let f of fs.readdirSync(src).filter(x=>/^\d\d\.png$/.test(x))){
 const dst=out+'/'+f.slice(0,-4);
 if(fs.existsSync(dst+'.raw')&&fs.statSync(dst+'.raw').mtimeMs>=fs.statSync(src+'/'+f).mtimeMs)continue;
 let [data,preview]=sheet(src+'/'+f);
 fs.writeFileSync(dst+'.raw',data);fs.writeFileSync(dst+'.ppm',preview);
}
if(!finish)process.exit();
const source=fs.readFileSync(root+'/BarcodeQuest-Zero/engine/engine.h','utf8');
const skip=new Set([...source.matchAll(/\{(\d+),(\d+),\d+,"[^"]+","[^"]+"\}/g)].map(m=>[+m[1],+m[2]].sort((a,b)=>a-b).join(',')));
const blocks=[],loaded={},unique=new Set();
for(let a=0;a<48;a++)for(let b=(a>>3)*8+8;b<48;b++){
 if(skip.has(a+','+b))continue;
 const f=''+(a>>3)+(b>>3);
 const bank=loaded[f]??=fs.readFileSync(out+'/'+f+'.raw'),id=(a%8)*8+b%8;
 const tile=bank.subarray(id*nbytes,(id+1)*nbytes);
 if(tile.length!==nbytes||tile.subarray(512).filter(v=>v).length<1000)throw Error(f+' '+id);
 unique.add(tile.toString('base64'));blocks.push(tile);
}
if(unique.size!==817||blocks.length!==817)throw Error('Missing artwork');
const data=zlib.gzipSync(Buffer.concat(blocks),{level:9});
fs.writeFileSync(root+'/BarcodeQuest-Zero/fusions.gz',data);
console.log(blocks.length,'new unique sprites',data.length,'compressed bytes');
