#define main progressionTests
#include "progression.cpp"
#undef main
#include <cstddef>

void knockout(int side){
 team[side].life=0;phase=1;age=40;advance();
}
int main(){
 static_assert(offsetof(Archive,records)+240*sizeof(Training)==2308);
 static_assert(recipeCount==143);
 green=false;
 Archive old{};old.format=archiveVersion;old.records[239]={3,2,18,0,0};
 memcpy(archivePtr(),&old,2308);restoreArchive();assert(lookup(3,2)->xp==18&&journal.route==0);
 for(int w=0;w<6;w++){
  restoreTheme(w);
  for(U s=1;s<4000;s+=2)remember(s);
  for(U s=1;;s+=2)if(legendary(s,w)){
   remember(s);scene=Home;key('l');
   assert(team[0].skin==w+8&&customTile(team[0])==68+w);
   if(w==1)picture("legend");
   break;
  }
 }
 restoreTheme(1);scene=Home;key('f');
 for(int i=0;i<recipeCount;i++){
  entry=i;assert(!forged(i));draw();
  key(13);assert(scene==Forge);key(13);
  assert(scene==Profile&&forged(i)&&customTile(team[0])==recipes[i].tile);
  if(i==43)picture("coffee");
  keys("fu");assert(!team[0].link&&forged(i));key(27);key('f');
 }
 entry=44;picture("fusiondex");
 key(27);restoreTheme(1);accept(hash("1001"));
 auto t=lookup(team[0].seed,world,true);t->xp=30;
 keys("ed");assert(t->reserved&&customTile(team[0])==83);picture("shield");
 keys("a\rc");assert(!t->reserved&&scene==League);
 setDay(7);
 for(int i=0;i<7;i++){
  assert(roundId==i);draw();
  if(i==1)picture("triple");
  key(13);assert(campaign&&team[1].skin==i+1);
  if(i==1){
   picture("boss");team[1].gems=3;who=1;phase=1;action[1]=1;hit();age=5;picture("charge");age=windup+5;picture("blast");
  }
  if(i==6)picture("final");
  knockout(1);assert(scene==Result&&journal.route==i+1);
  key(13);assert(scene==League&&!campaign);
 }
 assert(journal.daily&1);for(int g:{1,2,3,4,5,6,12})assert(journal.bag>>g&1);setDay(8);assert(!journal.daily);
 Archive backup=journal;journal={};memcpy(archivePtr(),&backup,archiveSize());restoreArchive();
 assert(journal.route==7&&forged(142));
 key(27);keys("eg\r3\r");assert(scene==Squad&&journal.gear==1);picture("choose");
 key(13);assert(scene==Fight&&relay);picture("teams");
 int id=idOf(team[0]);key('1');assert(phase==2&&idOf(team[0])!=id);
 team[0].life=team[0].hp;for(int k=0;k<19;k++)advance();
 assert(!phase);knockout(0);assert(scene==Fight&&idOf(team[0])==id);
 knockout(1);knockout(1);assert(scene==Fight);knockout(1);assert(scene==Result);
 key('r');knockout(0);knockout(0);knockout(0);assert(scene==Result&&!team[0].life);
 key(27);assert(!relay&&team[0].seed==captain);
 keys("c\r");knockout(0);assert(journal.route==7);key(27);assert(!campaign);
 puts("League, equipment, training, legends, 143 recipes and team swaps OK");
}
