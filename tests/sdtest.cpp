// The ADV with art on a card must look the same as with art in flash, and still play without the card.
#include "engine.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
using namespace quest;
FILE *card;
#ifdef BQ_SD
namespace quest{bool loadTile(int tile,C *out){
 static uint16_t pal[256];static uint8_t idx[S*S];
 if(!card||fseek(card,16+long(tile)*(512+S*S),SEEK_SET)||fread(pal,1,512,card)!=512||fread(idx,1,S*S,card)!=S*S)return false;
 for(int i=0;i<S*S;i++)out[i]=pal[idx[i]];return true;
}}
#endif
U all=1;
void look(){draw();for(C c:pixels)all=(all^c)*16777619u;}
int main(int n,char **v){
 green=false;card=n>1?fopen(v[1],"rb"):nullptr;
#ifndef BQ_SD
 assert(card&&fread(artDest(),1,artBytes(),card)==size_t(artBytes())&&useArt(artBytes()));
#endif
 for(int i=0;i<48;i++)for(U s=1;;s+=2)if(summon(s,i/8).kind==i%8){journal.champ[i]=s;break;}
 scene=Gallery;
 for(entry=0;entry<pairCount+6;entry+=entry<recipeCount?1:entry<pairCount-60?53:1){
  if(entry<pairCount)stamp(pairAt(entry)/48,pairAt(entry)%48);else journal.legends[entry-pairCount]=1;
  look();
 }
 scene=League;for(roundId=0;roundId<7;roundId++)look();
 for(int id=0;id<48;id++){
  restoreTheme(id/8);auto t=lookup(journal.champ[id],id/8,true);
  for(int x:{12,30})for(int p=0;p<3;p++){t->xp=x;t->reserved=p;team[0]=trained(journal.champ[id],id/8);scene=Profile;look();}
 }
 printf("%u\n",all);
}
