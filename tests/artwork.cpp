// Compare each new pair at both playable sizes and in both directions.
#define main oldProgressionMain
#include "progression.cpp"
#undef main
#include <set>
#include <string>
#ifdef BQ_SD
FILE *card;
namespace quest {
bool loadTile(int tile,C* pixels){
 C pal[256];uint8_t codes[S*S];
 if(!card||fseek(card,16+tile*artStride,SEEK_SET)||fread(pal,sizeof pal,1,card)!=1||
    fread(codes,sizeof codes,1,card)!=1)return false;
 for(int i=0;i<S*S;i++)pixels[i]=pal[codes[i]];
 return true;
}
}
#endif
int main(int argc,char *argv[]){
 assert(argc==2);green=false;
 auto f=fopen(argv[1],"rb");assert(f);
#ifdef BQ_SD
 card=f;
#else
 assert(!useArt(artBytes()-1));
 assert(fread(artDest(),1,artBytes(),f)==size_t(artBytes())&&fgetc(f)==EOF);
 assert(useArt(artBytes()));
#endif
 std::set<std::string> bodies;
 for(int i=recipeCount;i<pairCount;i++){
  int p=pairAt(i),a=p/48,b=p%48;
  assert(pairOf(a,b)==i);
  fuseBodies(a,b);
  int n=0;for(C value:hybrid)n+=value!=0;
  assert(n>S*S/8);
  std::string art((char*)hybrid,sizeof hybrid);
  assert(bodies.insert(art).second);
  fuseBodies(b,a);assert(!memcmp(art.data(),hybrid,sizeof hybrid));
 }
 assert(bodies.size()==817);
 // A previously fused level-3 Burger must render immediately from its old bond.
 restoreTheme(0);remember(hash("1000"));assert(journal.champ[5]);
 restoreTheme(1);remember(hash("1001"));assert(journal.champ[9]);
 auto t=lookup(hash("1001"),1,true);t->bond=6;t->xp=12;
 Archive save=journal;journal={};memcpy(archivePtr(),&save,sizeof save);restoreArchive();
 accept(hash("1001"));assert(customTile(team[0])==-1&&team[0].link==6&&team[0].form==1&&xpOf(team[0])==12);
 assert(customTile(team[0])==-1);
 picture("burgwyrm");key('f');assert(scene==Forge&&linkId==5);picture("wyrmforge");
 key('u');assert(!team[0].link);keys("f\r");assert(team[0].link==6&&forged(pairOf(5,9)));
 keys("\r1001\r");assert(scene==Fight);picture("wyrmfight");
#ifdef BQ_SD
 card=nullptr;forgetTiles();fuseBodies(5,9);
 int n=0;for(C value:hybrid)n+=value!=0;assert(n>S*S/8);
#endif
 fclose(f);
 puts("817 illustrated pairs, reverse order and level-3 Burger + Wyrm OK");
}
