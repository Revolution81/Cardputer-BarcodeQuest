#pragma once
#include <stdint.h>
#ifdef __wasm__
extern "C" void* memset(void*d,int c,__SIZE_TYPE__ n){for(unsigned i=0;i<n;i++)((char*)d)[i]=c;return d;}
extern "C" void* memcpy(void*d,const void*s,__SIZE_TYPE__ n){for(unsigned i=0;i<n;i++)((char*)d)[i]=((const char*)s)[i];return d;}
#endif
namespace quest {
using U=uint32_t;
using C=uint16_t;
#include "combat.h"
#include "pantry.h"
#include "foodfx.h"
#include "worlds.h"
#include "worldfx.h"
#include "forge.h"
constexpr int worldCount=6;
int world=0,guest=0;
const char* titles[]={"ECLIPSE KEEP","EVERYDAY MAYHEM","FARMAGEDDON","OCEAN ODDITIES","CYBER CITY","JURASSIC CHAOS"};
const C accents[]={0xfe89,0x67f3,0xff86,0x55ff,0xfd1f,0xfc87};
struct SpeciesInfo {const char *type,*name,*move;};
const SpeciesInfo newcomers[]={
 {"ROOSTER","CLUCKOUT","BEAK BARRAGE"},{"TRACTOR","DIESEL","PLOW DRIVER"},
 {"SCARECROW","HAYWIRE","PITCHFORK RUSH"},{"CARROT","ROOTRIOT","ROOT ROCKET"},
 {"BULL","STAMPEDE","HORN QUAKE"},{"PIG KNIGHT","SIR OINK","BACON BASH"},
 {"RAM","RAMBOOM","WOOL WHIRL"},{"CORN","KERNEL","POPCORN VOLLEY"},
 {"SHARK","BITEWAVE","JAW SURGE"},{"CRAB","SNIPTIDE","PINCER PRESS"},
 {"JELLYFISH","JOLTIDE","JELLY JOLT"},{"TURTLE","SHELLRON","SHELL SPIN"},
 {"OCTOPUS","INKBEARD","INK AMBUSH"},{"PUFFER","PUFFPOP","SPIKE SPRAY"},
 {"SEAHORSE","REEFKING","REEF CYCLONE"},{"LOBSTER","CLAWGUARD","CLAW CRUSH"},
 {"BOT","RIVET","PISTON PUNCH"},{"TOASTER","CRISPER","TOAST LAUNCH"},
 {"DRONE","BUZZBYTE","LASER SWARM"},{"MECH WOLF","VOLTFANG","STATIC BITE"},
 {"TERMINAL","GLITCH","SCREEN TEAR"},{"SAW TANK","RIPSAW","CHAIN GRIND"},
 {"VEND BOT","VENDOOM","CAN CANNON"},{"NINJA","NULL","PHASE SLICE"},
 {"T REX","REXRAGE","TYRANT ROAR"},{"TRICERA","TRIHORN","TRIPLE CHARGE"},
 {"RAPTOR","RAZOR","TALON FRENZY"},{"PTERANODON","SKYFANG","DIVE BOMB"},
 {"STEGO","SPINEBACK","PLATE STORM"},{"MAMMOTH","TUSKQUAKE","GLACIER STOMP"},
 {"ANKYLO","CLUBTAIL","BOULDER SWING"},{"SPINOSAUR","SAILJAW","FOSSIL FLOOD"}
};
const char* courses[][5]={
 {"I  BARN","II  MILL","III  HAYLOFT","IV  RODEO","V  HARVEST"},
 {"I  REEF","II  WRECK","III  STORM","IV  PEARL","V  ATLANTIS"},
 {"I  SKYLINE","II  FOUNDRY","III  ARCADE","IV  LAB","V  CORE"},
 {"I  JUNGLE","II  FOSSILS","III  ICE","IV  VOLCANO","V  METEOR"}};
int slotFor(int id,int k){return (id-2)*8+k;}

extern "C" int theme(){return world;}
extern "C" int rivalTheme(){return guest;}
// Capture the cue at resolution. No combat rolls or hidden duel choices are read by the audio backends.
constexpr int sampleCount=sizeof(combatBank[0]);
extern "C" int combatRate(){return 12000;}
extern "C" int combatSize(){return sampleCount;}
extern "C" const int8_t* combatPCM(int cue){
 if(cue==3)return combatBank[14];
 if(cue<0||cue>=worldCount*256)return nullptr;
 int bank=cue/256;cue%=256;
 if(cue<16||cue>=176)return nullptr;
 int id=cue-16, speciesId=id%8, layer=id/8%5;
 // Alternate buffers so the ADV speaker can finish its asynchronous read.
 static int8_t pcm[2][sampleCount];
 static unsigned slot;
 auto out=pcm[(++slot)&1];
 for(int i=0;i<sampleCount;i++){
  int s=bank>=2?worldNoise[slotFor(bank,speciesId)][i]:bank==1?foodNoise[speciesId][i]:combatBank[speciesId][i];
  if(layer)s=s*4/5+combatBank[7+layer][i]*2/3;
  if((id/40)&1)s+=combatBank[12][i]*2/3;
  if(id>=80)s=s/2+combatBank[13][i];
  out[i]=s>124?124:s< -124?-124:s;
 }
 return out;
}
#ifdef ZERO
constexpr int W=320,H=170,S=99,B=137;
#include "art320.h"
#else
constexpr int W=240,H=135,S=76,B=106;
#include "art240.h"
#endif
constexpr int Y=H-B-14, ground=Y+B*85/100;
C pixels[W*H];
struct Random{
 U s;
 U next(){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
 int roll(int n){return next()%n;}
};
U hash(const char* code){
 U h=2166136261u;
 while(*code)h=(h^uint8_t(*code++))*16777619u;
 return h|1;
}
const char *species[]={"KNIGHT","DRAGON","SLIME","GHOST","LION","WYRM","MAW","RAVEN"};
const char *element[]={"FIRE","WATER","WOOD","VOLT"};
const char *spell[]={"HELLFIRE","DELUGE","BRIAR FANG","THUNDER"};
const int prey[]={2,0,3,1};
const char* snacks[]={"COFFEE","BURGER","CHIPS","SODA","MILK","ROLL","HOT SAUCE","BANANA"};
const char* nick[]={"CAFFEIND","BEEHEMOTH","CRUNCHER","FIZZKRIEG","MOOLIGAN","REAPER","INFERNO","PEELZILLA"};
const char* trick[]={"ESPRESSO BLAST","PATTY SLAM","SALT STORM","FIZZ CANNON","CALCIUM CANNON","UNRAVEL","SCOVILLE STRIKE","SLIPSTREAM"};
struct Fighter{
 int worldId;
 U seed;
 char name[13];
 int e,rare,hp,at,df,sp,kind,life,gems,form,link;
};
#ifdef ZERO
// Optional product matches are cosmetic only. Key by seed and keep no barcode text.
int online=0;
extern "C" int onlineMode(){return online;}
U knownSeeds[128]; uint8_t knownKinds[128]; int nextKind;
int matched(U seed,int fallback){
 for(int i=0;i<128;i++)if(knownSeeds[i]==seed)return knownKinds[i];
 return fallback;
}
#endif
void dress(Fighter &f,int kind){
 f.kind=kind;
 if(f.worldId){
  const char* n=f.worldId==1?nick[kind]:newcomers[slotFor(f.worldId,kind)].name;
  int j=0;while(j<9&&n[j]){f.name[j]=n[j];j++;}f.name[j]=0;
 }
}
// One original silhouette per recipe. Both directions share the sprite.
struct Recipe {int a,b,tile;const char *name,*move;};
constexpr Recipe recipes[]={
 {9,40,0,"BURGERSAURUS","BURGER BLITZ"},
 {9,24,3,"BITEBURGER","REEF AND BEEF"},
 {9,32,4,"PATTYTANK","KETCHUP CANNON"},
 {9,16,5,"CLUCKSTACK","PICKLE PECK"},
 {8,40,6,"REXPRESSO","DARK ROAST"},
 {10,40,7,"CRUNCHREX","SALT STAMPEDE"},
 {11,40,8,"FIZZASAUR","BUBBLE BITE"},
 {0,8,9,"SIR LATTE","STEAM LANCE"},
 {1,9,10,"FLAMEBROIL","CHAR STRIKE"},
 {0,16,11,"SIR CLUCK","DAWN DUEL"},
 {1,24,12,"TIDEDRAKE","TIDAL FANG"},
 {0,32,13,"NEON GUARD","PLASMA SLASH"},
 {1,40,14,"PYROREX","MAGMA BREATH"},
 {16,24,15,"SHARKADOODLE","FIN AND FEATHER"},
 {16,32,16,"ROBOCROW","TURBINE KICK"},
 {16,40,17,"CLUCKOSAUR","JURASSIC PECK"},
 {24,32,18,"STEELFIN","TORPEDO RUSH"},
 {24,40,19,"JAWREX","SURF STOMP"},
 {32,40,20,"CHROMEREX","PISTON CRUSH"},
 {8,16,21,"WAKEUP CALL","ESPRESSO CROW"},
 {8,24,22,"BREWSHARK","MOCHA MAUL"},
 {8,32,23,"MOCHATANK","DOUBLE SHOT"},
 {0,40,24,"SIR REX","ROYAL CHOMP"},
 {2,26,41,"JELLYJOLT","SLIME SURGE"},
 {3,13,42,"BOO ROLL","PHANTOM FLUSH"},
 {4,22,43,"RAMPAW","WOOL ROAR"},
 {5,30,44,"CORALWYRM","REEF SPIRAL"},
 {6,29,45,"SPIKEMAW","INFLATE BITE"},
 {7,39,46,"SHADOWBEAK","FEATHER SLASH"},
 {12,20,47,"MILKSTORM","DAIRY CHARGE"},
 {14,47,48,"SAUCEBACK","CHILI GEYSER"},
 {15,42,49,"PEELRAPTOR","SLIP STRIKE"},
 {17,37,50,"SAWTRACTOR","HARVEST CUT"},
 {18,36,51,"SCAREWARE","HAYWIRE HEX"},
 {19,45,52,"TUSKROOT","CARROT STAMPEDE"},
 {21,27,53,"SHELLHAM","HOG PARRY"},
 {23,38,54,"POPCOIN","KERNEL CANNON"},
 {25,41,55,"TRICRAB","PINCER CHARGE"},
 {28,33,56,"OCTOAST","BROADSIDES"},
 {31,46,57,"CLAWCLUB","ARMOR CRACK"},
 {34,43,58,"AEROBYTE","ROTOR DIVE"},
 {35,44,59,"STEGOWOLF","CRYSTAL HOWL"},
 {1,32,60,"GEARDRAKE","FURNACE BREATH"}
};
const Recipe* recipe(int a,int b){
 if(b<0)return nullptr;
 for(const auto &r:recipes)if((r.a==a&&r.b==b)||(r.a==b&&r.b==a))return &r;
 return nullptr;
}
int customTile(const Fighter &f){
 int id=f.worldId*8+f.kind;
 if(auto r=recipe(id,f.link-1))return r->tile;
 if(f.form){
  if(id==8)return f.form;
  if(id>=9&&id<=15)return 25+(id-9)*2+f.form-1;
  if(id==40)return 38+f.form;
 }
 return -1;
}
const char* moveName(const Fighter &f){
 if(f.link){
  int id=f.link-1;
  if(auto r=recipe(f.worldId*8+f.kind,id))return r->move;
  return id>=16?newcomers[id-16].move:id>=8?trick[id-8]:spell[f.e];
 }
 return f.worldId>=2?newcomers[slotFor(f.worldId,f.kind)].move:f.worldId==1?trick[f.kind]:spell[f.e];
}
const char* typeName(const Fighter &f){
 return f.worldId>=2?newcomers[slotFor(f.worldId,f.kind)].type:f.worldId==1?snacks[f.kind]:species[f.kind];
}
Fighter summon(U seed,int setting=world){
 Random r{seed};
 Fighter f{};
 f.seed=seed;
 const char *syll[]={"KA","RO","VEN","MI","RA","LO","ZEN","GA","NY","DRA","SOL","FI","LU","KO","VA","TH"};
 int n=2+r.roll(2),j=0;
 while(n--){const char*p=syll[r.roll(16)];while(*p)f.name[j++]=*p++;}
 f.e=r.roll(4);f.rare=r.roll(100)<6;
 int scale=4+f.rare;
 f.life=f.hp=(60+r.roll(81))*scale/4;
 f.at=(8+r.roll(17))*scale/4;
 f.df=(4+r.roll(13))*scale/4;
 f.sp=(1+r.roll(20))*scale/4;
 f.kind=r.roll(4);
 if(r.roll(2)) f.kind+=4;
 f.worldId=setting;
#ifdef ZERO
 if(setting==1)f.kind=matched(seed,f.kind);
#endif
 dress(f,f.kind);
 return f;
}
struct Save{
 U version,wins,best,crowns,count,seeds[24],seen;
};
constexpr U version=0x42510201;
// Keep the legacy save ABI and give every world a separate 120-byte book.
Save book{version},shelf[worldCount]={{version},{version},{version},{version},{version},{version}};
extern "C" Save* worldPtr(int id){
 if(id<0||id>=worldCount)return nullptr;
 return id==world?&book:&shelf[id];
}
extern "C" Save* eclipsePtr(){return worldPtr(0);}
extern "C" Save* pantryPtr(){return worldPtr(1);}
extern "C" void restoreTheme(int mode){
 if(mode<0||mode>=worldCount)mode=0;
 if(mode!=world){shelf[world]=book;book=shelf[mode];world=mode;}
 guest=world;
}
enum Scene{Home,Scan,Album,Profile,Gate,Fight,Result,Help,Picker,Dex,Forge};
Scene scene=Home,previous=Home;int selection=0;
Fighter team[2];
Random dice{1};
int pos,stage,turn,chosen,phase,age,who,action[2],damage,fx,notice,sound;
bool critical,blocked[2],dirty,green=W==240,reading;
char input[97];int used;bool overflow;
U tick;
// Two players on one keyboard: ASD against JKL, both picks hidden, best of three.
bool duo;int pick[2],score[2],tally[2],bout=1,unready;
int arena(){return duo?(bout-1)*2:stage?stage-1:0;}
void newMatch(){score[0]=score[1]=0;bout=1;}
// The original roster stays byte-for-byte compatible. An independent archive
// keeps the best trained specimen and a shiny of each species beyond the roster.
constexpr U archiveVersion=0x42514401;
struct Training{U seed;uint8_t home,xp,bond,reserved;};
struct Archive{
 U format,champ[48],stars[48];
 Training records[240]; // 6 x 24 roster slots and 2 x 48 Dex slots
};
Archive journal{archiveVersion};
extern "C" void* archivePtr(){return &journal;}
extern "C" int archiveSize(){return sizeof journal;}
bool shiny(U seed,int home){
 U n=seed+0x9e3779b9u*(home+1);
 n=(n^(n>>16))*0x7feb352du;n=(n^(n>>15))*0x846ca68bu;
 return ((n^(n>>16))&63)==0;
}
bool retained(const Training &t){
 const Save &s=*worldPtr(t.home);
 for(U i=0;i<s.count;i++)if(t.seed==s.seeds[i])return true;
 for(int i=t.home*8;i<t.home*8+8;i++)
  if(t.seed==journal.champ[i]||t.seed==journal.stars[i])return true;
 return false;
}
Training* lookup(U seed,int home,bool create=false){
 Training *slot=nullptr;
 for(auto &t:journal.records){
  if(t.seed==seed&&t.home==home)return &t;
  if(!t.seed&&!slot)slot=&t;
 }
 if(!create)return nullptr;
 if(!slot)for(auto &t:journal.records)if(!retained(t)){slot=&t;break;}
 if(slot)*slot={seed,uint8_t(home),0,0,0};
 return slot;
}
int xpOf(const Fighter &f){
 auto t=lookup(f.seed,f.worldId);
 return t?t->xp:0;
}
int idOf(const Fighter &f){return f.worldId*8+f.kind;}
int partner(const Fighter &f){
 auto t=lookup(f.seed,f.worldId);
 return t?int(t->bond)-1:-1;
}
void discover(const Fighter &f){
 int i=idOf(f);
 U seed=journal.champ[i];
 auto old=lookup(seed,f.worldId);
 if(!seed||xpOf(f)>(old?old->xp:0))journal.champ[i]=f.seed;
 if(shiny(f.seed,f.worldId)&&!journal.stars[i])journal.stars[i]=f.seed;
}
extern "C" void restoreArchive(){
 if(journal.format!=archiveVersion)journal=Archive{archiveVersion};
 for(int i=0;i<48;i++){
  if(!(journal.champ[i]&1))journal.champ[i]=0;
  if(!(journal.stars[i]&1)||!shiny(journal.stars[i],i/8))journal.stars[i]=0;
 }
 for(auto &t:journal.records){
  if(!(t.seed&1)||t.home>=6||t.xp>54)t={};
  if(t.bond&&(t.bond>48||(t.bond-1)/8==t.home||!journal.champ[t.bond-1]))t.bond=0;
 }
 for(int w=0;w<6;w++){
  const Save &s=*worldPtr(w);
  for(int i=int(s.count)-1;i>=0;i--)discover(summon(s.seeds[i],w));
 }
}
int dexId,linkId,xpGain;bool showStar,evolved,leveled;
int rankOf(int xp){return xp>=30?2:xp>=12?1:0;}
const char* awakened[]={
 "WARDEN","DRAKE","GEL KNAVE","HAUNT","MANE","COIL","GULPER","CORVID",
 "BREWBOT","GRILLER","CRISPER","FIZZBOLT","MILKTANK","TISSUE","SCORCH","PEELER",
 "FLAREBEAK","HARROW","STRAWJACK","ROOTFIST","OXFURY","SIR HAM","CURLHORN","HUSKER",
 "FINFURY","PINCHER","GLOWBELL","IRONBACK","INKLORD","SPIKEFIN","REEFDUKE","CLAWLORD",
 "GEARBOX","HOTWIRE","SKYBYTE","WOLFBYTE","OVERCLOCK","GRINDER","PAYLOAD","SHADOW",
 "REXFURY","TRIGUARD","SLASH","SKYDIVE","PLATEBACK","TUNDRA","IRONTAIL","RIPTIDE"};
const char* ascended[]={
 "PALADIN","DRAKELORD","OOZEKING","PHANTOM","SUNFANG","SKYWYRM","ABYSS","NIGHTWING",
 "LAVABREW","GRILLKING","SALTSTORM","FIZZLORD","MOONMILK","UNRAVEL","HELLSAUCE","GOLDPEEL",
 "SUNCREST","IRONPLOW","HAYLORD","ROOTKING","BULLDOZER","BOARLORD","WOOLSTORM","POPCROWN",
 "MEGATOOTH","TIDEPINCH","AURORA","REEFORT","KRAKEN","MINEKING","TIDECREST","REDCLAW",
 "TITAN","INFERNO","SKYHIVE","STORMWOLF","OVERLOAD","SHREDDER","JACKPOT","VOIDBLADE",
 "REX PRIME","HORNKING","TALON","SKYLORD","SPINELORD","ICEKING","WARCLUB","SAILSTORM"};
const char* tails[]={
 "BLADE","DRAKE","GOO","WISP","LION","WYRM","MAW","CROW",
 "BREW","BUN","CHIP","FIZZ","MILK","ROLL","FIRE","PEEL",
 "BEAK","PLOW","HAY","ROOT","BULL","OINK","RAM","CORN",
 "FIN","CLAW","ZAP","SHELL","INK","PUFF","TIDE","SNAP",
 "BOT","TOAST","BYTE","WOLF","BUG","SAW","VEND","BYTE",
 "REX","HORN","FANG","WING","SPIKE","TUSK","CLUB","SAIL"};
void develop(Fighter &f,int bond){
 int xp=xpOf(f),n=xp/6,r=rankOf(xp);
 f.hp+=n*3+r*4;f.life=f.hp;f.at+=n/3+r;f.df+=n/3;f.sp+=r;
 f.form=r;f.link=bond+1;
 if(bond>=0){
  int j=0;const char *base=typeName(f);
  while(*base&&j<4&&*base!=' ')f.name[j++]=*base++;
  const char* tail=tails[bond];
  while(*tail&&j<9)f.name[j++]=*tail++;
  f.name[j]=0;
  if(auto custom=recipe(idOf(f),bond)){
   int i=0;while(i<12&&custom->name[i]){f.name[i]=custom->name[i];i++;}f.name[i]=0;
  }
 }else if(r){
  const char *n=r==2?ascended[idOf(f)]:awakened[idOf(f)];
  int j=0;while(n[j]&&j<9){f.name[j]=n[j];j++;}f.name[j]=0;
 }
}
Fighter trained(U seed){
 Fighter f=summon(seed);
 if(!duo)develop(f,partner(f));
 return f;
}
void earn(){
 Fighter &f=team[0];auto t=lookup(f.seed,f.worldId,true);
 xpGain=0;evolved=leveled=false;
 if(!t)return;
 int before=t->xp,after=before+(f.life?3:1);
 if(after>54)after=54;
 t->xp=after;xpGain=after-before;
 evolved=rankOf(after)!=rankOf(before);leveled=after/6!=before/6;
 discover(f);dirty=true;
}
bool available(int i){return i>=0&&i<48&&i/8!=world&&journal.champ[i];}
int nextLink(int i,int dir){
 for(int n=0;n<48;n++){i=(i+dir+48)%48;if(available(i))return i;}
 return -1;
}
void remember(U s){
 int i=0;
 while(i<(int)book.count && book.seeds[i]!=s)i++;
 if(i==(int)book.count && i<24)book.count++;
 if(i==24)i--;
 for(;i;i--)book.seeds[i]=book.seeds[i-1];
 book.seeds[0]=s;
 Fighter caught=summon(s);book.seen|=1u<<caught.kind;discover(caught);
 dirty=true;
}
void start(U rival){
 team[0]=trained(team[0].seed);team[1]=summon(rival,stage?world:guest);
 if(stage){
  auto &b=team[1];const int ids[]={0,2,6,3,5,7};const int fair[]={0,0,2,4,6,1};const int bosses[][5]={{3,7,5,4,2},{5,4,0,2,7},{1,5,6,3,7},{2,1,5,7,0}};
  dress(b,world>=2?bosses[world-2][stage-1]:world==1?fair[stage]:ids[stage]);
  b.hp=b.life=43+stage*15;b.at=5+stage*3;b.df=2+stage*2;b.sp=stage*3;
  b.rare=0;
 }
 pick[0]=pick[1]=-1;
 turn=1;phase=0;chosen=0;scene=Fight;age=0;fx=0;notice=0;
}
void clearEntry(){overflow=false;used=0;input[0]=0;reading=false;notice=0;}
void accept(U seed){
 bool rival=scene==Gate;clearEntry();sound=2;
 if(rival){stage=0;newMatch();tally[0]=tally[1]=0;start(seed);}
 else{remember(seed);team[0]=trained(seed);scene=Profile;}
}
void tower(int level){
 stage=level;start(hash("NIGHTFALL") + level*102);
}
int strikeElement;
void hit(){
 Fighter &a=team[who],&b=team[1-who];
 fx=action[who]; critical=false;damage=0;
 if(fx==1)a.gems=0;else if(a.gems<3)a.gems++;
 if(fx==2){blocked[who]=true;sound=3;return;}
 critical=dice.roll(16)==0;
 int attackElement=a.e;
 if(fx==1&&a.link){
  int id=a.link-1;
  int alt=summon(journal.champ[id],id/8).e;
  if(prey[alt]==b.e||prey[b.e]==a.e)attackElement=alt;
 }
 strikeElement=attackElement;
 int strength=prey[attackElement]==b.e?150:prey[b.e]==attackElement?67:100;
 int base=a.at*(fx==1?4:2)-b.df;
 if(fx==1&&a.link)base+=8;
 if(base<2)base=2;
 damage=base*strength*(85+dice.roll(31))*(critical?3:2)/(blocked[1-who]?80000:40000);
 if(damage<1)damage=1;
 if(damage>b.life)damage=b.life;
 b.life-=damage;
 int voice=fx==1&&a.link?a.link-1:idOf(a);
 sound=(voice/8*256)+16+voice%8+8*(fx==1?attackElement+1:0)+40*critical+80*blocked[1-who];
}
void move(int m){
 if(phase||!team[0].life||!team[1].life)return;
 if(m==1&&team[0].gems!=3){notice=30;sound=6;return;}
 auto &b=team[1];
 action[0]=m;
 action[1]=duo?pick[1]:b.gems==3&&dice.roll(10)<7?1:
  b.life*3<b.hp&&dice.roll(10)<3?2:dice.roll(100)<85?0:2;
 blocked[0]=blocked[1]=false;
 who=m==2?0:action[1]==2?1:team[0].sp==b.sp?dice.roll(2):team[1].sp>team[0].sp;
 phase=1;age=notice=chosen=0;hit();
}
void choose(int side,int m){
 if(phase||pick[side]>=0)return;
 if(m==1&&team[side].gems!=3){notice=30;unready=side;sound=6;return;}
 pick[side]=m;
 if(pick[0]>=0&&pick[1]>=0){move(pick[0]);pick[0]=pick[1]=-1;}
}
void advance(){
 tick++;if(notice)notice--;
 if(scene!=Fight||!phase||++age<19)return;
 age=0;
 if(!team[0].life||!team[1].life){
  scene=Result;phase=0;sound=6;
  if(!duo)earn();
  if(duo){
   int w=team[0].life?0:1;sound=7;
   if(++score[w]==2)tally[w]++;
  }else if(team[0].life){
   book.wins++;sound=7;
   if(stage>(int)book.best)book.best=stage;
   if(stage==5)book.crowns++;
   dirty=true;
  }
 }else if(phase==1){who=1-who;phase=2;hit();}
 else{phase=0;turn++;}
}
#ifdef ZERO
extern "C" void recordGtin(const unsigned char*,int,U);
#endif
void key(int k){
 if(k>='A'&&k<='Z')k+=32;
 if(k==13)k=10;
#ifdef ZERO
 if(scene==Home&&world==1){
  if(online==2){online=(k=='y');return;}
  if(k=='o'){online=online?0:2;return;}
 }
#endif
 if(scene==Dex){
  sound=1;
  if(k==27||k==96){scene=Home;return;}
  int w=dexId/8,j=dexId%8;
  if(k=='a'||k==',')j=(j+7)%8;
  if(k=='d'||k=='/')j=(j+1)%8;
  if(k==';'||k=='.')j=(j+4)%8;
  if(k=='w')w=(w+1)%6;
  if(k>='1'&&k<='6')w=k-'1';
  if(w*8+j!=dexId){dexId=w*8+j;showStar=false;}
  if(k=='s'&&journal.stars[dexId])showStar=!showStar;
  if(k==10){
   U seed=showStar?journal.stars[dexId]:journal.champ[dexId];
   if(seed){restoreTheme(w);duo=false;accept(seed);}
   else notice=28;
  }
  return;
 }
 if(scene==Forge){
  sound=1;
  if(k==27||k==96){scene=Profile;return;}
  if(k=='a'||k==',')linkId=nextLink(linkId,-1);
  if(k=='d'||k=='/')linkId=nextLink(linkId,1);
  if(k=='s'){
   int i=linkId;
   for(int n=0;n<48;n++){
    i=nextLink(i,1);
    if(i<0||recipe(idOf(team[0]),i))break;
   }
   if(recipe(idOf(team[0]),i))linkId=i;else notice=32;
  }
  if(k=='u'||(k==10&&available(linkId))){
   auto t=lookup(team[0].seed,world,true);
   if(t){
    t->bond=k=='u'?0:linkId+1;
    team[0]=trained(t->seed);dirty=true;scene=Profile;sound=t->bond?16+256*(linkId/8)+linkId%8:2;
   }
  }
  return;
 }
 if(scene==Picker){
  if(k==27||k==96){scene=previous;return;}
  if(k=='a'||k==','||k==';')selection=(selection+5)%6;
  if(k=='d'||k=='/'||k=='.'||k=='m')selection=(selection+1)%6;
  sound=1;
  if(k==10||(k>='1'&&k<='6')){
   if(k!=10)selection=k-'1';
   if(previous==Home){restoreTheme(selection);dirty=true;}else guest=selection;
   scene=previous;notice=0;sound=2;
  }
  return;
 }
 if(k=='w'&&(scene==Home||(scene==Gate&&!used&&!reading))){
  previous=scene;selection=scene==Home?world:guest;scene=Picker;sound=1;return;
 }
 if(k==27||k==96){
  if(scene==Gate){team[0]=trained(team[0].seed);scene=Profile;}
  else if(scene==Fight||scene==Result)scene=Gate;
  else{scene=Home;duo=false;}
  newMatch();clearEntry();stage=phase=0;return;
 }
 if(scene==Fight&&phase)return;
 sound=1;
 switch(scene){
 case Dex:case Forge:case Picker:break;
 case Home:
  if(k=='b'){dexId=world*8;showStar=false;scene=Dex;notice=0;}
  if(k=='m'){restoreTheme((world+1)%worldCount);dirty=true;notice=0;sound=2;}
  if(k=='c')green=!green;
  if(k=='h')scene=Help;
  if(k==10||k=='2'){guest=world;duo=k=='2';newMatch();clearEntry();scene=Scan;}
  if(k=='r'){if(book.count){pos=0;scene=Album;}else notice=36;}
  break;
 case Help:if(k==10)scene=Home;break;
 case Album:
  if(k=='a'||k==',')pos=(pos+book.count-1)%book.count;
  if(k=='d'||k=='/')pos=(pos+1)%book.count;
  if(k==10)accept(book.seeds[pos]);
  break;
 case Scan:case Gate:
  if(k>='0'&&k<='9'){reading=false;notice=0;if(used<96){input[used++]=k;input[used]=0;}else overflow=true;}
  if(k==8||k==127){if(overflow)clearEntry();else if(used)input[--used]=0;}
  if(overflow)return;
  if(k=='m'&&scene==Gate&&!used&&!reading){guest=(guest+1)%worldCount;sound=2;}
  if(k=='t'&&scene==Gate&&!used&&!duo){clearEntry();tower(1);}
  if(k=='x'&&!used){dice.next();accept(dice.s|1);}
  if(k==10){if(used){
#ifdef ZERO
   if((scene==Gate?guest:world)==1)recordGtin((const unsigned char*)input,used,hash(input));
#endif
   accept(hash(input));}else reading=!reading;}
  break;
 case Profile:
  if(k=='f'&&!duo){
   notice=0;linkId=partner(team[0]);
   if(!available(linkId)){
    linkId=nextLink(world*8,1);
    for(const auto &r:recipes){
     int a=idOf(team[0]),b=r.a==a?r.b:r.b==a?r.a:-1;
     if(available(b)){linkId=b;break;}
    }
   }
   scene=Forge;
  }
  if(k==10){clearEntry();scene=Gate;}break;
 case Fight:
  if(duo){
   sound=0;
   const char* keys="asdjkl";
   for(int i=0;i<6;i++)if(k==keys[i]){sound=1;choose(i/3,i%3);}
   break;
  }
  if(k==','||k==';')chosen=(chosen+2)%3;
  if(k=='/'||k=='.')chosen=(chosen+1)%3;
  if(k==10||k=='a'||k=='s'||k=='d')move(k==10?chosen:k=='a'?0:k=='s'?1:2);
  break;
 case Result:
  if(duo){
   bool over=score[0]==2||score[1]==2;
   if(k==10&&over){newMatch();clearEntry();scene=Gate;}
   else if(k==10){bout++;start(team[1].seed);}
   else if(k=='r'&&over){newMatch();start(team[1].seed);}
   break;
  }
  if(k==10){
   if(stage&&stage<5&&team[0].life)tower(stage+1);
   else{stage=0;clearEntry();scene=Gate;}
  }else if(k=='r'){if(stage)tower(1);else start(team[1].seed);}
  break;
 }
}
// Each glyph is five vertical columns, least significant bit at the top.
const uint8_t alphabet[][5]={
{126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
{127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
{0,65,127,65,0},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
{127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
{62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
{63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},
{3,4,120,4,3},{97,81,73,69,67},
{62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},
{24,20,18,127,16},{39,69,69,69,57},{62,73,73,73,50},{1,113,9,5,3},
{54,73,73,73,54},{38,73,73,73,62},
{64,48,8,6,1},{8,8,8,8,8},{8,8,62,8,8},{0,65,34,20,8},{0,0,95,0,0},
{0,0,0,0,0}};
constexpr C ink=0x0845,cream=0xffdb,gold=0xfe89,red=0xfac9,blue=0x55ff,mint=0x67f3,shade=0x4211;
const C tint[]={0xfa86,0x65df,0x8f49,0xff05};
const C greens[]={0x08e3,0x3349,0x96ed,0xe7f4};
int length(const char*s){int i=0;while(s[i])i++;return i;}
int glyph(char ch){
 if(ch>='A'&&ch<='Z')return ch-'A';
 if(ch>='0'&&ch<='9')return ch-'0'+26;
 return ch=='/'?36:ch=='-'?37:ch=='+'?38:ch=='>'?39:ch=='!'?40:41;
}
void dot(int x,int y,C c){if(unsigned(x)<W&&unsigned(y)<H)pixels[y*W+x]=c;}
void rect(int x,int y,int w,int h,C c){
 for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)dot(i,j,c);
}
void print(int x,int y,const char*s,C c=cream,int scale=1){
 for(;*s;s++,x+=6*scale)for(int i=0;i<5;i++)for(int j=0;j<7;j++)
  if(alphabet[glyph(*s)][i]>>j&1)rect(x+i*scale,y+j*scale,scale,scale,c);
}
void center(int x,int y,const char*s,C c=cream,int z=1){print(x-(length(s)*6-1)*z/2,y,s,c,z);}
const char* num(U v){
 static char str[11];int i=10;
 do{str[--i]='0'+v%10;v/=10;}while(v);
 return str+i;
}
void box(int x,int y,int w,int h){
 rect(x-1,y-1,w+2,h+2,ink);rect(x,y,w,h,gold);rect(x+1,y+1,w-2,h-2,ink);
 rect(x+3,y+3,w-6,h-6,shade);rect(x+4,y+4,w-8,h-8,ink);
 for(int dx=0;dx<w;dx+=w-3)for(int dy=0;dy<h;dy+=h-3)rect(x+dx,y+dy,3,3,cream);
}
void spark(int x,int y,int r,C c){
 rect(x-r,y,r*2+1,1,c);rect(x,y-r,1,r*2+1,c);dot(x,y,cream);
}
void sprite(int k,int x,int foot,bool flip,bool flash=false,int setting=world,bool foil=false,bool hidden=false,int hue=0,int tile=-1){
 bool food=setting!=0;
 auto src=beast+S*S*k;
 auto index=foodIdx+S*S*k;
 auto pixel=[&](int offset){
  if(tile>=0)return forgePal[tile*256+forgeIdx[tile*S*S+offset]];
  if(setting>=2){int id=slotFor(setting,k);return guestsPal[id*256+guestsIdx[id*S*S+offset]];}
  return food?foodPal[k*256+index[offset]]:src[offset];};
 if(tile>=0||food||green||arena())for(int j=0;j<S;j++)for(int i=0;i<S;i++)if(pixel(j*S+i)){int u=x-S/2+(flip?S-1-i:i),v=foot-S+j;rect(u-1,v-1,3,3,green?cream:food?cream:0xe619);}
 for(int j=0;j<S;j++)for(int i=0;i<S;i++){
  C p=pixel(j*S+i);if(p){
   if(hidden)p=0x1086;
   else if(foil)p=C(((p&31)<<11)|((p>>11)<<6)|((p>>6)&31));
   else if(hue){
    int l=(p>>11)*6+((p>>5)&63)*5+(p&31)*2;
    if(l>100&&l<440)p=C(((p&0xe79c)>>2)*3+((hue&0xe79c)>>2));
   }
   if(green){int l=(p>>11)*6+((p>>5)&63)*5+(p&31)*2;p=l<144?ink:l<215?shade:l<315?mint:cream;}dot(x-S/2+(flip?S-1-i:i),foot-S+j,flash?cream:p);}
 }
}
// Reuse the indexed artwork for small collection portraits without allocating a canvas.
void portrait(int id,int x,int y,int size,bool hidden=false){
 int w=id/8,k=id%8;
 for(int j=0;j<size;j++)for(int i=0;i<size;i++){
  int off=((j*S+S/2)/size)*S+(i*S+S/2)/size;
  C c=w>=2?guestsPal[(id-16)*256+guestsIdx[(id-16)*S*S+off]]:
      w?foodPal[k*256+foodIdx[k*S*S+off]]:beast[k*S*S+off];
  if(c)dot(x+i,y+j,hidden?0x424e:c);
 }
}
void hero(const Fighter &f,int x,int foot,bool flip=false,bool flash=false,bool hidden=false){
 bool foil=!hidden&&shiny(f.seed,f.worldId);
 int r=hidden?0:f.form,tile=hidden?-1:customTile(f);
 C aura=foil?0xc5ff:tint[f.e];
 // A single body is drawn for every form. Preserve base art for other pairs.
 bool unique=f.link&&recipe(idOf(f),f.link-1);
 int hue=hidden||unique?0:f.link?accents[(f.link-1)/8]:tile>=0?0:r==2?gold:r?aura:0;
 sprite(f.kind,x,foot,flip,flash,f.worldId,foil,hidden,hue,tile);
 if(foil||r){
  for(int j=0;j<(foil?10:5);j++){
   int offset=(tick/2+j*23)%S;
   spark(x+(j%2?1:-1)*(S/3+(j*13)%15),foot-offset,1+(tick/5+j)%3,foil?cream:aura);
  }
 }
}
void logo(const char*s,int mid,int y,int z){
 int x=mid-(length(s)*(6*z+1)-z-1)/2;
 for(int pass=0;pass<3;pass++)
 for(int a=0;s[a];a++)for(int i=0;i<5;i++)for(int j=0;j<7;j++)
 if(alphabet[glyph(s[a])][i]>>j&1){
  int u=x+a+(6*a+i)*z+(6-j)/2,v=y+j*z;
  if(pass==0)rect(u-2,v-2,z+5,z+7,ink);
  if(pass==1)rect(u,v+2,z,z+1,0xa186);
  if(pass==2){rect(u,v,z,z,j<3?cream:j<5?gold:0xfbe8);
   if(j==0||!(alphabet[glyph(s[a])][i]>>(j-1)&1))rect(u,v,z,1,0xffff);}
 }
}
void hud(int side){
 Fighter &f=team[side];int w=W/2-12,x=side?W-w-5:5;
 if(duo)print(x,2,side?"P2":"P1",gold);
 print(x+18*duo,2,f.name);print(x+w-30,2,element[f.e],tint[f.e]);
 rect(x,11,w-42,4,shade);rect(x,11,(w-42)*f.life/f.hp,4,f.life*3<f.hp?red:mint);
 for(int j=0;j<3;j++)spark(x+w-39+6*j,13,2,j<f.gems?gold:shade);
 print(x+w-18,10,num(f.life));
}
void fight(){
 hud(0);hud(1);int mid=W/2;
 rect(mid-1,1,2,15,shade);
 for(int i=0;i<2;i++){
  int x=i?W*3/4:W/4,d=i?-1:1;
  bool impact=phase&&fx!=2&&age>=4&&age<10;
  if(phase&&fx!=2&&i==who&&age<10)x+=d*(age<5?age:10-age)*5;
  if(impact&&i!=who)x-=d*6;
  rect(x-S/3,ground-1,S*2/3,3,ink);
  int hop=team[i].worldId&&phase&&i==who&&fx!=2&&age<10?age*(10-age)/3:0;
  hero(team[i],x,ground-((tick/9+i)%2)-hop,i,impact&&i!=who&&age<6);
  if(team[who].worldId&&phase&&fx!=2&&i!=who&&age>=4&&age<14){
   const C crumb[]={0x92c5,gold,0xff47,blue,cream,cream,red,0xff43};
   for(int j=0;j<9;j++){
    int u=x+(j-4)*(age-2),v=ground-S/2-(age-4)*(14-age)*(1+j%3)/2;
    rect(u,v,4,4,ink);rect(u,v,3,3,team[who].worldId==1?crumb[team[who].kind]:accents[team[who].worldId]);
   }
  }
  if(phase&&blocked[i]){
   for(int j=-19;j<=19;j++){
    int u=x+d*(S/2+2-j*j/38);
    rect(u,ground-28+j,3,1,blue);dot(u+1,ground-28+j,cream);
   }
  }
  if(phase&&fx!=2&&i!=who&&age>=4){
   int cy=ground-S/2;
   C c=fx?tint[strikeElement]:gold;
   if(fx&&age<15){
    int e=strikeElement;
    for(int n=-3;n<=3;n++){
     int reach=(age-3)*(5+(n*n%5));
     if(reach>S-1)reach=S-1;
     for(int j=0;j<reach;j++){
      int u=x+n*9,v=ground-j;
      if(e==0)u+=(j/5+age+n*8)%5-2;
      if(e==1){u+=(j/3+age)%9-4;v=ground-S+j;}
      if(e==2){u-=n*j/32;if(j%9==4)rect(u-4,v,9,2,c);}
      if(e==3){u+=((j/6*31+age/2)%15)-7;v=ground-S+j;}
      rect(u-2,v,4,1,c);dot(u,v,cream);
     }
    }
   }
   if(age<12){
    for(int j=-24;j<=24;j++){
     int dx=j*d,dy=j;
     if(fx&&strikeElement==3)dx=(j*7&15)-8;
     rect(x+dx,cy+dy,4,1,c);dot(x+dx+1,cy+dy,cream);
    }
    for(int j=0;j<16;j++)spark(x+(int(j*43%17)-8)*(age-3)/2,cy+(j*29%19-9)*(age-3)/2,2,c);
   }
   int y=cy-age;
   rect(x-21,y-2,42,11,ink);center(x,y,num(damage),critical?gold:cream);
  }
 }
 if(stage){
  const char* places[]={"","I  MOON GATE","II  CLOISTER","III  CRYPT","IV  FROST","V  ECLIPSE"};
  rect(mid-41,H-25,82,10,ink);const char* stops[]={"","I  DINER","II  ORCHARD","III  STORE","IV  SUNSET","V  FAIR"};
  center(mid,H-24,world>=2?courses[world-2][stage-1]:world==1?stops[stage]:places[stage],gold);
 }
 if(duo){
  char s[]="ROUND 1  0-0";s[6]+=bout-1;s[9]+=score[0];s[11]+=score[1];
  rect(mid-41,H-25,82,10,ink);center(mid,H-24,s,gold);
 }
 int y=H-10;
 if(!phase&&duo){
  rect(mid-1,H-12,2,11,shade);
  for(int i=0;i<2;i++){
   int x=W*(2*i+1)/4;
   if(pick[i]>=0){rect(x-30,H-13,60,12,mint);center(x,y,"READY!",ink);}
   else if(notice&&unready==i)center(x,y,"NEEDS 3 GEMS",gold);
   else if(W==240)center(x,y,i?"J HIT K SPC L GRD":"A HIT S SPC D GRD",cream);
   else center(x,y,i?"J HIT  K SPCL  L GUARD":"A HIT  S SPCL  D GUARD",cream);
  }
 }else if(!phase){
  if(notice)center(mid,y,"SPECIAL NEEDS 3 GEMS",gold);
  else for(int j=0;j<3;j++){
   int x=W*(2*j+1)/6;
   const char* labels[]={"A HIT","S SPECIAL","D GUARD"};
   if(chosen==j)rect(x-W/6+2,H-13,W/3-4,12,gold);
   center(x,y,labels[j],chosen==j?ink:j==1&&team[0].gems<3?blue:cream);
  }
 }else{
  print(5,y,length(team[who].name)>9?"HYBRID":team[who].name,gold);center(mid,y,fx==1?(moveName(team[who])):fx==2?"GUARD":"STRIKE");
  if(critical)print(W-36,y,"CRIT!",red);else if(fx!=2&&blocked[1-who])print(W-36,y,"BLOCK",blue);
 }
}
void draw(){
 int m=W/2,h=H/2;
 rect(0,0,W,H,ink);
 int a=arena();
 int shown=scene==Dex?dexId/8:scene==Picker?selection:world;
 if(shown>=2){
  int stageMap[]={0,1,2,4,3};
  int bg=(shown-2)*5+(shown==5?a:stageMap[a]);
  for(int i=0;i<B*W;i++)pixels[Y*W+i]=sceneryPal[bg*256+sceneryIdx[bg*W*B+i]];
 }else if(shown==1){
  const int scenes[]={0,1,2,1,3};
  int p=scene==Home?1:scenes[a];
  for(int i=0;i<B*W;i++){
   C color=countryPal[p*256+countryIdx[p*B*W+i]];
   if(a==3)color=(color&0xf800)|((color&0x7c0)>>1)|((color&30)>>1);
   pixels[Y*W+i]=color;
  }
 }else for(int i=0;i<B*W;i++)pixels[Y*W+i]=keep[a*B*W+i];
 if(scene==Fight)rect(0,0,W,18,ink);
 // Reserve the darkest and brightest greens for the duellists.
 if(green&&(scene==Fight||scene==Profile||scene==Album||scene==Result)){
  for(int y=Y+4;y<ground;y++)for(int x=W/12;x<W-W/12;x++){
   int d=x>m?x-m:m-x;
   if(d<W/12)continue;
   C &p=pixels[y*W+x];
   int l=(p>>11)*6+((p>>5)&63)*5+(p&31)*2;
   if(d<W/8||d>W*3/8){if(l<50||l>455)continue;}
   p=l<194?shade:0x9670;
  }
 }
 for(int i=0;i<25;i++){
  int x=(i*73+tick/3)%W,y=ground-(tick/2+i*47)%(B*3/4);
  if((tick+i*17)%45<4)spark(x,y,2,gold);else dot(x,y,gold);
 }
 int bob=(tick/9)%2;
 if(scene==Dex){
  int w=dexId/8,k=dexId%8,total=0;
  auto known=[](int id){return journal.champ[id]||((worldPtr(id/8)->seen>>(id%8))&1);};
  for(int i=0;i<48;i++)if(known(i))total++;
  print(5,4,"BARCODEDEX",gold);center(m,4,titles[w],accents[w]);
  print(W-41,4,num(total),mint);print(W-26,4,"/48",mint);
  int tile=W==240?29:38,left=W-4*tile-9,top=h-tile-3;
  box(left-5,top-5,4*tile+10,tile*2+22);
  for(int i=0;i<8;i++){
   int id=w*8+i,x=left+i%4*tile,y=top+i/4*tile;
   rect(x,y,tile-1,tile-1,k==i?gold:shade);
   rect(x+1,y+1,tile-3,tile-3,k==i?0x31ad:ink);
   portrait(id,x+2,y+2,tile-5,!known(id));
   if(journal.stars[id])spark(x+tile-6,y+4,3,gold);
  }
  U seed=showStar?journal.stars[dexId]:journal.champ[dexId];
  Fighter f=summon(seed?seed:1,w);dress(f,k);
  if(seed)develop(f,partner(f));
  int cx=(left-5)/2;
  hero(f,cx,ground-bob,false,false,!known(dexId));
  rect(cx-51,ground-1,102,11,ink);
  center(cx,ground+1,known(dexId)?typeName(f):"UNDISCOVERED",known(dexId)?gold:blue);
  int y=top+tile*2+2,x=left+tile*2;
  if(seed){
   print(left+3,y,"LV",mint);print(left+19,y,num(1+xpOf(f)/6));
   print(left+38,y,shiny(seed,w)?"SHINY":f.link?"FUSED":f.form==2?"ASCENDED":f.form?"EVOLVED":"FOUND",gold);
   if(journal.stars[dexId])print(left+tile*4-16,y,"S",mint);
  }else center(x,y,known(dexId)?"RESCAN TO USE":"SCAN TO REVEAL",mint);
  center(m,H-10,"A/D PICK  W WORLD  S SHINY  ENTER USE");
 }else if(scene==Forge){
  center(m,4,notice?"NO SPECIAL PAIR YET":recipe(idOf(team[0]),linkId)?"- SIGNATURE FUSION -":"- FUSION FORGE -",gold);
  if(linkId<0){
   box(m-107,h-27,214,55);center(m,h-16,"NO PARTNER YET",gold);
   center(m,h-3,"SUMMON A CHAMPION IN ANOTHER");
   center(m,h+10,"WORLD THEN RETURN HERE",mint);
   center(m,H-10,"ESC BACK");
  }else{
   Fighter f=summon(team[0].seed);develop(f,linkId);
   hero(f,W/4-4,ground-bob);
   int x=m+52;box(x-61,h-42,122,87);
   center(x,h-34,f.name,gold);
   center(x,h-21,typeName(f));center(x,h-11,"+",mint);
   Fighter donor=summon(journal.champ[linkId],linkId/8);dress(donor,linkId%8);
   print(x-51,h-1,typeName(donor),accents[linkId/8]);print(x+19,h-1,element[donor.e],tint[donor.e]);center(x,h+10,titles[linkId/8],blue);
   center(x,h+26,moveName(f),gold);
   center(m,H-10,"A/D PICK  S ART  ENTER FUSE  U UNLINK");
  }
 }
 else if(scene==Picker){
  center(m,4,previous==Home?"CHOOSE YOUR WORLD":"CHOOSE RIVAL WORLD",accents[selection]);
  int bx=W-132;
  box(bx,h-46,125,92);
  for(int j=0;j<6;j++){
   int y=h-38+14*j;
   if(j==selection)rect(bx+5,y-2,115,11,accents[j]);
   print(bx+9,y,num(j+1),j==selection?ink:accents[j]);
   print(bx+22,y,titles[j],j==selection?ink:cream);
  }
  sprite((tick/40)%8,bx/2,ground-bob,false,false,selection);
  center(m,H-10,"1-6 PICK    A/D VIEW    ENTER CHOOSE");
 }else if(scene==Home){
  center(m,4,titles[world],accents[world]);
  sprite(0,S/2+2,ground-bob,false);sprite(1,W-S/2-2,ground-1+bob,true);
  logo("BARCODE",m,Y+9,W==240?3:4);logo("QUEST",m,Y+(W==240?36:43),W==240?4:5);
  box(m-48,ground-7,96,19);center(m,ground-1,notice?"ROSTER EMPTY":"> ENTER START",bob?cream:gold);
  center(m,H-10,"W WORLD B DEX 2 PVP R LIST H HELP C RGB",mint);
#ifdef ZERO
  if(world==1){
   print(5,4,online==1?"O NET ON":"O NET OFF",gold);
   if(online==2){
    box(m-139,h-33,278,66);
    center(m,h-22,"SEND PRODUCT CODES TO OPEN FOOD FACTS",gold);
    center(m,h-7,"FOR FOOD MATCHES THIS SESSION");
    center(m,h+10,"Y ENABLE    N STAY OFFLINE",mint);
   }
  }
#endif
 }else if(scene==Scan||scene==Gate){
  center(m,4,duo?scene==Scan?"- PLAYER 1 SUMMON -":"- PLAYER 2 SUMMON -":scene==Scan?"- SUMMON CHAMPION -":"- SUMMON RIVAL -",gold);
  box(m-87,h-30,174,58);
  if(!used){
   for(int i=0;i<115;i++)if(((i*i*17+i*3)>>2)&4)rect(m-57+i,h-21,1,20,cream);
   rect(m-67,h-21+tick%19,134,2,red);
  }else center(m,h-15,input+(used>26?used-26:0));
  const char* prompt=W==240?"ENTER SCAN U173":"ENTER OPEN CAMERA";
  const char* err=W==240?"CHECK U173 / I2C OR CODE":"CHECK CAMERA OR CODE";
  center(m,h+8,overflow?"TOO LONG - DEL TO CLEAR":notice?err:reading?(W==240?"U173 SCANNING":"OPENING CAMERA"):used?"ENTER TO SUMMON":prompt,gold);
  rect(m-79,h+31,158,13,ink);
  if(scene==Gate&&!reading&&!used){
   print(m-74,h+34,"W RIVAL",accents[guest]);print(m-20,h+34,titles[guest]);
  }else center(m,h+34,reading?"ENTER CANCEL":"OR TYPE DIGITS",cream);
  center(m,H-10,scene==Gate&&!duo?"T TOWER     X RANDOM":"X RANDOM    ESC BACK",mint);
 }else if(scene==Profile||scene==Album){
  Fighter f=scene==Album?trained(book.seeds[pos]):team[0];
  center(m,4,scene==Album?"- ROSTER -":duo?"- PLAYER 1 -":"- CHAMPION -",gold);
  if(scene==Album){print(5,4,num(pos+1));print(24,4,"/");print(32,4,num(book.count));}
  hero(f,W/4-3,ground-bob);
  if(!duo){
   int xp=xpOf(f);
   print(W-52,4,"LV",mint);print(W-34,4,num(1+xp/6),cream);
   rect(W-20,5,18,5,shade);rect(W-20,5,xp==54?18:(xp%6)*3,5,gold);
  }
  int x=m-10;box(x,h-42,124,87);
  center(x+62,h-34,f.name,f.link?mint:f.rare?gold:cream,length(f.name)>9?1:2);
  print(x+9,h-14,typeName(f),mint);print(x+78,h-14,element[f.e],tint[f.e]);
  rect(x+9,h-4,106,1,shade);
  print(x+9,h+2,"HP    AT   DF   SP",gold);
  print(x+9,h+13,num(f.hp));print(x+45,h+13,num(f.at));print(x+75,h+13,num(f.df));print(x+105,h+13,num(f.sp));
  center(x+62,h+29,moveName(f),tint[f.e]);
  int cx=W/4-3;
  if(f.rare||shiny(f.seed,f.worldId)||f.form||f.link){
   rect(cx-52,ground-2,104,12,ink);
   center(cx,ground,shiny(f.seed,f.worldId)?(f.rare?"SHINY RARE":"SHINY"):f.link?"FUSION":f.form==2?"ASCENDED":f.form?"EVOLVED":"RARE!",gold);
  }
  center(m,H-10,scene==Album?"A/D BROWSE    ENTER PICK":duo?"ENTER THEN PASS TO PLAYER 2":"F FUSE   ENTER CHALLENGE   ESC HOME");
 }else if(scene==Fight)fight();
 else if(scene==Result&&duo){
  int w=score[0]+score[1]&&team[1].life?1:0;bool over=score[w]==2;
  center(m,4,"- DUEL -",gold);
  hero(team[w],W/4-4,ground-bob);
  box(m-12,h-36,126,76);int x=m+51;
  center(x,h-26,w?"PLAYER 2":"PLAYER 1",gold,2);
  char s[]="WINS ROUND 1",t[]="ROUNDS  0-0";
  s[11]+=bout-1;t[8]+=score[0];t[10]+=score[1];
  center(x,h-3,over?"WINS THE DUEL!":s);
  center(x,h+10,t);
  if(over){
   int n=length(num(tally[0]));
   print(x-42,h+25,"DUELS WON",mint);print(x+18,h+25,num(tally[0]),mint);
   print(x+18+6*n,h+25,"-",mint);print(x+24+6*n,h+25,num(tally[1]),mint);
  }
  center(m,H-10,over?"R REMATCH    ENTER NEW PLAYER 2":"ENTER NEXT ROUND");
 }else if(scene==Result){
  bool won=team[0].life;
  center(m,4,stage?titles[world]:"- DUEL -",gold);
  Fighter victor=won||evolved?trained(team[0].seed):team[1];
  hero(victor,W/4-4,ground-bob);
  box(m-12,h-36,126,76);int x=m+51;
  center(x,h-26,won?(stage==5?"CROWNED":"VICTORY"):"DEFEAT",won?gold:red,2);
  int xp=xpOf(team[0]);
  print(x-48,h-4,"LV",mint);print(x-29,h-4,num(1+xp/6));
  print(x+4,h-4,xpGain==3?"+3 XP":xpGain?"+1 XP":"MAX",gold);
  rect(x-48,h+6,96,3,shade);rect(x-48,h+6,xp==54?96:16*(xp%6),3,mint);
  if(evolved||leveled)center(x,h+13,evolved?"EVOLUTION!":"LEVEL UP!",gold);
  else{print(x-35,h+13,stage?"FLOOR":"WINS");print(x+12,h+13,num(stage?stage:book.wins));}
  center(x,h+24,stage?"R RESTART":"R REMATCH",mint);
  center(m,H-10,stage&&stage<5&&won?"ENTER NEXT FLOOR":"ENTER NEW RIVAL");
 }else{
  center(m,4,"- FIELD GUIDE -",gold);box(m-109,h-46,218,94);
  center(m,h-38,"FIRE > WOOD > VOLT > WATER > FIRE",mint);
  center(m,h-27,"A HIT   D GUARD   BOTH +1 GEM");
  center(m,h-16,"S SPECIAL   3 GEMS   DOUBLE HIT");
  center(m,h-5,"GUARD FIRST   TAKE HALF DAMAGE");
  center(m,h+6,"B DEX   F FUSE ON PROFILE",gold);
  center(m,h+17,"2P DUEL   ASD / JKL   BEST OF 3",blue);
  print(m-77,h+32,"BEST");print(m-45,h+32,num(book.best));print(m+6,h+32,"CROWNS");print(m+52,h+32,num(book.crowns));
  center(m,H-10,"ENTER RETURN");
 }
 if(green)for(int i=0;i<W*H;i++){
  C c=pixels[i];int l=(c>>11)*6+((c>>5)&63)*5+(c&31)*2;
  pixels[i]=greens[(l>104)+(l>226)+(l>388)];
 }
}
extern "C" {
C* render(){draw();return pixels;}
void step(){advance();}
void press(int k){key(k);}
void palette(int g){green=g;}
void randomize(U s){dice.s=s|1;}
int scanning(){return reading;}
int audioEvent(){int i=sound;sound=0;return i;}
int submitCode(const unsigned char* bytes,int n){
 if(!reading||!bytes||n<1||n>8000)return 0; // the largest QR code holds 7089 digits
 while(n&&(bytes[n-1]==13||bytes[n-1]==10))--n;
 if(!n)return 0;
 U h=2166136261u; // same result as hash(), without copying the text
 for(int i=0;i<n;i++){if(!bytes[i])return 0;h=(h^bytes[i])*16777619u;}
#ifdef ZERO
 if((scene==Gate?guest:world)==1)recordGtin(bytes,n,h|1);
#endif
 accept(h|1);return 1;
}
void failed(){reading=false;notice=45;}
Save* dataPtr(){return &book;}
int dataSize(){return sizeof(book);}
void validate(){
 for(int j=0;j<worldCount;j++){
  Save &b=*worldPtr(j);
  if(b.version!=version||b.count>24)b=Save{version};
  for(unsigned i=0;i<b.count;i++)if(!(b.seeds[i]&1)){b=Save{version};break;}
 }
}
#ifdef ZERO
U lastGtinSeed;
char lastGtin[15];
void recordGtin(const unsigned char* bytes,int n,U seed){
 if(n!=8&&n!=12&&n!=13&&n!=14)return;
 for(int i=0;i<n;i++)if(bytes[i]<'0'||bytes[i]>'9')return;
 for(int i=0;i<n;i++)lastGtin[i]=bytes[i];
 lastGtin[n]=0;lastGtinSeed=seed;
}
const char* pendingGtin(){return lastGtin;}
U takeSeed(){U s=lastGtinSeed;lastGtinSeed=0;return s;}
void applyMatch(U seed,int k){
 if(!seed||k<0||k>=8)return;
 int j=nextKind++%128;
 knownSeeds[j]=seed;knownKinds[j]=k;
 if(scene==Profile||scene==Gate){
  if(team[0].worldId==1&&team[0].seed==seed){team[0]=trained(seed);discover(team[0]);book.seen|=1u<<k;dirty=true;}
 }
}
#endif
int changed(){int res=dirty;dirty=false;return res;}
int state(){return scene;}
}
}
