#include "engine.h"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace quest;
void keys(const char* s){while(*s)key(*s++);}
void picture(const char* id){
 draw();char path[60];sprintf(path,"%s-%d.ppm",id,W);
 FILE* p=fopen(path,"wb");assert(p);fprintf(p,"P6\n%d %d\n255\n",W,H);
 for(C c:pixels){putc((c>>11)*255/31,p);putc((c>>5&63)*255/63,p);putc((c&31)*255/31,p);}
 fclose(p);
}
void finish(bool win){
 assert(scene==Fight);
 phase=1;age=18;team[win?1:0].life=0;advance();assert(scene==Result);
 int xp=xpOf(team[0]);advance();assert(xp==xpOf(team[0]));
}
int main(){
 green=false;
 U rex=hash("1007"),burger=hash("1001");
 shelf[5].seeds[0]=rex;shelf[5].count=1;
 validate();restoreArchive();assert(journal.champ[40]==rex);
 keys("w2\r1001\r");assert(scene==Profile&&journal.champ[9]==burger);
 picture("burger");keys("f");assert(scene==Forge&&linkId==40);picture("forge");key(13);
 assert(team[0].link==41&&partner(team[0])==40);
 picture("hybrid");keys("\rw61007\r");
 assert(scene==Fight&&team[0].link==41&&team[1].seed==rex);
 team[0].gems=3;who=0;action[0]=1;hit();
 assert(sound/256==5&&team[0].gems==0);picture("battle");
 finish(true);assert(xpOf(team[0])==3);
 for(int j=2;j<=18;j++){
  key('r');finish(true);
  assert(xpOf(team[0])==3*j);
  assert(evolved==(j==4||j==10));
  if(j==4)picture("evolution");
 }
 key('r');finish(false);assert(xpOf(team[0])==54);
 key(27);key(27);assert(scene==Profile&&team[0].form==2);
 keys("fu");assert(!team[0].link&&team[0].form==2);picture("max");
 assert(team[0].hp>summon(burger).hp);
 key(27);keys("21001\r\r1001\r");
 assert(duo&&!team[0].form&&!team[0].link&&team[0].hp==team[1].hp);
 finish(true);assert(xpOf(team[0])==54);
 key(27);key(27);key(27);assert(scene==Home);
 keys("\r1007\r\rt");finish(false);assert(xpOf(team[0])==1);
 key(27);key(27);key(27);
 for(U s=1;s<2000;s+=2)if(shiny(s,world)){
  remember(s);int j=summon(s).kind;
  assert(journal.stars[8+j]);break;
 }
 for(U s=1;s<200;s+=2)if(summon(s).kind<5)remember(s);
 assert(journal.champ[9]==burger);
 keys("bd");assert(scene==Dex&&dexId==9);picture("dex");
 key(13);assert(scene==Profile&&team[0].seed==burger&&team[0].form==2);
 key(27);key('b');
 for(int j=0;j<8;j++)if(journal.stars[8+j]){dexId=8+j;break;}
 keys("s\r");assert(scene==Profile&&shiny(team[0].seed,world));picture("star");
 Archive copy=journal; journal={};restoreArchive();assert(journal.format==archiveVersion);
 memcpy(archivePtr(),&copy,archiveSize());restoreArchive();
 assert(xpOf(summon(burger))==54);
 for(int j=0;j<48;j++){
  restoreTheme(j/8);scene=Profile;
  for(U i=1;;i+=2)if(summon(i).kind==j%8){
   remember(i);team[0]=summon(i);break;
  }
  auto t=lookup(team[0].seed,world,true);assert(t);
  t->xp=30;team[0]=trained(t->seed);assert(team[0].form==2);draw();
  if(j==8)picture("lavabrew");
 }
 for(int a=0;a<48;a++)for(int b=0;b<48;b++)if(a/8!=b/8){
  auto f=summon(journal.champ[a],a/8);develop(f,b);
  assert(f.link==b+1&&strlen(f.name)<=12&&strlen(moveName(f))<=16);
 }
 journal.records[0]={1,255,255,255,0};restoreArchive();assert(!journal.records[0].seed);
 puts("Dex, shiny recall, fusion, solo progression, fair duels and legacy migration OK");
}
