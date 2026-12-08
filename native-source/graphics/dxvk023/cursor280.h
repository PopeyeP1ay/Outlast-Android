/* Stage280: one logical input desktop, no host pointer or physical input source. */
#include <stdint.h>
#include <limits.h>
#include <pthread.h>
static pthread_mutex_t cur280_lock=PTHREAD_MUTEX_INITIALIZER;
static uint32_t cur280_handle=0xe6100000u+32512u;
static int32_t cur280_x=640,cur280_y=360,cur280_count=0;
static int32_t cur280_rect[4]={0,0,1280,720};
static unsigned cur280_calls;
static int32_t cur280_clamp(int32_t v,int32_t l,int32_t h){return v<l?l:v>=h?h-1:v;}
static void cur280_bound(void){cur280_x=cur280_clamp(cur280_x,cur280_rect[0],cur280_rect[2]);cur280_y=cur280_clamp(cur280_y,cur280_rect[1],cur280_rect[3]);}
static int cur280_valid_handle(uint32_t h){
 if(!h)return 1;
 if(h>=0xe6300000u && h-0xe6300000u<OL72_COUNT)return 1; /* existing resource token, type not tracked */
 if(h<0xe6100000u)return 0;
 uint32_t i=h-0xe6100000u;
 return (i>=32512&&i<=32516)||(i>=32640&&i<=32646)||(i>=32648&&i<=32651);
}
static int cur280_api(CPU*c,uint32_t a,const char*s){
 if(strncmp(s,"user32.dll!",11))return 0;
 const char*n=s+11;unsigned op=0,argc=0;uint32_t r=0,e=0;
 if(!strcmp(n,"GetCursorInfo")){op=1;argc=1;}
 else if(!strcmp(n,"GetCursorPos")){op=2;argc=1;}
 else if(!strcmp(n,"SetCursorPos")){op=3;argc=2;}
 else if(!strcmp(n,"GetCursor")){op=4;}
 else if(!strcmp(n,"SetCursor")){op=5;argc=1;}
 else if(!strcmp(n,"ShowCursor")){op=6;argc=1;}
 else if(!strcmp(n,"ClipCursor")){op=7;argc=1;}
 else if(!strcmp(n,"GetClipCursor")){op=8;argc=1;}
 else return 0;
 need(c,a,sp(c),4+argc*4);uint32_t p=argc?arg(c,0):0;
 int32_t rect[4]={0,0,(int32_t)ol022_width(),(int32_t)ol022_height()};
 /* Validate guest memory before taking the mutex: need() may trap. */
 if(op==1){if(!p)e=87;else{need(c,a,p,4);if(LD(MEM+p,4)!=20)e=87;else need(c,a,p,20);}}
 if(op==2||op==8){if(!p)e=87;else need(c,a,p,op==2?8:16);}
 if(op==7&&p){need(c,a,p,16);for(unsigned i=0;i<4;i++)rect[i]=(int32_t)LD(MEM+p+i*4,4);
  if(rect[0]<0)rect[0]=0;if(rect[1]<0)rect[1]=0;if(rect[2]>(int32_t)ol022_width())rect[2]=(int32_t)ol022_width();if(rect[3]>(int32_t)ol022_height())rect[3]=(int32_t)ol022_height();
  if(rect[0]>=rect[2]||rect[1]>=rect[3])e=87;
 }
 pthread_mutex_lock(&cur280_lock);
 if(!e){switch(op){
 case 1: ST(MEM+p+4,cur280_handle&&cur280_count>=0?1:0,4);ST(MEM+p+8,cur280_handle,4);ST(MEM+p+12,(uint32_t)cur280_x,4);ST(MEM+p+16,(uint32_t)cur280_y,4);r=1;break;
 case 2: ST(MEM+p,(uint32_t)cur280_x,4);ST(MEM+p+4,(uint32_t)cur280_y,4);r=1;break;
 case 3: cur280_x=(int32_t)p;cur280_y=(int32_t)arg(c,1);cur280_bound();r=1;break;
 case 4: r=cur280_handle;break;
 case 5: if(!cur280_valid_handle(p))e=1402;else{r=cur280_handle;cur280_handle=p;}break;
 case 6: if(p){if(cur280_count<INT32_MAX)cur280_count++;}else if(cur280_count>INT32_MIN)cur280_count--;r=(uint32_t)cur280_count;break;
 case 7: memcpy(cur280_rect,rect,sizeof rect);cur280_bound();r=1;break;
 case 8: for(unsigned i=0;i<4;i++)ST(MEM+p+4*i,(uint32_t)cur280_rect[i],4);r=1;break;
 }}
 unsigned k=++cur280_calls;int32_t x=cur280_x,y=cur280_y,count=cur280_count;uint32_t h=cur280_handle;
 pthread_mutex_unlock(&cur280_lock);
 if(e)px130_error(c,a,e);
 if(e||k<=32||k%4096==0)fprintf(stderr,"CUR280 %s result=%08x error=%u handle=%08x pos=%d,%d count=%d backend=virtual caller=%08x\n",n,r,e,h,x,y,count,(uint32_t)LD(MEM+sp(c),4));
 ret(c,r,argc);return 1;
}
