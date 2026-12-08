
#include "rt.h"
#include <stdio.h>
#include <stdint.h>
#include <stdatomic.h>
static _Atomic uint32_t outlast_app_type=0;
extern const char *riptide_import_name(uint32_t);
extern void outlast_crt_dispatch(CPU *,uint32_t);
static uint32_t sp(CPU*c){return (uint32_t)LD(c->r+16,4);}
static void ret(CPU*c,uint32_t v,unsigned n){ST(c->r,v,4);ST(c->r+16,sp(c)+4+4*n,4);}
static uint32_t arg(CPU*c,unsigned n){return (uint32_t)LD(MEM+sp(c)+4+4*n,4);}
static void need(CPU*c,uint32_t a,uint32_t p,unsigned n){if(p<0x10000||(uint64_t)p+n>0x100000000ull)rt_trap(c,TRAP_UNSUPPORTED,a);}

#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/resource.h>
#include <errno.h>
#include <android/log.h>
#include <jni.h>
static _Atomic uint32_t ol022_dimensions=(800u<<16)|600u;
static _Atomic uint32_t ol022_actual=0;
static void ol022_cursor_setup(uint32_t w,uint32_t h);
void ol022_set_actual(uint32_t w,uint32_t h){atomic_store(&ol022_actual,(w<<16)|h);}
JNIEXPORT jlong JNICALL Java_local_outlast_dev_MainActivity_nativeActualRenderSize(JNIEnv* env,jclass clazz){(void)env;(void)clazz;uint32_t v=atomic_load(&ol022_actual);return ((jlong)(v>>16)<<32)|(v&65535u);}
uint32_t ol022_width(void){return atomic_load(&ol022_dimensions)>>16;}
uint32_t ol022_height(void){return atomic_load(&ol022_dimensions)&65535u;}
JNIEXPORT jboolean JNICALL Java_local_outlast_dev_MainActivity_nativeConfigureResolution(JNIEnv* env,jclass clazz,jint w,jint h){
 (void)env;(void)clazz;
 if(!((w==800&&h==600)||(w==1068&&h==600)||(w==1280&&h==720)||(w==1336&&h==600)||(w==1604&&h==720)||(w==960&&h==540)||(w==854&&h==480)||(w==640&&h==360)||(w==640&&h==480)||(w==600&&h==300)||(w==400&&h==300)||(w==320&&h==180)||(w==300&&h==200)))return JNI_FALSE;
 atomic_store(&ol022_dimensions,((uint32_t)w<<16)|(uint32_t)h);atomic_store(&ol022_actual,0);ol022_cursor_setup((uint32_t)w,(uint32_t)h);
 __android_log_print(ANDROID_LOG_INFO,"Outlast022","Native render selection %dx%d",w,h);
 return JNI_TRUE;
}

#include <fenv.h>
extern int rt_has_fn(uint32_t);
extern uint32_t gmalloc(uint32_t);
static int good(uint32_t p,unsigned n){return p>=0x10000u && (uint64_t)p+n<=UINT64_C(0x100000000);}
static void startup66_need(CPU*c,uint32_t a,uint64_t p,unsigned n){
 if(p<0x10000u || p>UINT32_MAX || p+n>UINT64_C(0x100000000))rt_trap(c,TRAP_UNSUPPORTED,a);
}
#include "numeric_crt.h"
#include "float_crt.h"
#include "fp71.h"
#include "bulk69.h"
#include "exit72.h"
static _Atomic uint32_t ol_invalid_handler,ol_purecall_handler;
static int ol16_import(CPU*c,uint32_t a,const char*s){
 if(fp71_import(c,a,s)||bulk69_import(c,a,s)||exit72_import(c,a,s))return 1;
 if(!strncmp(s,"msvcr100.dll!",sizeof("msvcr100.dll!")-1)){
  const char *name=s+sizeof("msvcr100.dll!")-1;
  if(numeric_import(c,a,name))return 1;
  if(!strcmp(name,"atof")||!strcmp(name,"strtod")){
   floating_import(c,a,!strcmp(name,"strtod"));return 1;
  }
  if(!strcmp(name,"_ismbblead")){
   startup66_need(c,a,sp(c),8);ret(c,0,0);return 1; /* startup C locale only */
  }
  if(!strcmp(name,"_set_invalid_parameter_handler")||!strcmp(name,"_set_purecall_handler")){
   startup66_need(c,a,sp(c),8);uint32_t fn=arg(c,0);
   if(fn&&!rt_has_fn(fn))rt_trap(c,TRAP_NOFN,fn);
   _Atomic uint32_t *slot=!strcmp(name,"_set_purecall_handler")?&ol_purecall_handler:&ol_invalid_handler;
   ret(c,atomic_exchange(slot,fn),0);return 1; /* registration only; callback dispatch on errors not implemented */
  }
 }
 if(!strcmp(s,"kernel32.dll!lstrlenA")||!strcmp(s,"kernel32.dll!lstrlenW")){
  startup66_need(c,a,sp(c),8);uint32_t p=arg(c,0),w=!strcmp(s,"kernel32.dll!lstrlenW")?2:1;
  if(!p){ret(c,0,1);return 1;}
  ret(c,bulk69_len(c,a,p,w),1);return 1;
 }
 return 0;
}

#include "sse_math25.h"
#include "tls26.h"
#include <stdatomic.h>
static _Atomic unsigned long ol26_math_calls;
#include "system29.h"
#include "vm30.h"
#include "unicode32.h"
#include "strings33.h"
#include "paths46.h"
#include "cmd47.h"
#include "crtpath48.h"
#include "path77.h"
#include "audio50.h"
#include "timer51.h"
#include "loader52.h"
#include "format55.h"
#include "crt033.h"
#include "wprintf300.h"
#include "fp306.h"
#include "reg307.h"
#include "local308.h"
#include "case56.h"
#include "wait168.h"
#include "event61.h"
#include "thread62.h"
#include "sleep64.h"
#include "exception66.h"
#include "file67.h"
#include "std68.h"
#include "winsock69.h"
#include "ws159.h"
#include "ws162.h"
#include "sysid70.h"
#define OL71_WIDTH (ol022_width())
#define OL71_HEIGHT (ol022_height())
#include "display71.h"
#include "resource72.h"
#include "folder73.h"
#include "path74.h"
#include "wide76.h"
#include "stat79.h"
#include "num80.h"
#include "int82.h"
#include "date83.h"
#include "find84.h"
#include "epoch85.h"
#include "rng86.h"
#include "memory87.h"
#include "steam88.h"
#include "steam89.h"
#include "com107.h"
#include "com108.h"
#include "com109.h"
#include "com164.h"
#include "bink165.h"
#include "bstr110.h"
#include "dll111.h"
#include "dll112.h"
#include "ol114_registry.h"
#include "d3dx115.h"
#include "perf279.h"
#include "keyboard122.h"
#include "scan123.h"
#include "heap131.h"
#include "physx130.h"
#include "dll035.h"
#include "getproc132.h"
#include "batch133.h"
#include "env134.h"
#include "batch135.h"
#include "batch136.h"
#include "batch137.h"
#include "batch138.h"
#include "registry144.h"
#include "nt152.h"
#include "ag154.h"
#include "math156.h"
#include "window328.h"
#include "windowmap311.h"
#include "xinput312.h"
#include "cursor280.h"
static void ol022_cursor_setup(uint32_t w,uint32_t h){
 pthread_mutex_lock(&cur280_lock);cur280_rect[0]=0;cur280_rect[1]=0;cur280_rect[2]=(int32_t)w;cur280_rect[3]=(int32_t)h;cur280_bound();pthread_mutex_unlock(&cur280_lock);
}
#include "Outlast-Capture328.h"
#include "focus281.h"
static _Atomic unsigned touch327_async;
static _Atomic unsigned char held350[256], scan350[256];
#include "key282.h"
#include "ime283.h"
#include "popup284.h"
#include "ime285.h"
#include "monitor289.h"
#include "placement290.h"
#include "placement291.h"
#include "notify270.h"
#include "crt271.h"
#include "spi272.h"
#include "di274.h"
#include "message319.h"

#include "Outlast-Touch327.h"

/* UI input producer. Do not call guest code on the Android UI thread. */
static MQ199 control024_owner[256];

/* Original Win32 WM_MOUSEWHEEL path, matching the existing SendInput bridge.
 * Sent on tap, not on release; coordinates are screen coordinates. */
static int control039_wheel(int delta,uint32_t ms){
 if(rt_workers_stopping()||!MEM)return 0;
 unsigned devices042=mouse042_wheel(delta,ms);
 fprintf(stderr,"CONTROL039 DI_WHEEL delta=%d devices=%u\n",delta,devices042);
 if(devices042)return 1;
 pthread_mutex_lock(&w166_lock);
 uint32_t hwnd=w166_focus;unsigned slot=w166_slot(hwnd);
 uint32_t teb=slot?w166_win[slot-1].owner:0;
 if(!teb||!MEM||teb>UINT32_MAX-0x28u||!good(teb+0x24,4)){
    pthread_mutex_unlock(&w166_lock);
    __android_log_print(ANDROID_LOG_WARN,"Outlast040","zoom deferred invalid window owner teb=%08x",teb);return 0;
 }
 MQ199 m={.hwnd=hwnd,.teb=teb,.tid=LD(MEM+teb+0x24,4),.time=ms,.msg=0x20a,.physical=0};
 pthread_mutex_unlock(&w166_lock);
 pthread_mutex_lock(&cur280_lock);m.x=cur280_x;m.y=cur280_y;pthread_mutex_unlock(&cur280_lock);
 m.lp=((uint32_t)m.y&65535u)<<16|((uint32_t)m.x&65535u);
 m.wp=((uint32_t)(uint16_t)(int16_t)delta<<16);
 if(atomic_load(&held350[0x10])&128)m.wp|=4;
 if(atomic_load(&held350[0x11])&128)m.wp|=8;
 pthread_mutex_lock(&mq199_mu);
 if(mq199_n>=MQ199_CAP){pthread_mutex_unlock(&mq199_mu);return 0;}
 mq199_q[mq199_n++]=m;pthread_cond_broadcast(&mq199_cv);pthread_mutex_unlock(&mq199_mu);
 fprintf(stderr,"CONTROL039 wheel delta=%d hwnd=%08x\n",delta,hwnd);return 1;
}
static void control039_state(unsigned vk,unsigned scan,int down){
 unsigned char v=down?129:0;
 atomic_store(&held350[vk],v);if(scan)atomic_store(&scan350[scan],down?128:0);
 if(vk==0x10||vk==0xa0){atomic_store(&held350[0x10],v);atomic_store(&held350[0xa0],v);}
 if(vk==0x11||vk==0xa2){atomic_store(&held350[0x11],v);atomic_store(&held350[0xa2],v);}
}

JNIEXPORT jboolean JNICALL Java_local_outlast_dev_MainActivity_nativeControl024(
 JNIEnv *env,jclass cls,jint vk,jint scan,jboolean down,jint ms){
 (void)env;(void)cls;
 if(vk==256||vk==257){
   __android_log_print(ANDROID_LOG_INFO,"Outlast040","zoom enter vk=%d down=%d",vk,down);
   int accepted=!down||control039_wheel(vk==256?120:-120,(uint32_t)ms);
   __android_log_print(ANDROID_LOG_INFO,"Outlast040","zoom exit vk=%d accepted=%d",vk,accepted);
   return accepted?JNI_TRUE:JNI_FALSE;
 }
 if(vk<=0||vk>=256||scan<0||scan>=128||(!scan&&vk!=1&&vk!=2))return JNI_FALSE;
 if(rt_workers_stopping())return JNI_FALSE;
 pthread_mutex_lock(&w166_lock);
 uint32_t hwnd=down?w166_focus:control024_owner[vk].hwnd;
 unsigned slot=w166_slot(hwnd);
 if(!slot||!w166_win[slot-1].owner){
   pthread_mutex_unlock(&w166_lock);
   if(!down){control039_state(vk,scan,0);control024_owner[vk]=(MQ199){0};return JNI_TRUE;}
   return JNI_FALSE;
 }
 uint32_t teb=w166_win[slot-1].owner;
 MQ199 m={.hwnd=hwnd,.teb=teb,.tid=LD(MEM+teb+0x24,4),.time=(uint32_t)ms,.physical=1};
 int ox=w166_win[slot-1].x,oy=w166_win[slot-1].y;
 pthread_mutex_unlock(&w166_lock);
 pthread_mutex_lock(&cur280_lock);m.x=cur280_x;m.y=cur280_y;pthread_mutex_unlock(&cur280_lock);
 if(vk==1||vk==2){m.msg=vk==1?(down?0x201:0x202):(down?0x204:0x205);m.wp=down?(uint32_t)vk:0;m.lp=((m.y-oy)&65535u)<<16|((m.x-ox)&65535u);m.physical=0;}
 else{m.msg=down?0x100:0x101;m.wp=(uint32_t)vk;m.lp=1u|((uint32_t)scan<<16)|(down?0u:0xc0000000u);}
 /* Queue and key state commit together; never acknowledge a dropped press. */
 pthread_mutex_lock(&mq199_mu);
 if(mq199_n>=MQ199_CAP){pthread_mutex_unlock(&mq199_mu);return JNI_FALSE;}
 mq199_q[mq199_n++]=m;
 control039_state(vk,scan,down);
 control024_owner[vk]=down?m:(MQ199){0};pthread_cond_broadcast(&mq199_cv);pthread_mutex_unlock(&mq199_mu);
 fprintf(stderr,"CONTROL024 vk=%02x scan=%02x %s msg=%04x hwnd=%08x\n",vk,scan,down?"down":"up",m.msg,hwnd);
 return JNI_TRUE;
}

#include "fmt170.h"
#include "err295.h"
#include "cls296.h"

static int32_t qs317_cmp(CPU*c,uint32_t a,uint32_t fn,uint32_t x,uint32_t y){
 uint32_t old=sp(c);
 if(old<0x10000u+12u){rt_trap(c,TRAP_UNSUPPORTED,a);return 0;}
 uint32_t p=old-12u;
 need(c,a,p,16);
 uint8_t saved[sizeof c->r];memcpy(saved,c->r,sizeof saved);
 ST(MEM+p,LD(MEM+old,4),4);ST(MEM+p+4,x,4);ST(MEM+p+8,y,4);
 ST(c->r+16,p,4);
 rt_call(c,fn);
 int32_t result=(int32_t)LD(c->r,4);uint32_t after=sp(c);
 memcpy(c->r,saved,sizeof saved);
 if(after!=p+4u){fprintf(stderr,"CRT317 comparator ABI mismatch fn=%08x expected=%08x got=%08x\n",fn,p+4u,after);rt_trap(c,TRAP_UNSUPPORTED,a);}
 return result;
}
static void qs317_swap(uint32_t x,uint32_t y,uint32_t size){
 if(x==y)return;
 uint8_t tmp[256];
 while(size){unsigned n=size>sizeof tmp?sizeof tmp:size;
 memcpy(tmp,MEM+x,n);memcpy(MEM+x,MEM+y,n);memcpy(MEM+y,tmp,n);
 x+=n;y+=n;size-=n;}
}
/* In-place heap sort: O(n log n), no host callback cast, no allocation,
 * and all callback arguments are actual guest array element addresses. */
static void qs317_sift(CPU*c,uint32_t a,uint32_t fn,uint32_t base,uint32_t size,uint32_t root,uint32_t end){
 while(root<end/2u){
  uint32_t child=root*2u+1u;
  if(child+1u<end && qs317_cmp(c,a,fn,base+child*size,base+(child+1u)*size)<0)++child;
  if(qs317_cmp(c,a,fn,base+root*size,base+child*size)>=0)return;
  qs317_swap(base+root*size,base+child*size,size);root=child;
 }
}
static int qs317_api(CPU*c,uint32_t a,const char*s){
 if(strcmp(s,"msvcr100.dll!qsort"))return 0;
 need(c,a,sp(c),20);
 uint32_t base=arg(c,0),count=arg(c,1),size=arg(c,2),fn=arg(c,3);
 uint32_t caller=(uint32_t)LD(MEM+sp(c),4);
 fprintf(stderr,"CRT317 qsort caller=%08x base=%08x count=%u size=%u compare=%08x\n",caller,base,count,size,fn);
 if(count && (!base||!size||!fn)){rt_trap(c,TRAP_UNSUPPORTED,a);return 1;}
 if(count>1){
  uint64_t bytes=(uint64_t)count*size;
  if(base<0x10000u||bytes>UINT32_MAX||(uint64_t)base+bytes>UINT64_C(0x100000000)){
   rt_trap(c,TRAP_UNSUPPORTED,a);return 1;}
  need(c,a,base,(uint32_t)bytes);
  if(!rt_has_fn(fn)){fprintf(stderr,"CRT317 missing original comparator=%08x\n",fn);rt_trap(c,TRAP_NOFN,fn);return 1;}
  for(uint32_t i=count/2u;i>0;--i)qs317_sift(c,a,fn,base,size,i-1u,count);
  for(uint32_t i=count-1u;i>0;--i){qs317_swap(base,base+i*size,size);qs317_sift(c,a,fn,base,size,0,i);}
 }
 fprintf(stderr,"CRT317 qsort complete caller=%08x count=%u\n",caller,count);
 /* qsort returns void; cdecl caller removes all four arguments. */
 ret(c,(uint32_t)LD(c->r,4),0);return 1;
}


static unsigned ct318_bits(int32_t x){
 unsigned m=0;
 if(x<0||x>127)return 0;
 if(x>='A'&&x<='Z')m|=0x101u;
 if(x>='a'&&x<='z')m|=0x102u;
 if(x>='0'&&x<='9')m|=0x004u;
 if(x==' '||(x>=9&&x<=13))m|=0x008u;
 if(x>=33&&x<=126&&!(m&0x107u))m|=0x010u;
 if(x<32||x==127)m|=0x020u;
 if(x==' ')m|=0x040u;
 if((x>='0'&&x<='9')||(x>='A'&&x<='F')||(x>='a'&&x<='f'))m|=0x080u;
 return m;
}
static int ct318_value(const char*n,int32_t x,uint32_t *v){
 /* isxdigit on the observed ASCII parser input; C-locale byte values. */
 if(!strcmp(n,"isxdigit")){
  if(x < -1 || x > 255)return 0;
  *v=ct318_bits(x)&0x080u;return 1;
 }
 if(!strcmp(n,"__isascii")||!strcmp(n,"isascii")){*v=(uint32_t)x<=127u;return 1;}
 if(!strcmp(n,"__toascii")||!strcmp(n,"toascii")){*v=(uint32_t)x&127u;return 1;}
 if(x < -1 || x > 127)return 0;
 unsigned m=ct318_bits(x), mask=0;
 if(!strcmp(n,"isalnum"))mask=0x107u;
 else if(!strcmp(n,"isalpha"))mask=0x103u;
 else if(!strcmp(n,"isdigit"))mask=0x004u;
 else if(!strcmp(n,"isspace"))mask=0x008u;
 else if(!strcmp(n,"ispunct"))mask=0x010u;
 else if(!strcmp(n,"iscntrl"))mask=0x020u;
 else if(!strcmp(n,"isupper"))mask=0x001u;
 else if(!strcmp(n,"islower"))mask=0x002u;
 else if(!strcmp(n,"isgraph"))mask=0x117u;
 else if(!strcmp(n,"isprint"))mask=0x157u;
 else if(!strcmp(n,"tolower")){*v=(uint32_t)((m&1u)?x+32:x);return 1;}
 else if(!strcmp(n,"toupper")){*v=(uint32_t)((m&2u)?x-32:x);return 1;}
 else return 0;
 *v=m&mask;return 1;
}
static int ct318_api(CPU*c,uint32_t a,const char*s){
 static const char*const names[]={"isxdigit","__isascii","isascii","__toascii","toascii","isalnum","isalpha","isdigit","isspace","ispunct","iscntrl","isupper","islower","isgraph","isprint","tolower","toupper"};
 if(strncmp(s,"msvcr100.dll!",13))return 0;
 const char*n=s+13;unsigned i=0;
 for(;i<sizeof names/sizeof names[0];i++)if(!strcmp(n,names[i]))break;
 if(i==sizeof names/sizeof names[0])return 0;
 need(c,a,sp(c),8);
 int32_t x=(int32_t)arg(c,0);uint32_t v;
 if(!ct318_value(n,x,&v))return 0;
 static unsigned counts[sizeof names/sizeof names[0]];
 if(__atomic_add_fetch(&counts[i],1u,__ATOMIC_RELAXED)<=8u)
  fprintf(stderr,"CRT318 %s caller=%08x arg=%08x result=%08x cdecl=1\n",n,(uint32_t)LD(MEM+sp(c),4),(uint32_t)x,v);
 ret(c,v,0);return 1;
}

extern void wp320_wait_enter(CPU*,uint32_t);

/* Win32 INPUT is 28 bytes in the original 32-bit executable, not host sizeof(INPUT).
 * Only the guest logical desktop is affected. No Android system input injection. */
static int si324_api(CPU*c,uint32_t a){
 need(c,a,sp(c),16);
 uint32_t count=arg(c,0),p=arg(c,1),sz=arg(c,2),done=0,err=0;
 uint32_t caller=LD(MEM+sp(c),4);
 if(sz!=28 || !count || !p || count>4096 || (uint64_t)p+28ull*count>0x100000000ull)err=87;
 if(!err)need(c,a,p,count*28);
 for(;!err && done<count;++done){
  uint32_t q=p+28*done,type=LD(MEM+q,4),hwnd,teb,slot;
  int32_t ox=0,oy=0;
  pthread_mutex_lock(&w166_lock);
  hwnd=type==0?cap328_target_locked(w166_focus):w166_focus;slot=w166_slot(hwnd);teb=slot?w166_win[slot-1].owner:0;
  if(slot){ox=w166_win[slot-1].x;oy=w166_win[slot-1].y;}
  pthread_mutex_unlock(&w166_lock);
  if(!teb){err=1400;break;}
  uint32_t tid=LD(MEM+teb+0x24,4);
  if(type==1){
   uint32_t vk=LD(MEM+q+4,2),scan=LD(MEM+q+6,2),flags=LD(MEM+q+8,4),tm=LD(MEM+q+12,4),extra=LD(MEM+q+16,4);
   fprintf(stderr,"INPUT324 KEY caller=%08x vk=%u scan=%u flags=%08x extra=%08x\n",caller,vk,scan,flags,extra);
   /* Explicitly reject Unicode and unsupported scan-only cases instead of inventing a VK. */
   if(flags&~0xbu){err=50;break;}
   if(flags&8u){
    static const uint8_t map[89]={ [1]=27,[2]='1',[3]='2',[4]='3',[5]='4',[6]='5',[7]='6',[8]='7',[9]='8',[10]='9',[11]='0',[14]=8,[15]=9,[16]='Q',[17]='W',[18]='E',[19]='R',[20]='T',[21]='Y',[22]='U',[23]='I',[24]='O',[25]='P',[28]=13,[29]=17,[30]='A',[31]='S',[32]='D',[33]='F',[34]='G',[35]='H',[36]='J',[37]='K',[38]='L',[42]=16,[44]='Z',[45]='X',[46]='C',[47]='V',[48]='B',[49]='N',[50]='M',[54]=16,[56]=18,[57]=32,[71]=36,[72]=38,[73]=33,[75]=37,[77]=39,[79]=35,[80]=40,[81]=34,[82]=45,[83]=46};
    vk=scan<sizeof map?map[scan]:0;
   }
   if(!vk||vk>255){err=50;break;}
   unsigned up=(flags&2)!=0,extended=(flags&1)!=0;
   H310Key k={.msg={.hwnd=hwnd,.teb=teb,.tid=tid,.msg=up?0x101u:0x100u,.wp=vk,.lp=1u|((scan&255u)<<16)|(extended?1u<<24:0)|(up?0xc0000000u:0),.time=tm?tm:mq199_time(),.physical=1},.scan=scan&255u,.flags=16u|(extended?1u:0)|(up?128u:0),.extra=extra};
   pthread_mutex_lock(&mq199_mu);
   unsigned n=h310_count;
   if(n<64){H310Hook first=h310_before(UINT32_MAX,0);k.owner=first.id?first.owner:teb;k.ceiling=first.id?first.id+1:0;h310_keys[(h310_head+n)%64]=k;h310_count=n+1;pthread_cond_broadcast(&mq199_cv);}
   pthread_mutex_unlock(&mq199_mu);
   if(n>=64){err=8;break;}
  }else if(type==0){
   int32_t dx=(int32_t)LD(MEM+q+4,4),dy=(int32_t)LD(MEM+q+8,4);
   uint32_t data=LD(MEM+q+12,4),flags=LD(MEM+q+16,4),tm=LD(MEM+q+20,4);
   fprintf(stderr,"INPUT324 MOUSE caller=%08x dx=%d dy=%d flags=%08x data=%08x\n",caller,dx,dy,flags,data);
   /* MOVE, left/right/middle/X buttons, wheels, absolute/virtual desktop, no-coalesce. */
   if(flags&~0xf9ffu || ((flags&0x1800u)==0x1800u) || ((flags&0x1800u)&&(flags&0x180u)) || ((flags&0x180u)&&data!=1&&data!=2)){err=50;break;}
   static uint32_t buttons;
   pthread_mutex_lock(&cur280_lock);
   pthread_mutex_lock(&mq199_mu);
   MQ199 events[12];unsigned n=0;uint32_t next=buttons;
   int32_t x=cur280_x,y=cur280_y;
   if(flags&1){
    int64_t xx,yy;
    if(flags&0x8000u){xx=((int64_t)(dx<0?0:dx>65535?65535:dx)*1279+32767)/65535;yy=((int64_t)(dy<0?0:dy>65535?65535:dy)*719+32767)/65535;}
    else {xx=(int64_t)x+dx;yy=(int64_t)y+dy;}
    x=xx<cur280_rect[0]?cur280_rect[0]:xx>=cur280_rect[2]?cur280_rect[2]-1:(int32_t)xx;
    y=yy<cur280_rect[1]?cur280_rect[1]:yy>=cur280_rect[3]?cur280_rect[3]-1:(int32_t)yy;
   }
   uint32_t lp=((uint32_t)(y-oy)&65535u)<<16|((uint32_t)(x-ox)&65535u);
   uint32_t screen=((uint32_t)y&65535u)<<16|((uint32_t)x&65535u);
   uint32_t stamp=tm?tm:mq199_time();
#define SI324_ADD(m,w,l) do{events[n++]=(MQ199){.hwnd=hwnd,.teb=teb,.tid=tid,.msg=(m),.wp=(w),.lp=(l),.time=stamp,.x=x,.y=y};}while(0)
   if(flags&1)SI324_ADD(0x200,next,lp);
   if(flags&2){next|=1;SI324_ADD(0x201,next,lp);}
   if(flags&4){next&=~1u;SI324_ADD(0x202,next,lp);}
   if(flags&8){next|=2;SI324_ADD(0x204,next,lp);}
   if(flags&16){next&=~2u;SI324_ADD(0x205,next,lp);}
   if(flags&32){next|=16;SI324_ADD(0x207,next,lp);}
   if(flags&64){next&=~16u;SI324_ADD(0x208,next,lp);}
   if(flags&128){next|=data==1?32:64;SI324_ADD(0x20b,next|(data<<16),lp);}
   if(flags&256){next&=~(data==1?32u:64u);SI324_ADD(0x20c,next|(data<<16),lp);}
   if(flags&0x800)SI324_ADD(0x20a,next|(data<<16),screen);
   if(flags&0x1000)SI324_ADD(0x20e,next|(data<<16),screen);
#undef SI324_ADD
   if(!n)err=50;
   else if(n>MQ199_CAP-mq199_n)err=8;
   else{for(unsigned i=0;i<n;i++)mq199_q[mq199_n++]=events[i];buttons=next;cur280_x=x;cur280_y=y;pthread_cond_broadcast(&mq199_cv);}
   pthread_mutex_unlock(&mq199_mu);pthread_mutex_unlock(&cur280_lock);
   if(err)break;
  }else{err=50;break;}
 }
 if(err)px130_error(c,a,err);
 fprintf(stderr,"INPUT324 SendInput caller=%08x count=%u cbSize=%u inserted=%u error=%u\n",caller,count,sz,done,err);
 ret(c,done,3);return 1;
}

extern void work327_frame_boundary(CPU*,int);
extern void host_graphics_yield(void);
#include <math.h>
extern unsigned ol350_files(uint32_t,const char*,const char*,uint32_t);
#include "audio029.h"
#include "vorbis032.h"
#include "spatial032.h"
static void work327_dispatch(CPU*c,uint32_t a){
    if(a>=XA029_BASE && a<XA029_BASE+256){CPU *saved=xa038_active; xa038_active=c; int handled=xa029_method(c,a); xa038_active=saved; if(handled)return;}
    if(a==0xfee00384u||a==0xfee00388u||a==0xfee00374u||a==0xfee00378u||a==0xfee0039cu){
        unsigned pair=a==0xfee00384u||a==0xfee00388u;
        unsigned argc=a==0xfee00384u?3:(pair||a==0xfee00378u)?2:1;
        need(c,a,sp(c),4+4*argc);host_graphics_yield();
        char src[4096]={0},dst[4096]={0};
        unsigned e=ol46_utf8(c,a,arg(c,0),src);
        if(!e&&pair)e=ol46_utf8(c,a,arg(c,1),dst);
        unsigned flags=a==0xfee00384u?arg(c,2):a==0xfee00378u?arg(c,1):0;
        if(!e)e=ol350_files(a,src,pair?dst:NULL,flags);
        ol46_error(c,a,e);
        static unsigned calls;
        if(e||__atomic_fetch_add(&calls,1,__ATOMIC_RELAXED)<12)
            fprintf(stderr,"FILE350 api=%08x caller=%08x src=%s dst=%s flags=%x error=%u\n",
                    a,(uint32_t)LD(MEM+sp(c),4),src,dst,flags,e);
        ret(c,!e,argc);return;
    }
    /* MSVC x86 SSE2 intrinsic: scalar doubles in XMM0/XMM1; result XMM0.
       No stack arguments; retain other guest registers and upper lane.
       Preserve the normal CRT bridge for every other import. */
    if(a==0xfee00840u){
        _Static_assert(sizeof(c->r)>=4608+16 && sizeof(c->r)>=4672+16,"Guest register map incompatible");
        need(c,a,sp(c),4);
        uint64_t bx=(uint64_t)LD(c->r+4608,8),by=(uint64_t)LD(c->r+4672,8),br;
        double x,y,z;
        memcpy(&x,&bx,8);memcpy(&y,&by,8);
        z=pow(x,y);memcpy(&br,&z,8);
        ST(c->r+4608,br,8);
        static unsigned calls335;
        if(__atomic_add_fetch(&calls335,1u,__ATOMIC_RELAXED)<=4u)
            fprintf(stderr,"SSEMATH335 pow caller=%08x x=%.17g y=%.17g result=%.17g\n",(uint32_t)LD(MEM+sp(c),4),x,y,z);
        ret(c,(uint32_t)LD(c->r,4),0);return;
    }

 /* Pure bounded CRT copies do not wait for other guest threads or call EGL.
    Leave normal dispatcher and memory validation intact. Keep handoff on
    larger copies, all blocking imports, callbacks and unrecognized calls. */
 if(a<OL114_BASE || a>=OL114_BASE+4*OL114_LIMIT){
    int short_copy333=0;
    if(a==0xfee00834u || a==0xfee00830u){
        need(c,a,sp(c),16);
        short_copy333=(arg(c,2)<=65536u);
    }
    if(!short_copy333)host_graphics_yield();
 }
 if(cap328_api(c,a))return;
 if(a==0xfee00540u){si324_api(c,a);return;}
 if(a==0xfee0038cu || a==0xfee00428u || a==0xfee004b8u)wp320_wait_enter(c,a);

 switch(a){
 case 0xfee0026cu: /* GetTickCount */
 case 0xfee002c0u: /* QueryPerformanceFrequency */
 case 0xfee00308u: /* InterlockedExchange */
 case 0xfee00310u: /* QueryPerformanceCounter */
 case 0xfee00314u: /* InterlockedDecrement */
 case 0xfee00318u: /* InterlockedExchangeAdd */
 case 0xfee00320u: /* EnterCriticalSection */
 case 0xfee00324u: /* TryEnterCriticalSection */
 case 0xfee00328u: /* LeaveCriticalSection */
 case 0xfee003a8u: /* InterlockedIncrement */
 case 0xfee003acu: /* InterlockedCompareExchange */
  outlast_crt_dispatch(c,a);return;
 case 0xfee0038cu: ol64_sleep_api(c,a,"kernel32.dll!Sleep");return;
 }
 if(di274_method(c,a))return;
 if(ol114_method(c,a)){
   const char *method=ol114_methods[(a-OL114_BASE)/4].name;
   if(method[0]=='P' && !strcmp(method,"Present") && !LD(c->r,4))work327_frame_boundary(c,1);
   return;
 }
 const char *extra=b133_import_name(a);
 const char *s=extra?extra:riptide_import_name(a);
 if(s&&h131_api(c,a,s))return;
 if(!s)rt_trap(c,TRAP_NOFN,a);
 if(!strncmp(s,"msvcr100.dll!__libm_sse2_",sizeof("msvcr100.dll!__libm_sse2_")-1)){
  unsigned long n=atomic_fetch_add_explicit(&ol26_math_calls,1,memory_order_relaxed)+1;
  if(n<=4 || n%4096==0)fprintf(stderr,"SSE MATH calls=%lu %s caller=%08x\n",n,s,(uint32_t)LD(MEM+sp(c),4));
 }else fprintf(stderr,"OUTLAST IMPORT %s caller=%08x esp=%08x\n",s,(uint32_t)LD(MEM+sp(c),4),sp(c));

 /* APC completion callbacks cannot be represented by the existing wait monitor.
  * Stop visibly on a producer instead of silently losing a callback. */
 if(!strcmp(s,"kernel32.dll!QueueUserAPC")||!strcmp(s,"kernel32.dll!QueueUserAPC2")||
    !strcmp(s,"kernel32.dll!ReadFileEx")||!strcmp(s,"kernel32.dll!WriteFileEx")||
    !strcmp(s,"ntdll.dll!NtQueueApcThread")||!strcmp(s,"ntdll.dll!NtQueueApcThreadEx")||
    !strcmp(s,"ntdll.dll!ZwQueueApcThread")){
  fprintf(stderr,"WAIT269 unsupported APC producer %s\n",s);rt_trap(c,TRAP_UNSUPPORTED,a);return;
 }
 if(!strcmp(s,"kernel32.dll!SetWaitableTimer")||!strcmp(s,"kernel32.dll!SetWaitableTimerEx")){
  need(c,a,sp(c),20);
  if(arg(c,3)){fprintf(stderr,"WAIT269 unsupported timer APC callback %s\n",s);rt_trap(c,TRAP_UNSUPPORTED,a);return;}
 }

 cls296_frame(c,a,s);
 err295_trace(c,a,s);
 ol108_activation_trace(c,a,s);
 if(ol109_unavailable(c,a,s))return;
 if(ov032_import(c,a,s)||spatial032_import(c,a,s))return;
 if(xa029_fx(c,a,s))return;
 if(xa029_com(c,a,s))return;
 if(com164_api(c,a,s))return;
 if(bink165_api(c,a,s))return;

 if(!strcmp(s,"user32.dll!GetWindowThreadProcessId")){
    need(c,a,sp(c),12);
    uint32_t hwnd=arg(c,0), p=arg(c,1), owner=0, tid=0, pid=0;
    pthread_mutex_lock(&w166_lock);
    unsigned j=w166_slot(hwnd);
    if(j) owner=w166_win[j-1].owner;
    pthread_mutex_unlock(&w166_lock);
    if(owner){
        need(c,a,owner,0x28);
        tid=(uint32_t)LD(MEM+owner+0x24,4);
        pid=(uint32_t)LD(MEM+owner+0x20,4);
    }
    /* Invalid windows do not change the optional output parameter. */
    if(!tid || (p && !pid)){
        uint32_t teb=(uint32_t)LD(c->r+272,4);
        need(c,a,teb,0x38);ST(MEM+teb+0x34,1400,4);
        tid=0;
    }else if(p){need(c,a,p,4);ST(MEM+p,pid,4);}
    fprintf(stderr,"WIN316 GetWindowThreadProcessId hwnd=%08x owner=%08x tid=%u pid=%u out=%08x\n",hwnd,owner,tid,pid,p);
    ret(c,tid,2);return;
 }

 if(qs317_api(c,a,s))return;
 if(ct318_api(c,a,s))return;
 if(xi312_api(c,a,s))return;
 if(map311_api(c,a,s))return;
 if(h310_api(c,a,s))return;
 if(mq199_api(c,a,s)){
   if(!strncmp(s,"user32.dll!PeekMessage",22) || !strncmp(s,"user32.dll!GetMessage",21))work327_frame_boundary(c,0);
   return;
 }
 if(di274_api(c,a,s))return;
 if(spi272_api(c,a,s))return;
 if(crt271_api(c,a,s))return;
 if(notify270_api(c,a,s))return;
 if(place291_api(c,a,s))return;
 if(place290_api(c,a,s))return;
 if(mon289_api(c,a,s))return;
 if(ime285_api(c,a,s))return;
 if(popup284_api(c,a,s))return;
 if(ime283_api(c,a,s))return;
 if(key282_api(c,a,s))return;
 if(focus281_api(c,a,s))return;
 if(cur280_api(c,a,s))return;
 if(win166_api(c,a,s))return;
 if(fmt170_api(c,a,s))return;
 if(ol110_bstr(c,a,s))return;
 ol111_loader(c,a,s);
 if(dll035_missing(c,a,s))return;
 if(ag154_api(c,a,s))return;
 if(nt152_api(c,a,s))return;
 if(reg144_api(c,a,s))return;
 if(b138_dynamic(c,a,s)||b138_api(c,a,s))return;
 if(b137_dynamic(c,a,s)||b137_api(c,a,s))return;
 if(b136_dynamic(c,a,s)||b136_api(c,a,s))return;
 if(b135_dynamic(c,a,s)||b135_api(c,a,s))return;
 if(e134_api(c,a,s)||e134_dynamic(c,a,s))return;
 if(b133_api(c,a,s))return;
 if(px130_api(c,a,s))return;
/* Exact observed Windows DLL requests, not a general loader. */
 if(!strcmp(s,"kernel32.dll!LoadLibraryW")){
  need(c,a,sp(c),8);
  uint32_t caller=(uint32_t)LD(MEM+sp(c),4), ptr=arg(c,0);
  const char *expected=NULL;
  if(caller==0x00ef9a5du && ptr==0x018e61d4u)expected="NVCPL.DLL";
  else if(caller==0x00ef9ac6u && ptr==0x018e5f44u)expected="ATIMGPUD.DLL";
  else if(caller==0x00ef977eu && ptr==0x018e5e70u)expected="ddraw.dll";
  if(expected){
   char name[512];
   if(px130_name(c,a,ptr,2,name,sizeof name)&&!strcasecmp(name,expected)&&px130_module(name)<0){
    px130_error(c,a,126u);
    fprintf(stderr,"DLL305 MODULE NOT FOUND %s error=126 caller=%08x\n",name,caller);
    ret(c,0,1);return;
   }
  }
 }

 if(gp132_api(c,a,s))return;
 if(ol112_missing(c,a,s))return;
 if(perf279_api(c,a,s))return;
 if(ol114_import(c,a,s))return;
 if(ol115_d3dx(c,a,s))return;
 if(ol122_keyboard(c,a,s))return;
 if(ol123_scan(c,a,s))return;
 if(ol107_com(c,a,s))return;
 if(ol89_server(c,a,s))return;
 if(ol88_steam(c,a,s))return;
 if(ol87_memory(c,a,s))return;
 if(ol86_random(c,a,s))return;
 if(ol85_epoch(c,a,s))return;
 if(ol84_find(c,a,s))return;
 if(ol83_datetime(c,a,s))return;
 if(ol82_integer(c,a,s))return;
 if(ol80_numeric(c,a,s))return;
 if(ol79_stat(c,a,s))return;
 if(ol76_wide(c,a,s))return;
 if(ol74_dialog(c,a,s))return;
 if(ol73_folders(c,a,s))return;
 if(ol72_resource(c,a,s))return;
 if(ol71_display(c,a,s))return;
 if(ol70_sysid(c,a,s))return;
 if(ol69_winsock(c,a,s))return;
 if(ws159_api(c,a,s))return;
 if(ws162_api(c,a,s))return;
 if(ol68_stdapi(c,a,s))return;
 if(ol67_files(c,a,s))return;
 if(ol66_exception_api(c,a,s))return;
 if(ol64_sleep_api(c,a,s))return;
 if(ol62_threads_api(c,a,s))return;
 if(ol61_events(c,a,s))return;
 if(ol56_case(c,a,s))return;
 if(l308_api(c,a,s))return;
 if(reg307_api(c,a,s))return;
 if(io301_api(c,a,s))return;
 if(wp300_api(c,a,s))return;
 if(crt033_format(c,a,s))return;
 if(ol55_format(c,a,s))return;
 if(fp306_api(c,a,s))return;
 if(gp132_loader(c,a,s))return;
 if(ol51_timer(c,a,s))return;
 if(ol50_audio(c,a,s))return;
 if(ol49_paths(c,a,s))return;
 if(ol48_crtpath(c,a,s))return;
 if(ol47_cmd(c,a,s))return;
 if(ol46_paths(c,a,s))return;
 if(ol33_strings(c,a,s))return;
 if(ol32_unicode(c,a,s))return;
 if(ol30_vm(c,a,s))return;
 if(ol29_clock(c,a,s))return;
 if(ol26_tls(c,a,s))return;
 if(!strcmp(s,"msvcr100.dll!__set_app_type")){
  need(c,a,sp(c),8);uint32_t type=arg(c,0);
  if(type>2)rt_trap(c,TRAP_UNSUPPORTED,a);
  atomic_store_explicit(&outlast_app_type,type,memory_order_relaxed);
  fprintf(stderr,"CRT APP TYPE=%u\n",type);
  ret(c,(uint32_t)LD(c->r,4),0);return;
 }
 if(!strcmp(s,"msvcr100.dll!_query_app_type")){
  need(c,a,sp(c),4);
  ret(c,atomic_load_explicit(&outlast_app_type,memory_order_relaxed),0);return;
 }
 if(!strcmp(s,"kernel32.dll!GetCommandLineA")||!strcmp(s,"kernel32.dll!GetCommandLineW")){
  /* Official GOG Win32 playTask: OLGame.exe -nosteam. Preserve guest pointers. */
  static _Atomic unsigned offline189_state=0;
  static char offline189_cmd[96];
  need(c,a,0x30008100u,sizeof offline189_cmd);
  need(c,a,0x30008200u,2*sizeof offline189_cmd);
  unsigned expected=0;
  if(atomic_compare_exchange_strong_explicit(&offline189_state,&expected,1u,memory_order_acq_rel,memory_order_acquire)){
   snprintf(offline189_cmd,sizeof offline189_cmd,"OLGame.exe -nosteam -nostartupmovies -ResX=%u -ResY=%u",ol022_width(),ol022_height());
   memcpy(MEM+0x30008100u,offline189_cmd,sizeof offline189_cmd);
   for(unsigned i=0;i<sizeof offline189_cmd;i++)ST(MEM+0x30008200u+2*i,(uint8_t)offline189_cmd[i],2);
   atomic_store_explicit(&offline189_state,2u,memory_order_release);
   fprintf(stderr,"GOG189 guest command line: %s (ANSI and UTF-16)\n",offline189_cmd);
  }else{
   while(atomic_load_explicit(&offline189_state,memory_order_acquire)!=2u){}
  }
  ret(c,!strcmp(s,"kernel32.dll!GetCommandLineA")?0x30008100u:0x30008200u,0);return;
 }
 if(ol25_math(c,a,s))return;
 if(math156_api(c,a,s))return;
 if(ol16_import(c,a,s))return;
 if(!strcmp(s,"kernel32.dll!GetStartupInfoW")||!strcmp(s,"kernel32.dll!GetStartupInfoA")){
  uint32_t p=arg(c,0);need(c,a,p,68);memset(MEM+p,0,68);ST(MEM+p,68,4);
  ST(MEM+p+56,UINT32_MAX,4);ST(MEM+p+60,UINT32_MAX,4);ST(MEM+p+64,UINT32_MAX,4);ret(c,(uint32_t)LD(c->r,4),1);return;
 }
 
 if(!strcmp(s,"kernel32.dll!HeapSetInformation")||!strcmp(s,"kernel32.dll!DisableThreadLibraryCalls")){
  unsigned n=!strcmp(s,"kernel32.dll!HeapSetInformation")?4:1;
  uint32_t teb=(uint32_t)LD(c->r+272,4);need(c,a,teb,0x38);ST(MEM+teb+0x34,n==4?50:6,4);ret(c,0,n);return;
 }
 if(extra){px130_unknown_import(c,a);rt_trap(c,TRAP_NOFN,a);return;}
 if(!strncmp(s,"kernel32.dll!",13)||!strncmp(s,"msvcr100.dll!",13)) {outlast_crt_dispatch(c,a);return;}
 fprintf(stderr,"UNIMPLEMENTED OUTLAST IMPORT %s\n",s);rt_trap(c,TRAP_NOFN,a);
}


/* Stage171: only rate-limit known routine import traces. All other diagnostics
 * retain their original output. No runtime state, return values of guest APIs,
 * exception behavior, deadlines or event signaling are changed. */
#include <stdarg.h>
static const char *const trace171_hot[]={
 "kernel32.dll!Sleep",
 "user32.dll!PeekMessageW", "user32.dll!PeekMessageA", "kernel32.dll!QueryPerformanceCounter", "kernel32.dll!QueryPerformanceFrequency", "msvcr100.dll!wcsncpy_s", "kernel32.dll!TryEnterCriticalSection", "kernel32.dll!EnterCriticalSection",
 "kernel32.dll!LeaveCriticalSection", "kernel32.dll!lstrlenW", "kernel32.dll!lstrlenA",
 "kernel32.dll!WideCharToMultiByte", "kernel32.dll!MultiByteToWideChar",
 "msvcr100.dll!memcpy", "msvcr100.dll!memmove", "msvcr100.dll!memset",
 "msvcr100.dll!wcsrchr", "msvcr100.dll!wcsstr", "msvcr100.dll!_wcsicmp",
 "msvcr100.dll!_stricmp", "msvcr100.dll!strncpy_s", "msvcr100.dll!strlen",
 "msvcr100.dll!wcslen", "msvcr100.dll!strcmp", "msvcr100.dll!wcscmp"
};
static _Thread_local unsigned long trace171_counts[2][sizeof(trace171_hot)/sizeof(trace171_hot[0])];
int __wrap___android_log_print(int prio,const char *tag,const char *fmt,...){
    static _Thread_local unsigned count044[2];
    if(prio==ANDROID_LOG_INFO && tag && fmt && !strcmp(tag,"OutlastBoot")){
        int slot=-1;
        if(!strncmp(fmt,"fp71 _controlfp_s",sizeof("fp71 _controlfp_s")-1))slot=0;
        else if(!strncmp(fmt,"exit72 registered",sizeof("exit72 registered")-1))slot=1;
        if(slot>=0){unsigned n=++count044[slot];if(n>8 && (n&1023u))return 0;}
    }
    va_list ap;va_start(ap,fmt);int result=__android_log_vprint(prio,tag,fmt,ap);va_end(ap);return result;
}
int __wrap_fprintf(FILE *stream,const char *fmt,...){
 va_list ap;va_start(ap,fmt);
 int type=-1;

 /* Only high-volume, known informational traces; all errors/traps and input/audio
  * diagnostics retain their normal paths. First 8 and every 1024 thereafter. */
 if(stream==stderr){
  static const char* const hot039[]={"CRT317 qsort caller=","CRT317 qsort complete caller=","CRT _controlfp_s out=","WIN166 GetClientRect ","MAP311 MapWindowPoints ","WIN316 GetWindowThreadProcessId "};
  static _Thread_local unsigned count039[7];
  for(unsigned i=0;i<sizeof(hot039)/sizeof(hot039[0]);i++)if(!strncmp(fmt,hot039[i],strlen(hot039[i]))){
   unsigned n=++count039[i];if(n>8&&(n&1023u)){va_end(ap);return 0;}break;
  }
  if(!strncmp(fmt,"FOCUS281 %s hwnd=",sizeof("FOCUS281 %s hwnd=")-1)){
   va_list cp;va_copy(cp,ap);const char *method=va_arg(cp,const char*);va_end(cp);
   if(method&&(!strcmp(method,"GetFocus")||!strcmp(method,"GetForegroundWindow"))){
    unsigned n=++count039[6];if(n>8&&(n&1023u)){va_end(ap);return 0;}
   }
  }
 }

 if(stream==stderr && (!strncmp(fmt,"GUEST PATH46 ",13)||!strncmp(fmt,"GUEST NUM80 ",12)||
      !strncmp(fmt,"COM265 CoCreateGuid ",20)||!strncmp(fmt,"D3D114 METHOD ",14))){
     static _Thread_local unsigned counts[4];
     unsigned slot=fmt[0]=='D'?0:fmt[0]=='C'?1:fmt[6]=='N'?2:3;
     if(++counts[slot]>8 && (counts[slot]&8191u)){va_end(ap);return 0;}
 }
 if(stream==stderr){
  if(!strncmp(fmt,"OUTLAST IMPORT %s caller=",sizeof("OUTLAST IMPORT %s caller=")-1))type=0;
  else if(!strncmp(fmt,"IMPORT %s esp=",sizeof("IMPORT %s esp=")-1))type=1;
 }
 if(type>=0){va_end(ap);return 0;}
 int result=vfprintf(stream,fmt,ap);va_end(ap);return result;
}

#include "analytics297.h"

#include "platform298.h"

void rt_import_call(CPU*c,uint32_t a){work327_dispatch(c,a);if(a==0xfee00428u && !LD(c->r,4))work327_frame_boundary(c,0);}
