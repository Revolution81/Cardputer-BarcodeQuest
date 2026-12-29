// Run with Node and ImageMagick 6. Bounds are gutters in the original artwork.
const {execFileSync:run}=require('node:child_process');
const fs=require('node:fs');
process.chdir(__dirname);
const tiles=[];
function sheet(name,ys,xs) {
 for(let row=0;row<xs.length;row++){
  const cuts=xs[row];
  for(let i=0;i<cuts.length-1;i++){
   tiles.push([name+'.png',(cuts[i+1]-cuts[i])+'x'+(ys[row+1]-ys[row])+'+'+cuts[i]+'+'+ys[row]]);
  }
 }
}
sheet('Burger',[0,420,811,1254],[[0,414,833,1254],[0,417,853,1254],[0,409,832,1254]]);
sheet('Beasts',[0,312,626,937,1254],[[0,313,627,940,1254],[0,310,628,940,1254],[0,311,626,937,1254],[0,314,622,942,1254]]);
sheet('Ascension',[0,312,615,936,1254],[[0,286,626,932,1254],[0,276,625,935,1254],[0,258,620,870,1254],[0,242,562,878,1254]]);
sheet('Wildcards',[0,278,556,830,1122],[[0,274,542,835,1124,1402],[0,271,541,838,1111,1402],[0,264,547,842,1119,1402],[0,268,531,815,1087,1402]]);
// Follow the gap between interlocking silhouettes on the source sheets.
const masks={};
function divide(id,line) {
 const left=tiles[id],right=tiles[id+1];
 const [w,h,x,y]=left[1].split(/[x+]/).map(Number);
 const [rw,,rx]=right[1].split(/[x+]/).map(Number);
 const xs=line.map(p=>p[0]),lo=Math.min(...xs),hi=Math.max(...xs);
 left[1]=(hi-x)+'x'+h+'+'+x+'+'+y;
 right[1]=(rx+rw-lo)+'x'+h+'+'+lo+'+'+y;
 for(const [tile,edge] of [[id,1500],[id+1,0]]){
  (masks[tile]??=[]).push('-fill','#ff00ff','-draw','polygon '+[[edge,y],...line,[edge,y+h]].join(' '));
 }
}
divide(35,[[872,615],[872,810],[892,855],[875,936]]);
divide(39,[[889,936],[889,1057],[841,1123],[841,1254]]);
divide(57,[[492,830],[495,895],[562,1005],[562,1122]]);
divide(58,[[835,830],[835,955],[796,1021],[796,1122]]);
divide(59,[[1071,830],[1071,930],[1100,978],[1086,1050],[1085,1122]]);
function emit(name,type,values) {
 let lines=['static const '+type+' '+name+'[]={'];
 for(let i=0;i<values.length;i+=40) lines.push(values.slice(i,i+40).join(',')+',');
 return lines.join('\n')+'\n};\n';
}
for(const [s,folder] of [[76,'ADV/BarcodeQuestADV'],[99,'Zero/engine']]){
 const table=[],pixels=[];
 for(const [name,crop] of tiles){
  const dims=s+'x'+s;
  const data=run('convert',[name,...(masks[table.length/256]||[]),'-crop',crop,'+repage','-alpha','on','-fuzz','29%','-transparent','#ff00ff',
    '-bordercolor','none','-border','1','-trim','+repage','-filter','Lanczos','-resize',(s-3)+'x'+(s-4),
    '-gravity','South','-background','none','-extent',dims,'-channel','A','-threshold','48%','+channel',
    '+dither','-colors','248','-depth','8','rgba:-']);
  if(data.length!==s*s*4)throw Error(name);
  const palette=[0];
  for(let p=0;p<data.length;p+=4){
   if(data[p+3]<128){pixels.push(0);continue;}
   const c=((data[p]>>3)<<11 | (data[p+1]>>2)<<5 | data[p+2]>>3)||1;
   if(!palette.includes(c))palette.push(c);
   pixels.push(palette.indexOf(c));
  }
  if(palette.length>256||palette.length<30)throw Error(name+crop);
  while(palette.length<256)palette.push(0);
  table.push(...palette);
 }
 fs.writeFileSync('../../BarcodeQuest-'+folder+'/forge.h',emit('forgePal','uint16_t',table)+emit('forgeIdx','uint8_t',pixels));
}
