// Run with Node and ImageMagick 6. Each sheet has 5 rows of 5 sprites.
const {execFileSync:run}=require('node:child_process'),fs=require('node:fs');
process.chdir(__dirname);
const images=[];
function sheet(name){
 const [w,h]=run('identify',['-format','%w %h',name]).toString().split(' ').map(Number);
 const raw=run('convert',[name,'-alpha','on','-fuzz','30%','-transparent','#ff00ff','-depth','8','rgba:-'],{maxBuffer:3e7});
 const regions=Array.from({length:25},()=>[]);
 const seen=new Uint8Array(w*h);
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
  let id=Math.floor(5*sy/q.length/h)*5+Math.floor(5*sx/q.length/w);
  if(q.length>60)regions[id].push(q);
 }
 for(const [id,parts] of regions.entries()){
  const pixels=parts.flat();
  if(pixels.length<4000)throw Error(name+' joined bodies at '+id);
  let a=w,b=h,c=0,d=0;
  for(let p of pixels){let x=p%w,y=Math.floor(p/w);a=Math.min(a,x);b=Math.min(b,y);c=Math.max(c,x);d=Math.max(d,y);}
  let width=c-a+1,height=d-b+1;
  const input=Buffer.alloc(width*height*4);
  for(let p of pixels)input.writeUInt32LE(raw.readUInt32LE(4*p),4*((Math.floor(p/w)-b)*width+p%w-a));
  images.push([width+'x'+height,input]);
 }
}
for(const n of ['Titans','Atlas0','Atlas1','Atlas2','Atlas3'])sheet(n+'.png');
function emit(name,type,values) {
 let lines=['static const '+type+' '+name+'[]={'];
 for(let i=0;i<values.length;i+=40)lines.push(values.slice(i,i+40).join(',')+',');
 return lines.join('\n')+'\n};\n';
}
for(const [s,folder] of [[64,'ADV/BarcodeQuestADV'],[99,'Zero/engine']]){
 const table=[],pixels=[],limit=s===64?64:256;
 for(const [size,input] of images){
  const data=run('convert',['-size',size,'-depth','8','rgba:-','-filter','Lanczos','-resize',(s-3)+'x'+(s-4),
   '-gravity','South','-background','none','-extent',s+'x'+s,'-channel','A','-threshold','48%','+channel',
   '+dither','-colors',String(limit-2),'-depth','8','rgba:-'],{input});
  const palette=[0];let bits=0,word=0;
  for(let p=0;p<data.length;p+=4){
   const c=data[p+3]<128?0:((data[p]>>3)<<11 | (data[p+1]>>2)<<5 | data[p+2]>>3)||1;
   if(!palette.includes(c))palette.push(c);
   word|=palette.indexOf(c)<<bits;bits+=s===64?6:8;
   if(bits>=8){pixels.push(word&255);word>>=8;bits-=8;}
  }
  if(palette.length>limit||palette.length<12)throw Error(size);
  while(palette.length<limit)palette.push(0);
  table.push(...palette);
 }
 pixels.push(0);
 fs.writeFileSync('../../BarcodeQuest-'+folder+'/league.h',emit('leaguePal','uint16_t',table)+emit('leagueIdx','uint8_t',pixels));
}
