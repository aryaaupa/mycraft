// MYCRAFT sandbox. AI-assisted implementation (OpenAI ChatGPT, Dec 2026).
// Course concepts: arrays, GPIO, FSM, ADC, timer interrupts, SPI LCD and DAC.
// See COURSE_MAP.md and CHECKOUT_GUIDE.md. No heap, floating point, framework or framebuffer.
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "../inc/ST7735.h"
#include "../inc/Clock.h"
#include "../inc/LaunchPad.h"
#include "../inc/Timer.h"
#include "../inc/ADC1.h"
#include "Switch.h"
#include "Sound.h"
#include "LED.h"
#define UP 1u
#define DOWN 2u
#define MINE 4u
#define BUILD 8u
#define CREAM 0xFF9C
#define INK 0x294A
#define SKY 0xC73F
#define PINK 0xFBB7
#define RED 0xE986
#define YELLOW 0xFF26
#define GRASS 0x8DF1
#define CPU_HZ 80000000u
#ifndef MYCRAFT_LCD_TAB
#define MYCRAFT_LCD_TAB INITR_REDTAB
#endif
#ifndef MYCRAFT_TEST_MODE
#define MYCRAFT_TEST_MODE 5
#endif
static const char nickname[]="MUCHI";
typedef enum {MENU,HELP,PLAY,ENDING} Screen;
static Screen screen=MENU;
static uint8_t lang,helpPage;
static const char *word(const char *en,const char *es){if(lang)return es;return en;}
// A single-slot mailbox and semaphore, following the course foreground/background pattern.
// Only this ISR acquires inputs. Main copies/clears them in a very short critical section.
static volatile uint32_t adcSample,buttons,presses,ready;
volatile uint32_t MyCraft_MissedFrames;
static uint8_t debounce[4];
static uint32_t idleBits,buttonMap[4]={1,2,4,8};
static uint32_t readButtons(void){
 uint32_t raw=(Switch_In()^idleBits)&15u,result=0;
 for(int i=0;i<4;i++)if(raw&buttonMap[i])result|=1u<<i;
 return result;
}
void TIMG12_IRQHandler(void){
 if(TIMG12->CPU_INT.IIDX==1){
  uint32_t raw=readButtons();adcSample=ADCin();
  for(uint32_t i=0;i<4;i++){
   uint32_t bit=1u<<i;
   if((raw&bit)==(buttons&bit))debounce[i]=0;
   else{debounce[i]++;if(debounce[i]==2){buttons^=bit;debounce[i]=0;if(buttons&bit)presses|=bit;}}
  }
  if(ready)MyCraft_MissedFrames++;
  ready=1;
 }
}
// Fixed 5x7 pixel font; explicit pixel positioning, independent of driver cursor spacing.
static const uint8_t font5x7[][7]={
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},
 {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
 {7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
 {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
 {14,17,17,15,1,1,14}};
static void label(int x,int y,const char *text,uint16_t color,int scale){
 for(;*text;text++,x+=6*scale){
  unsigned char c=(unsigned char)*text;
  if(c>='a'&&c<='z')c-=32;
  int index=c>='A'&&c<='Z'?c-'A':c>='0'&&c<='9'?26+c-'0':-1;
  for(int row=0;row<7;row++){
   uint8_t bits=index>=0?font5x7[index][row]:0;
   if(c==':')bits=(row==2||row==5)?4:0;
   if(c=='/')bits=(row==0?1:row==1?2:row<4?4:row==4?8:16);
   if(c=='-')bits=row==3?14:0;
   if(c=='+')bits=row==3?14:(row==2||row==4)?4:0;
   if(c=='>')bits=row==1?8:row==2?4:row==3?2:row==4?4:row==5?8:0;
   if(c=='!')bits=row<5||row==6?4:0;
   if(c=='=')bits=row==2||row==4?14:0;
   if(c=='.')bits=row==6?4:0;
   if(c==39)bits=row<2?4:0;
   for(int col=0;col<5;col++)if(bits&(16>>col)){
    int glyphX=x+col*scale,glyphY=y+row*scale;
    if(glyphX>=0&&glyphY>=0&&glyphX+scale<=128&&glyphY+scale<=160)
     ST7735_FillRect(glyphX,glyphY,scale,scale,color);
   }
  }
 }
}
static void str(int x,int y,const char *s,uint16_t c){label(x*6,y*8,s,c,1);}
static void digits(int x,int y,uint32_t n,int scale){
 char text[6]; uint32_t place=10000; int i=0,started=0;
 while(place){uint32_t digit=n/place;n=n%place;
  if(digit||started||place==1){text[i++]='0'+digit;started=1;}place=place/10;
 }text[i]=0;label(x,y,text,0x294A,scale);
}
static void number(int x,int y,uint32_t n){digits(x*6,y*8,n,1);}
static const char minerArt[8][9]={
 "11111110",
 "12222210",
 "12626210",
 "12222210",
 "43333340",
 "43333340",
 "05505500",
 "05505500"
};
static const char slimeArt[8][9]={
 "33333330",
 "36336330",
 "33363330",
 "33666330",
 "00333000",
 "00333000",
 "03303300",
 "03303300"
};
static const char rabbitArt[8][9]={
 "02002000",
 "02002000",
 "02222000",
 "02262000",
 "22222200",
 "22622220",
 "02222200",
 "02002000"
};
static const char butterflyArt[8][9]={
 "00000000",
 "33000330",
 "33303330",
 "03333300",
 "00344300",
 "03333300",
 "33000330",
 "00000000"
};
static uint16_t spriteColor(char n,uint8_t kind){
 if(kind==1){ // green slime
   switch(n){case '3':return 0x56C8;case '6':return 0x0000;case '4':return 0x1B42;default:return 0xFFFF;}
 }
 if(kind==2){ // white rabbit
   switch(n){case '2':return 0xFFFF;case '6':return 0xF9B6;default:return 0xFFFF;}
 }
 if(kind==3){ // butterfly
   switch(n){case '3':return 0xF99F;case '4':return 0x4208;default:return 0xFFFF;}
 }
 switch(n){case '1':return 0x39C7;case '2':return 0xFCAE;
 case '3':return 0x05B6;case '4':return 0xFCAE;
 case '5':return 0x21A9;case '6':return 0x0000;default:return 0xFFFF;}
}
static void sprite8(int sx,int sy,const char art[8][9],uint8_t kind){
 int x,y;
 for(y=0;y<8;y++)for(x=0;x<8;x++){
   char n=art[y][x];
   if(n!='0')ST7735_DrawPixel(sx+x,sy+y,spriteColor(n,kind));
 }
}

static void heart(int x,int y,uint16_t c){
 ST7735_FillRect(x,y,2,2,c);ST7735_FillRect(x+3,y,2,2,c);
 ST7735_FillRect(x,y+2,5,2,c);ST7735_FillRect(x+1,y+4,3,1,c);ST7735_DrawPixel(x+2,y+5,c);
}
// Editable tile world, 64 x 18; 8 pixel tiles, 16 columns visible.
enum {AIR,DIRT,GRASSBLOCK,STONE,WOOD,LEAF,ORE,PLANK};
#define WW 64
#define WH 18
static uint8_t world[WH][WW],stock[8],selected,face,dirty;
static uint16_t score;
static uint8_t health,night;
static int aimX,aimY,oldAimX,oldAimY;
static int px,py,cam,vy,slimeX,slimeY,rabbitX,butterflyX;
static uint32_t tick;
static uint32_t mineTime,buildTime,hitTime,previousHeld,comboUsed;
static int previousX[4],previousY[4];
static int drawnCam=-1;
static uint8_t cache[WH][16];
static uint8_t block(int x,int y){
 if(x<0||x>=WW||y>=WH)return STONE;
 if(y<0)return AIR;
 return world[y][x];
}
static int solid(int x,int y){uint8_t b=block(x,y);return b!=AIR&&b!=LEAF;}
static int blocked(int x,int y){
 return solid(x/8,y/8)||solid((x+7)/8,y/8)||solid(x/8,(y+7)/8)||solid((x+7)/8,(y+7)/8);
}
static void resetGame(void){
 for(int y=0;y<WH;y++)for(int x=0;x<WW;x++)world[y][x]=AIR;
 for(int x=0;x<WW;x++){
  int h=10;
  if((x/8)%3==1)h=11;
  for(int y=h;y<WH;y++){
   if(y==h)world[y][x]=GRASSBLOCK;
   else if(y<h+3)world[y][x]=DIRT;
   else if((x*13+y*7)%17==0)world[y][x]=ORE;
   else world[y][x]=STONE;
  }
  if(x%11==6){for(int y=h-3;y<h;y++)world[y][x]=WOOD;
   for(int y=h-5;y<=h-4;y++)for(int dx=-1;dx<=1;dx++)world[y][x+dx]=LEAF;}
 }
 for(int x=20;x<28;x++)for(int y=14;y<16;y++)world[y][x]=AIR;
 for(int i=0;i<8;i++)stock[i]=0;
 stock[PLANK]=8;selected=PLANK;face=1;px=16;py=72;vy=0;cam=0;tick=0;score=0;mineTime=0;buildTime=0;hitTime=0;previousHeld=0;comboUsed=0;
 health=5;night=0;aimX=3;aimY=8;oldAimX=-1;oldAimY=0;
 slimeX=92;slimeY=72;rabbitX=48;butterflyX=60;drawnCam=-1;dirty=1;
 for(int i=0;i<4;i++)previousX[i]=-1;
}
static void tile(int sx,int y,uint8_t b){
 static const uint16_t colors[]={0x867F,0x9248,0x9248,0x8410,0xA2C4,0x34A4,0x8410,0xD4A6};
 int x=sx*8,yy=y*8;
 uint16_t color=colors[b];
 if(b==AIR&&night)color=0x218A;
 if(b==AIR&&y>=13)color=0x31A6;
 ST7735_FillRect(x,yy,8,8,color);
 if(b==GRASSBLOCK)ST7735_FillRect(x,yy,8,3,0x45A4);
 if(b==DIRT||b==GRASSBLOCK||b==STONE||b==ORE){
  uint16_t c=b==ORE?0x07FF:b==STONE?0xBDF7:0xB36A;
  ST7735_FillRect(x+1,yy+4,2,2,c);ST7735_FillRect(x+5,yy+6,2,1,c);
 }else if(b==WOOD||b==PLANK){ST7735_FillRect(x+2,yy,1,8,0x8A83);ST7735_FillRect(x+5,yy+3,2,1,0x8A83);}
 else if(b==LEAF){ST7735_FillRect(x+1,yy+1,3,2,0x6E46);ST7735_FillRect(x+5,yy+5,2,2,0x2463);}
}
static void hud(void){
 static const uint16_t icons[]={0x867F,0x9248,0x45A4,0x8410,0xA2C4,0x34A4,0x07FF,0xD4A6};
 static const char *names[]={"AIR","DIRT","GRASS","STONE","WOOD","LEAF","GEM","PLANK"};
 static const char *spanish[]={"AIRE","TIERRA","PASTO","PIEDRA","MADERA","HOJAS","GEMA","TABLA"};
 ST7735_FillRect(0,144,128,16,INK);label(2,145,word(names[selected],spanish[selected]),0xFFFF,1);
 for(int i=0;i<5;i++)heart(96+i*6,145,i<health?RED:0x528A);
 label(51,145,"X",0xFFFF,1);char n[4];unsigned v=stock[selected];n[0]='0'+v/100;n[1]='0'+v/10%10;n[2]='0'+v%10;n[3]=0;label(58,145,n,0xFFFF,1);
 label(2,153,"PTS",0xFFFF,1);v=score%10000;char q[5];for(int i=3;i>=0;i--){q[i]='0'+v%10;v/=10;}q[4]=0;label(27,153,q,0xFFFF,1);
 for(int i=1;i<=7;i++){
  int x=65+(i-1)*9;
  ST7735_FillRect(x,153,8,7,i==selected?0xFFFF:0x528A);
  ST7735_FillRect(x+1,154,6,5,icons[i]);
 }
}
static void restore(int x,int y){
 if(x<0)return;
 for(int ty=y/8;ty<=(y+7)/8;ty++)for(int tx=x/8;tx<=(x+7)/8;tx++)
 if(tx>=0&&tx<16&&ty>=0&&ty<WH)tile(tx,ty,world[ty][cam+tx]);
}
static void draw(void){
 int full=cam!=drawnCam;
 if(!full){
  if(oldAimX>=0)restore(oldAimX,oldAimY);
  for(int i=0;i<4;i++)restore(previousX[i],previousY[i]);
 }
 for(int y=0;y<WH;y++)for(int x=0;x<16;x++){
 uint8_t b=world[y][cam+x];if(full||cache[y][x]!=b){tile(x,y,b);cache[y][x]=b;}
 }
 drawnCam=cam;
 int x[4]={px-cam*8,slimeX-cam*8,rabbitX-cam*8,butterflyX-cam*8};
 int y[4]={py,slimeY,64,32+(int)(tick%20)/5};
 for(int i=0;i<4;i++){previousX[i]=-1;if(x[i]>=0&&x[i]<=120&&y[i]>=0&&y[i]<=136){
 if(i==0)sprite8(x[i],y[i],minerArt,0);if(i==1)sprite8(x[i],y[i],slimeArt,1);
 if(i==2)sprite8(x[i],y[i],rabbitArt,2);if(i==3)sprite8(x[i],y[i],butterflyArt,3);
 previousX[i]=x[i];previousY[i]=y[i];}}
 oldAimX=-1;
 int ax=(aimX-cam)*8,ay=aimY*8;
 if(ax>=0&&ax<=120&&ay>=0&&ay<=136){
  ST7735_DrawPixel(ax,ay,0xFFFF);ST7735_DrawPixel(ax+7,ay,0xFFFF);
  ST7735_DrawPixel(ax,ay+7,0xFFFF);ST7735_DrawPixel(ax+7,ay+7,0xFFFF);
  oldAimX=ax;oldAimY=ay;
 }
 if(dirty||full){hud();dirty=0;}
}
static void backdrop(void){drawnCam=-1;draw();}
static void iceCream(int x,int y,uint16_t scoop){
 for(int row=0;row<9;row++)ST7735_FillRect(x+row/2,y+9+row,9-row,1,0xD4A6);
 ST7735_FillRect(x-1,y+2,11,7,scoop);ST7735_FillRect(x+1,y,7,3,scoop);
 ST7735_DrawPixel(x+3,y+2,0xFFFF);
}
static void ending(void){
 ST7735_FillScreen(CREAM);label(34,6,nickname,INK,2);
 label(10,28,word("OUR LITTLE WORLD","NUESTRO MUNDO"),INK,1);
 label(10,44,word("LET'S GET","VAMOS POR"),INK,2);
 label(4,63,word("ICE CREAM!","UN HELADO!"),INK,2);
 // Two characters, pink and blue, sharing the ending.
 sprite8(43,105,minerArt,0);sprite8(77,105,minerArt,0);
 ST7735_FillRect(78,109,6,3,0x049F);
 iceCream(40,83,PINK);iceCream(76,83,YELLOW);heart(61,93,RED);
 label(4,122,"PTS",INK,1);digits(29,122,score,1);
 label(4,137,word("MADE FOR YOU - ARYA","PARA TI - ARYA"),INK,1);
 label(4,151,word("MINE: PLAY AGAIN","MINA: OTRA VEZ"),INK,1);
}
static void update(uint32_t held,uint32_t edges,uint32_t adc){
 tick++;
 if(tick%900==0){night=1-night;drawnCam=-1;}
 uint32_t released=previousHeld&~held;
 if((held|edges)&(MINE|BUILD))comboUsed|=(held|previousHeld|edges)&(UP|DOWN);
 uint32_t taps=released&~comboUsed;
 comboUsed&=held;
 previousHeld=held;
 if(taps&DOWN){
  for(int i=0;i<7;i++){selected++;if(selected>PLANK)selected=DIRT;if(stock[selected])break;}
  dirty=1;
 }
 int dx=0;
 if(adc<1450)dx=-1;
 else if(adc>2650)dx=1;
 if(dx){face=dx>0;for(int i=0;i<3;i++){int nx=px+dx;if(nx>=0&&nx<=WW*8-8&&!blocked(nx,py))px=nx;else break;}}
 if((taps&UP)&&blocked(px,py+1))vy=-11;
 if(vy<5)vy++;
 int step=1, distance=vy;
 if(vy<0){step=-1;distance=-vy;}
 for(int i=0;i<distance;i++){
  int ny=py+step;if(ny<0||ny>WH*8-8||blocked(px,ny)){vy=0;break;}py=ny;
 }
 int targetX=face?(px+8)/8:(px-1)/8,targetY=(py+4)/8;
 if(!face&&px==0)targetX=-1;
 if(held&UP){targetX=(px+4)/8;targetY=py? (py-1)/8:-1;}
 else if(held&DOWN){targetX=(px+4)/8;targetY=(py+8)/8;}
 uint32_t actions=(held|edges)&(MINE|BUILD);
 // BUILD normally places in front; if occupied, aim just above that block.
 if(actions==BUILD&&!(held&(UP|DOWN))&&targetX>=0&&targetX<WW&&targetY>0&&block(targetX,targetY)!=AIR&&block(targetX,targetY-1)==AIR)targetY--;
 aimX=targetX;aimY=targetY;
 if(!(held&MINE))mineTime=0;
 if(!(held&BUILD))buildTime=0;
 if(mineTime)mineTime--;
 if(buildTime)buildTime--;
 if(actions==(MINE|BUILD)){
  if((edges&(MINE|BUILD))&&stock[WOOD]&&stock[PLANK]<=95){
   stock[WOOD]--;stock[PLANK]+=4;selected=PLANK;dirty=1;Sound_Killed();
  }
 }else if(actions==BUILD&&!buildTime&&(held&DOWN)&&stock[selected]&&selected!=LEAF&&blocked(px,py+1)&&targetY<WH){
  // Pillar up: place a block in the space just vacated by the player.
  int by=(py+7)/8,bx=(px+4)/8,ny=by*8-8,clear=ny>=0;
  for(int y=py-1;y>=ny&&clear;y--)if(blocked(px,y))clear=0;
  if(clear&&world[by][bx]==AIR){
   py=ny;vy=0;world[by][bx]=selected;stock[selected]--;score+=5;
   aimX=bx;aimY=by;dirty=1;buildTime=6;Sound_Killed();
  }
 }else if(targetX>=0&&targetX<WW&&targetY>=0&&targetY<WH){
  uint8_t b=world[targetY][targetX];
  if(actions==MINE&&!mineTime&&targetY<WH-1&&b!=AIR&&stock[b]<99){
   world[targetY][targetX]=AIR;stock[b]++;score+=b==ORE?50:10;dirty=1;mineTime=6;Sound_Shoot();
  }
  if(actions==BUILD&&!buildTime&&b==AIR&&stock[selected]&&
    !(targetX*8<px+8&&targetX*8+8>px&&targetY*8<py+8&&targetY*8+8>py)){
   world[targetY][targetX]=selected;stock[selected]--;score+=5;dirty=1;buildTime=6;Sound_Killed();
  }
 }
 if(held&(MINE|BUILD)||mineTime||buildTime)LED_On(1);else LED_Off(1);
 if(hitTime)hitTime--;
 if((hitTime&&(tick%6<3))||(!hitTime&&night))LED_On(2);else LED_Off(2);
 if(tick%3==0){
  int direction=1;
  if(slimeX>px)direction=-1;
  if(!night)direction=tick%180<90?1:-1;
  if(slimeX+direction>=0&&slimeX+direction<=WW*8-8&&!blocked(slimeX+direction,slimeY))slimeX+=direction;
  if(slimeX<0)slimeX=0;if(slimeX>WW*8-8)slimeX=WW*8-8;
  if(slimeY<136&&!blocked(slimeX,slimeY+1))slimeY++;
  if(tick%120<60)rabbitX++;else rabbitX--;
  if(tick%150<75)butterflyX++;else butterflyX--;
 }
 if(tick%30==0&&px-slimeX<8&&slimeX-px<8&&py-slimeY<8&&slimeY-py<8){if(score>=5)score-=5;
  if(health>0)health--;
  if(health==0){px=16;py=0;vy=0;health=5;}
  dirty=1;hitTime=24;Sound_Explosion();}
 // Scroll eight tiles only when approaching the viewport edges.
 if(px-cam*8>104)cam+=8;
 else if(px-cam*8<16)cam-=8;
 if(cam<0)cam=0;if(cam>WW-16)cam=WW-16;
 // Respawn can move farther than one camera step.
 if(px<cam*8||px>cam*8+120){cam=px/8-7;if(cam<0)cam=0;if(cam>WW-16)cam=WW-16;}
 if(stock[ORE]>=5){LED_Off(3);screen=ENDING;ending();Sound_Highpitch();}
}
static void menu(void){
 ST7735_FillScreen(0x867F);
 for(int x=0;x<16;x++){tile(x,18,GRASSBLOCK);tile(x,19,DIRT);}
 label(23,10,"MYCRAFT",INK,2);label(22,9,"MYCRAFT",0xFFFF,2);
 label(34,31,word("FOR MUCHI","PARA MUCHI"),INK,1);
 heart(8,13,RED);heart(115,13,PINK);
 ST7735_FillRect(7,51,114,27,INK);label(16,58,word("ENGLISH","ESPANOL"),0xFFFF,2);
 label(10,91,word("UP/DOWN: LANGUAGE","ARR/ABA: IDIOMA"),INK,1);
 label(16,108,word("MINE: GO","MINA: IR"),INK,2);
 iceCream(20,136,PINK);iceCream(94,136,YELLOW);label(39,141,word("FOR YOU","PARA TI"),INK,1);
}
static void instructions(void){
 ST7735_FillScreen(CREAM);label(4,6,word("SANDBOX","MUNDO LIBRE"),INK,1);
 if(!helpPage){label(4,25,word("SLIDER: WALK","POT: CAMINAR"),INK,1);label(4,45,word("UP: JUMP","ARR: SALTAR"),INK,1);label(4,65,word("DOWN: BLOCK TYPE","ABA: MATERIAL"),INK,1);label(4,85,word("MINE: BREAK","MINA: ROMPER"),INK,1);label(4,105,word("BUILD: PLACE","CREA: COLOCAR"),INK,1);}
 else{label(4,25,word("UP+MINE: ABOVE","ARR+MINA: ARRIBA"),INK,1);label(4,45,word("DOWN+MINE: BELOW","ABA+MINA: ABAJO"),INK,1);label(4,65,word("MINE+BUILD: PLANKS","MINA+CREA: TABLAS"),INK,1);label(4,90,word("RELEASE UP TO JUMP","SUELTA ARR: SALTO"),INK,1);label(4,110,word("5 GEMS: SURPRISE","5 GEMAS: SORPRESA"),INK,1);label(4,128,word("DOWN+BUILD: PILLAR","ABA+CREA: SUBIR"),INK,1);}
 label(4,147,word("MINE: CONTINUE","MINA: CONTINUAR"),INK,1);
}
static void handle(uint32_t held,uint32_t edges,uint32_t adc){
 switch(screen){
 case MENU:if(edges&(UP|DOWN)){lang=1-lang;menu();}if(edges&MINE){screen=HELP;helpPage=0;instructions();}break;
 case HELP:if(edges&MINE){if(!helpPage){helpPage=1;instructions();}else{resetGame();screen=PLAY;backdrop();}}break;
 case PLAY:update(held,edges,adc);if(screen==PLAY)draw();break;
 case ENDING:if(edges&MINE){screen=MENU;menu();}break;
 }
}
// Learn physical button order and idle polarity before starting the timer.
static void calibrateButtons(void){
 static const char *names[]={"PRESS UP","PRESS DOWN","PRESS MINE","PRESS BUILD"};
 uint32_t map[4],used=0;
 ST7735_FillScreen(CREAM);label(4,20,"RELEASE BUTTONS",INK,1);
 Clock_Delay1ms(1200);idleBits=Switch_In()&15u;
 for(int i=0;i<4;i++){
  ST7735_FillScreen(CREAM);label(4,20,names[i],INK,1);
  label(4,40,"HOLD THEN RELEASE",INK,1);
  uint32_t bit=0;
  for(int t=0;t<300;t++){
   uint32_t raw=(Switch_In()^idleBits)&15u;
   if(raw&&!(raw&(raw-1))&&!(raw&used)){
    Clock_Delay1ms(40);
    if(((Switch_In()^idleBits)&15u)==raw){bit=raw;break;}
   }
   Clock_Delay1ms(20);
  }
  if(!bit){ST7735_FillScreen(CREAM);label(4,20,"DEFAULT BUTTON MAP",INK,1);Clock_Delay1ms(1000);return;}
  map[i]=bit;used|=bit;
  for(int t=0;t<300;t++){if(((Switch_In()^idleBits)&15u)==0){Clock_Delay1ms(60);break;}Clock_Delay1ms(20);}
 }
 for(int i=0;i<4;i++)buttonMap[i]=map[i];
}
int main5(void){
 __disable_irq();Clock_Init_HFXT_40_80MHz(0);LaunchPad_Init();
 Switch_Init();ADCinit();Sound_Init();LED_Init();ST7735_InitR(MYCRAFT_LCD_TAB);
 // Release all switches at reset. Define MYCRAFT_CALIBRATE to enable mapping prompts.
 Clock_Delay1ms(100);idleBits=Switch_In()&15u;
 #ifdef MYCRAFT_CALIBRATE
 calibrateButtons();
 #endif
 menu();
 TimerG12_IntArm(CPU_HZ/30,2);__enable_irq();
 while(1){
  if(ready){
   uint32_t a,b,e;
   // Main enters here with interrupts enabled. Only copy/clear; never draw here.
   __disable_irq();a=adcSample;b=buttons;e=presses;presses=0;ready=0;__enable_irq();
   handle(b,e,a);
  }
 }
}
static void testInit(void){
 __disable_irq();Clock_Init_HFXT_40_80MHz(0);LaunchPad_Init();
 ST7735_InitR(MYCRAFT_LCD_TAB);ST7735_FillScreen(0xFF9C);
}
int main0(void){ // ADC only: move the pot through its full travel.
 testInit();ADCinit();str(1,1,"ADC PB18: 0..4095",0x294A);
 for(;;){ST7735_FillRect(0,40,128,16,0xFF9C);number(2,5,ADCin());Clock_Delay1ms(100);}
}
int main1(void){ // All text screens in both languages, no game timer.
 testInit();
 for(;;)for(lang=0;lang<2;lang++){
  menu();Clock_Delay1ms(2500);helpPage=0;instructions();Clock_Delay1ms(4000);helpPage=1;instructions();Clock_Delay1ms(4000);
  resetGame();backdrop();draw();Clock_Delay1ms(2500);
  ending();Clock_Delay1ms(2500);ending();Clock_Delay1ms(2500);
 }
}
int main2(void){ // All tile types and four sprites, animated in isolation.
 testInit();
 for(uint32_t frame=0;;frame++){
  ST7735_FillScreen(0xC73F);str(1,1,"ART TEST",0x294A);
  iceCream(14,30,PINK);iceCream(80,30,YELLOW);
  int x=8+(frame%40);
  sprite8(x,60,minerArt,0);sprite8(x+20,80,rabbitArt,2);
  sprite8(x+40,100,butterflyArt,3);sprite8(x+60,120,slimeArt,1);
  Clock_Delay1ms(100);
 }
}
int main3(void){ // Raw switch bits plus both external LEDs.
 testInit();Switch_Init();LED_Init();str(1,1,"BUTTON / LED TEST",0x294A);
 str(1,4,"UP=1 DOWN=2",0x294A);str(1,6,"MINE=4 BUILD=8",0x294A);
 for(;;){uint32_t b=Switch_In();
  if(b&3)LED_On(1);else LED_Off(1);
  if(b&12)LED_On(2);else LED_Off(2);
  ST7735_FillRect(0,80,128,16,0xFF9C);number(2,10,b);Clock_Delay1ms(50);
 }
}
int main4(void){ // One sound per fresh button press; SysTick only.
 testInit();Switch_Init();Sound_Init();
 str(1,1,"SOUND TEST",0x294A);str(1,4,"UP: mine",0x294A);
 str(1,6,"DOWN: build",0x294A);str(1,8,"MINE: hurt",0x294A);str(1,10,"BUILD: celebrate",0x294A);
 __enable_irq();uint32_t prev=0;
 for(;;){uint32_t now=Switch_In(),edges=now&~prev;prev=now;
  if(edges&UP)Sound_Shoot();if(edges&DOWN)Sound_Killed();
  if(edges&MINE)Sound_Explosion();if(edges&BUILD)Sound_Highpitch();
  Clock_Delay1ms(50);
 }
}
int main(void){
#if MYCRAFT_TEST_MODE == 0
 return main0();
#elif MYCRAFT_TEST_MODE == 1
 return main1();
#elif MYCRAFT_TEST_MODE == 2
 return main2();
#elif MYCRAFT_TEST_MODE == 3
 return main3();
#elif MYCRAFT_TEST_MODE == 4
 return main4();
#elif MYCRAFT_TEST_MODE == 5
 return main5();
#else
#error MYCRAFT_TEST_MODE must be 0 through 5
#endif
}
