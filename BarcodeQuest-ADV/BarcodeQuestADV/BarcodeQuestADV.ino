#include <M5Cardputer.h>
#include <M5UnitQRCode.h>
#include <Preferences.h>
#include <SD.h>
#include <SPI.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#define BQ_SD // fusion, evolution and boss art comes from the microSD card
#include "engine.h"

Preferences saves;
const char* saveNames[]={"eclipse","pantry","farm","ocean","cyber","jurassic"};
M5UnitQRCodeI2C reader;
bool active=false;
uint32_t deadline, lastFrame;

// microSD: copy the bq folder from sdcard/ to the card. The game runs without it.
File art;
bool card=false;
bool quest::loadTile(int tile,quest::C *out){
 static uint16_t colors[256];
 static uint8_t row[quest::S];
 if(!art)return false;
 if(!art.seek(16+uint32_t(tile)*(512+quest::S*quest::S))||art.read((uint8_t*)colors,512)!=512)return false;
 for(int y=0;y<quest::S;y++){
  if(art.read(row,quest::S)!=quest::S)return false;
  for(int x=0;x<quest::S;x++)*out++=colors[row[x]];
 }
 return true;
}
void openCard(){
 SPI.begin(40,39,14,12);
 card=SD.begin(12,SPI,25000000);
 if(!card)return;
 art=SD.open("/bq/art.bin");
 uint32_t head[4]={};
 if(art&&(art.read((uint8_t*)head,16)!=16||head[0]!=0x31415142||head[2]!=quest::S||
    (head[1]!=186&&head[1]!=quest::firstExtra+quest::extraCount)||
    art.size()!=16+head[1]*(512+quest::S*quest::S)))art.close();
}

// Wireless duels. Uses the Wi-Fi in /bq/wifi.txt (name, then password). Without
// it, joins a BARCODEQUEST network nearby or starts one for the other player.
WiFiUDP udp;
const char *ownName="BARCODEQUEST",*ownKey="ECLIPSE8";
enum Net{Off,Trying,Looking,Up};
Net net=Off;
bool hosting=false;
uint32_t linkTime;
IPAddress friendIp;
unsigned beat;
void linkUp(bool host){
 hosting=host;net=Up;friendIp=IPAddress();
 udp.begin(42101);
 quest::setWireInfo(0,host?"WI-FI BARCODEQUEST":"WI-FI CONNECTED");
 quest::setWireInfo(1,host?"PASSWORD ECLIPSE8":"");
}
void linkStart(){
 String name,key;
 if(card){
  File f=SD.open("/bq/wifi.txt");
  if(f){name=f.readStringUntil('\n');key=f.readStringUntil('\n');name.trim();key.trim();f.close();}
 }
 WiFi.persistent(false);
 WiFi.mode(WIFI_STA);
 WiFi.setSleep(false);
 linkTime=millis();
 quest::setWireInfo(0,"STARTING WI-FI");quest::setWireInfo(1,"");
 if(name.length()){net=Trying;WiFi.begin(name.c_str(),key.length()?key.c_str():nullptr);}
 else{net=Looking;WiFi.scanNetworks(true);}
}
void linkStep(){
 if(quest::wireActive()&&net==Off)linkStart();
 if(net==Off)return;
 if(net==Trying){
  if(WiFi.status()==WL_CONNECTED)linkUp(false);
  else if(millis()-linkTime>15000){WiFi.disconnect();net=Looking;linkTime=millis();WiFi.scanNetworks(true);}
 }
 if(net==Looking){
  int n=WiFi.scanComplete();
  if(n>=0||n==WIFI_SCAN_FAILED){
   bool found=false;
   for(int i=0;i<n;i++)if(WiFi.SSID(i)==ownName)found=true;
   WiFi.scanDelete();
   if(found){net=Trying;linkTime=millis();WiFi.begin(ownName,ownKey);}
   else{WiFi.mode(WIFI_AP);WiFi.softAP(ownName,ownKey);linkUp(true);}
  }
 }
 if(net==Up){
  for(int i=0;i<20;i++){
   int n=udp.parsePacket();
   if(n<=0)break;
   uint8_t data[64];
   int got=udp.read(data,sizeof data);
   if(n==quest::wireSize()&&got==n&&quest::wireIn(data,n))friendIp=udp.remoteIP();
  }
  if(!quest::wirePeer())friendIp=IPAddress();
  if(beat++%3==0)if(auto out=quest::wireOut()){
   for(int i=0;i<2;i++){
    IPAddress to=i?friendIp:hosting?WiFi.softAPBroadcastIP():WiFi.broadcastIP();
    if(i&&uint32_t(friendIp)==0)break;
    if(udp.beginPacket(to,42101)){udp.write((const uint8_t*)out,quest::wireSize());udp.endPacket();}
   }
   return;
  }
 }
 if(!quest::wireActive()&&(net!=Up||!quest::bye)){
  udp.stop();WiFi.scanDelete();WiFi.softAPdisconnect(true);WiFi.disconnect(true);WiFi.mode(WIFI_OFF);net=Off;
 }
}
void setup(){
 auto cfg=M5.config();
 M5Cardputer.begin(cfg,true);
 M5Cardputer.Display.setRotation(1);
 M5Cardputer.Display.setSwapBytes(true);
 saves.begin("bquest",false);
 for(int i=0;i<quest::worldCount;i++)
  saves.getBytes(saveNames[i],quest::worldPtr(i),sizeof quest::book);
 quest::restoreTheme(saves.getUChar("world",saves.getBool("mayhem",false)?1:0));
 quest::validate();
 auto savedSize=saves.getBytesLength("dex1");
 if(quest::archiveFits(savedSize))
  saves.getBytes("dex1",&quest::journal,savedSize);
 quest::restoreArchive();
 quest::nextSet(); // no clock here: a finished daily set unlocks the next one at start
 openCard();
 quest::setWireless(1);
 quest::randomize(esp_random());
 M5Cardputer.Speaker.setVolume(55);
}
void loop(){
 M5Cardputer.update();
 auto &kb=M5Cardputer.Keyboard;
 if(kb.isChange()&&kb.isPressed()){
  auto &keys=kb.keysState();
  if(keys.enter)quest::press(13);
  else if(keys.del)quest::press(8);
  else if(!keys.word.empty())quest::press(keys.word.back());
 }
 if(quest::reading&&!active){
  active=reader.begin(&Wire,UNIT_QRCODE_ADDR,2,1,100000U);
  if(active){
   reader.setTriggerMode(MANUAL_SCAN_MODE);
   reader.setDecodeTrigger(true);
   deadline=millis()+12000;
  }else quest::failed();
 }
 if(active&&!quest::reading){reader.setDecodeTrigger(false);active=false;}
 if(quest::changed()){
  saves.putBytes(saveNames[quest::theme()],&quest::book,sizeof quest::book);
  saves.putUChar("world",quest::theme());
  saves.putBytes("dex1",&quest::journal,sizeof quest::journal);
 }
 if(millis()-lastFrame<40){ // between game steps: draw the movement in between
  static uint32_t drawn;
  if(millis()-drawn<18){delay(1);return;}
  drawn=millis();
  quest::setBlend((drawn-lastFrame)*256/40);
  M5Cardputer.Display.pushImage(0,0,240,135,quest::render());
  return;
 }
 lastFrame=millis()-lastFrame<80?lastFrame+40:millis();
 if(active){
  if(reader.getDecodeReadyStatus()==1){
   uint16_t n=reader.getDecodeLength();
   uint8_t code[98]={};
   // Reject incomplete I2C reads instead of filling missing bytes with 0xff.
   bool ok=false;
   if(n&&n<=sizeof code){
    Wire.beginTransmission(UNIT_QRCODE_ADDR);
    Wire.write(uint8_t(UNIT_QRCODE_DATA_REG & 255));
    Wire.write(uint8_t(UNIT_QRCODE_DATA_REG >> 8));
    if(Wire.endTransmission(false)==0 && Wire.requestFrom(uint8_t(UNIT_QRCODE_ADDR),size_t(n))==n){
     for(int i=0;i<n;i++)code[i]=Wire.read();
     ok=quest::submitCode(code,n);
    }
   }
   if(!ok)quest::failed();
  }else if(int32_t(millis()-deadline)>=0)quest::failed();
 }
 quest::step();
 linkStep();
 int toneId=quest::audioEvent();
 const int hz[]={0,640,988,330,130,220,98,1320};
 if(auto pcm=quest::combatPCM(toneId))M5Cardputer.Speaker.playRaw(pcm,quest::combatSize(),quest::combatRate(),false,1,0,true);
 else if(toneId>0&&toneId<8)M5Cardputer.Speaker.tone(hz[toneId],toneId==1?24:125);
 quest::setBlend(0);
 M5Cardputer.Display.pushImage(0,0,240,135,quest::render());
}
