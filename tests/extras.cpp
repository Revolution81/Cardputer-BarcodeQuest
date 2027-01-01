// Full FusionDex, gear, daily tasks, training paths and upgrades from older saves.
#define main progressionTests
#include "progression.cpp"
#undef main
#include <cstdlib>
#include <set>
#include <string>
void fightOn(){for(int i=0;i<100&&phase;i++)advance();}
void knockout(int side){team[side].life=0;phase=1;age=40;advance();}
U coded(int w,int kind){for(U s=1;;s+=2)if(summon(s,w).kind==kind&&!legendary(s,w))return s;}
int main(){
 green=false;
 // every pair once, unique names, moves that fit, a complete body either way round
 std::set<int> pairs;std::set<std::string> names;
 for(int i=0;i<pairCount;i++){
  int p=pairAt(i);assert(p/48/8!=p%48/8&&pairOf(p/48,p%48)==i&&pairOf(p%48,p/48)==i);pairs.insert(p);
 }
 assert(pairs.size()==960);
 for(auto &r:recipes)names.insert(r.name);
 for(int a=0;a<48;a++)for(int b=0;b<48;b++)if(a/8!=b/8&&!recipe(a,b)){
  std::string n=joined(fronts[a],tails[b],false);
  assert(n.size()<=12&&names.insert(n).second);
  assert(strlen(joined(moveFront[a],moveBack[b],true))<=16);
  fuseBodies(a,b);int n2=0,low=0;for(int o=0;o<S*S;o++)if(hybrid[o]){n2++;low+=o/S>S*3/4;}
  assert(n2>S*S/8&&low>20);
 }
 assert(names.size()==143+817*2);
 // gear: every item changes what it says
 restoreTheme(0);U k=coded(0,0),foe=coded(0,4);
 accept(k);Fighter plain=team[0];
 auto wear=[&](int g){journal.bag|=1u<<g;journal.gear=g;return trained(k);};
 assert(wear(4).at==plain.at+4&&wear(5).df==plain.df+8&&wear(6).hp==plain.hp+20&&wear(8).gems==1&&wear(12).sp==plain.sp+2);
 auto blow=[&](int g,int f){
  journal.gear=g;team[0]=trained(k);start(foe);dice.s=77;team[0].life=10;team[0].gems=3;who=0;action[0]=f;blocked[0]=blocked[1]=false;hit();return damage;
 };
 int base=blow(0,1);assert(blow(11,1)>base);blow(9,0);assert(team[0].life==11+damage/5);
 journal.gear=10;start(foe);int before=team[1].life;blocked[0]=true;who=1;action[1]=0;hit();assert(team[1].life==before-1-damage/3);
 int crits[2]={};for(int g=0;g<2;g++)for(int i=0;i<6000;i++){journal.gear=g?7:0;who=0;action[0]=0;team[1].life=team[1].hp;hit();crits[g]+=critical;}
 assert(crits[1]>2*crits[0]);
 journal.gear=12;duo=true;assert(trained(k).at==plain.at);duo=false;journal.gear=0;
 // paths
 auto t=lookup(k,0,true);t->xp=36;phase=0;scene=Profile;team[0]=trained(k);
 key('e');assert(team[0].path==0);picture("striker");key('d');assert(team[0].path==1);picture("guardian");key('d');key('d');
 assert(team[0].path==2&&!strcmp(team[0].name,"RUNEBLADE"));picture("mystic");
 int magic=blow(0,1);t->reserved=1;assert(blow(0,1)<magic);t->reserved=2;
 for(int id=0;id<48;id++)assert(strlen(guards[id])<=9&&strlen(mystics[id])<=9);
 // dailies: every kind of task appears and can be finished
 std::set<int> kinds;
 for(U d=1;d<400;d++){
  journal.day=d;
  for(int i=0;i<3;i++){Task q=task(i);kinds.insert(q.type);for(int j=0;j<i;j++)assert(task(j).type!=q.type);}
 }
 assert(kinds.size()==9);
 journal=Archive{archiveVersion};journal.bag=0;phase=0;relay=campaign=false;
 setDay(20000);assert(journal.day==20000);setDay(19999);assert(journal.day==20000);
 int seen=0;
 for(U d=20000;d<20060;d++){
  setDay(d);assert(journal.daily==0);
  for(int i=0;i<3;i++){
   Task q=task(i);duo=false;relay=campaign=false;stage=0;phase=0;seen|=1<<q.type;
   restoreTheme(q.type==0?q.with:0);
   if(q.type==6){for(int n=0;n<3;n++)accept(book.seeds[0]*2+d*64+n*2+1);}
   else if(q.type==7){
    int w=world;journal.champ[w*8]=coded(w,0);journal.champ[(w+1)%6*8]=coded((w+1)%6,0);
    accept(coded(w,0));keys("f\r");assert(scene==Profile);
   }else{
    accept(coded(world,1));U enemy=1;int w=q.type==1?q.with:world;guest=w;
    while(q.type==5&&summon(enemy,w).e!=q.with)enemy+=2;
    if(q.type==8){tower(3);}
    else if(q.type==4){lineup[0]=8;lineup[1]=16;journal.champ[8]=coded(1,0);journal.champ[16]=coded(2,0);teamBattle();}
    else start(enemy);
    fx=q.type==2?1:0;who=0;
    if(q.type==4){knockout(1);knockout(1);}
    knockout(1);assert(scene==Result);
   }
   if(!(journal.daily>>i&1)){printf("day %u task %d\n",d,q.type);return 1;}
  }
  assert((journal.daily&7)==7);
 }
 assert(journal.streak==60&&(journal.bag&0x1ff0)==0x1ff0);assert(seen==511);
 scene=Daily;picture("daily");setDay(20061);assert(journal.streak==60&&!journal.daily);picture("dailynew");
 // the ADV has no date: a finished set unlocks the next one at the next start
 journal.day=0;nextSet();assert(journal.day==1);nextSet();assert(journal.day==1);journal.daily=7;nextSet();assert(journal.day==2&&!journal.daily);
 // upgrades: both earlier sizes keep progress and gear
 for(int size:{archiveV1,archiveV2}){
  Archive old{};old.format=archiveVersion;old.records[0]={k,0,30,0,0};old.fused[0]=5;old.loot=6;old.gear=2;
  assert(archiveFits(size)&&!archiveFits(size+1));
  journal=Archive{};memcpy(archivePtr(),&old,size);restoreArchive();
  assert(lookup(k,0)->xp==30);
  if(size==archiveV2)assert(forged(0)&&forged(2)&&!forged(1)&&journal.bag==6&&journal.gear==2&&!journal.streak);
 }
 static_assert(archiveV2==2412);
 // new pairs are stored and survive a reload
 restoreTheme(0);accept(coded(0,0));int other=-1;
 for(int i=8;i<48&&other<0;i++)if(!recipe(0,i))other=i;
 journal.champ[other]=coded(other/8,other%8);linkId=other;scene=Forge;picture("newforge");key(13);
 int id=pairOf(0,other);assert(id>=143&&forged(id)&&team[0].link==other+1);picture("newfusion");
 Archive keep=journal;journal=Archive{};journal=keep;restoreArchive();assert(forged(id));
 key(27);key('f');entry=id;picture("dexknown");entry=id+40;picture("dexunknown");
 // every finisher on screen
 int shown[]={0,1,10,38,33,5,40,16};
 for(int i=0;i<8;i++){
  restoreTheme(shown[i]/8);accept(coded(world,shown[i]%8));guest=(world+2)%6;start(coded(guest,2));
  team[0].gems=3;who=0;phase=1;action[0]=1;blocked[0]=blocked[1]=false;hit();
  char n[20];for(int a:{6,windup+5,windup+8}){age=a;sprintf(n,"fin%d-%d",i,a);picture(n);}
 }
 puts("960 fusions, 12 gear items, 3 paths, daily tasks and old saves OK");
}
