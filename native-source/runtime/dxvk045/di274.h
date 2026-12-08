
#pragma once
/* DirectInput8 for the headless guest desktop. No host input events yet.
 * Use the existing COM thunk registry, but dispatch without entering EGL.
 * Unsupported operations return E_NOTIMPL; no fabricated controller or events. */
#define DI274_INVALID 0x80070057u
#define DI274_POINTER 0x80004003u
#define DI274_NOINTERFACE 0x80004002u
#define DI274_NOTIMPL 0x80004001u
#define DI274_NOMEM 0x8007000eu
#define DI274_NOAGG 0x80040110u
#define DI274_NOTREG 0x80040154u
#define DI274_NOTACQUIRED 0x8007000cu
#define DI274_ACQUIRED 0x800700aau
#define DI274_NOTBUFFERED 0x80040207u
static const uint8_t di274_unk[16]={0,0,0,0,0,0,0,0,0xc0,0,0,0,0,0,0,0x46};
static const uint8_t di274_iid[2][2][16]={
 {{0x30,0x80,0x79,0xbf,0x3a,0x48,0xa2,0x4d,0xaa,0x99,0x5d,0x64,0xed,0x36,0x97,0x00},{0x80,0x10,0xd4,0x54,0x15,0xdc,0x33,0x48,0xa4,0x1b,0x74,0x8f,0x73,0xa3,0x81,0x79}},
 {{0x31,0x80,0x79,0xbf,0x3a,0x48,0xa2,0x4d,0xaa,0x99,0x5d,0x64,0xed,0x36,0x97,0x00},{0x81,0x10,0xd4,0x54,0x15,0xdc,0x33,0x48,0xa4,0x1b,0x74,0x8f,0x73,0xa3,0x81,0x79}}};
/* [ANSI/W][factory/device]. */
static const uint8_t di274_guid[2][16]={
 {0x61,0x2b,0x1d,0x6f,0xa0,0xd5,0xcf,0x11,0xbf,0xc7,0x44,0x45,0x53,0x54,0,0},
 {0x60,0x2b,0x1d,0x6f,0xa0,0xd5,0xcf,0x11,0xbf,0xc7,0x44,0x45,0x53,0x54,0,0}}; /* keyboard, mouse */
static const char *const di274_fnames[]={"QueryInterface","AddRef","Release","CreateDevice","EnumDevices","GetDeviceStatus","RunControlPanel","Initialize","FindDevice","EnumDevicesBySemantics","ConfigureDevices"};
static const unsigned char di274_fargc[]={2,0,0,3,4,1,2,2,3,5,4};
static const char *const di274_dnames[]={"QueryInterface","AddRef","Release","GetCapabilities","EnumObjects","GetProperty","SetProperty","Acquire","Unacquire","GetDeviceState","GetDeviceData","SetDataFormat","SetEventNotification","SetCooperativeLevel","GetObjectInfo","GetDeviceInfo","RunControlPanel","Initialize","CreateEffect","EnumEffects","GetEffectInfo","GetForceFeedbackState","SendForceFeedbackCommand","EnumCreatedEffectObjects","Escape","Poll","SendDeviceData","EnumEffectsInFile","WriteEffectToFile","BuildActionMap","SetActionMap","GetImageInfo"};
static const unsigned char di274_dargc[]={2,0,0,1,3,2,2,0,0,2,4,1,1,2,3,1,2,3,4,3,2,1,1,3,1,0,4,4,4,3,3,1};
static const char *const di274_names[2][2]={{"DI274Input8A","DI274Device8A"},{"DI274Input8W","DI274Device8W"}};
static uint32_t di274_vt[2][2];
static pthread_mutex_t di274_lock=PTHREAD_MUTEX_INITIALIZER;
static unsigned di274_logs;
/* object fields: vt, refs, kind (0 factory,1 keyboard,2 mouse), width,
 * format size, acquired, cooperative flags, buffered records, event, axis mode */
#define DI274_G(o,i) ((uint32_t)LD(MEM+(o)+4*(i),4))
#define DI274_P(o,i,v) ST(MEM+(o)+4*(i),(v),4)
static int di274_ptr(uint32_t p,unsigned n){return p&&good(p,n);}
static int di274_kind(uint32_t p){if(!di274_ptr(p,16))return 0;for(int i=0;i<2;i++)if(!memcmp(MEM+p,di274_guid[i],16))return i+1;return 0;}
static uint32_t di274_make(CPU*c,unsigned w,unsigned kind){
 unsigned d=!!kind;uint32_t vt;
 /* Serialize shared thunk registration with original D3D creation. */
 host_graphics_enter();vt=di274_vt[w][d];
 if(!vt){ol114_cpu=c;unsigned n=d?32:11;vt=ol114_vtable_begin(n);
  for(unsigned i=0;i<n;i++)ol114_vtable_slot(vt,i,di274_names[w][d],d?di274_dnames[i]:di274_fnames[i],d?di274_dargc[i]:di274_fargc[i],NULL);
  di274_vt[w][d]=vt;ol114_cpu=NULL;
 }host_graphics_leave();
 uint32_t o=gmalloc_try?gmalloc_try(kind==1?40+256*4:40):0;if(!o)return 0;
 if(kind==1)memset(MEM+o+40,0xff,256*4);
 memset(MEM+o,0,40);DI274_P(o,0,vt);DI274_P(o,1,1);DI274_P(o,2,kind);DI274_P(o,3,w);DI274_P(o,9,1);return o;
}
static void di274_info(uint32_t p,unsigned n,unsigned w,unsigned kind){
 unsigned width=w?2:1;const char*name=kind==1?"Virtual keyboard":"Virtual mouse";
 memset(MEM+p,0,n);DI274_P(p,0,n);memcpy(MEM+p+4,di274_guid[kind-1],16);memcpy(MEM+p+20,di274_guid[kind-1],16);DI274_P(p,9,kind==1?0x13:0x12);
 for(unsigned i=0;name[i];i++){ST(MEM+p+40+width*i,(unsigned char)name[i],width);ST(MEM+p+40+260*width+width*i,(unsigned char)name[i],width);}
}
static int di274_api(CPU*c,uint32_t a,const char*s){
 if(strcmp(s,"dinput8.dll!DirectInput8Create"))return 0;
 need(c,a,sp(c),24);uint32_t version=arg(c,1),iid=arg(c,2),out=arg(c,3),outer=arg(c,4),r=DI274_POINTER,o=0;int w=-1;
 if(di274_ptr(out,4)){ST(MEM+out,0,4);if(di274_ptr(iid,16)){
  for(int i=0;i<2;i++)if(!memcmp(MEM+iid,di274_iid[i][0],16))w=i;
  if(outer)r=DI274_NOAGG;else if(version!=0x800)r=DI274_INVALID;else if(w<0)r=DI274_NOINTERFACE;
  else if(!(o=di274_make(c,(unsigned)w,0)))r=DI274_NOMEM;else{ST(MEM+out,o,4);r=0;}
 }}
 fprintf(stderr,"DI274 FACTORY version=%x wide=%d object=%08x hr=%08x backend=headless-virtual caller=%08x\n",version,w,o,r,(uint32_t)LD(MEM+sp(c),4));ret(c,r,5);return 1;
}
#include "Outlast-DIMouse327.h"
static int di274_method(CPU*c,uint32_t a){
 if(a<OL114_BASE||(a-OL114_BASE)%4)return 0;unsigned i=(a-OL114_BASE)/4;
 if(i>=atomic_load_explicit(&ol114_count,memory_order_acquire))return 0;
 const Ol114Method*m=&ol114_methods[i];if(strncmp(m->iface,"DI274",5))return 0;
 need(c,a,sp(c),4+4*m->argc);uint32_t o=arg(c,0),r=DI274_INVALID;unsigned k=m->slot;
 if(!di274_ptr(o,40)||DI274_G(o,0)!=m->vt){rt_trap(c,TRAP_UNSUPPORTED,a);return 1;}
 unsigned kind=DI274_G(o,2),w=DI274_G(o,3),d=!!kind;uint32_t x=m->argc>1?arg(c,1):0,y=m->argc>2?arg(c,2):0,z=m->argc>3?arg(c,3):0,t=m->argc>4?arg(c,4):0;
 if(w>1||kind>2){rt_trap(c,TRAP_UNSUPPORTED,a);return 1;}
 /* No guest callbacks while holding the state mutex. */
 if(!d&&k==3){
  int target=di274_kind(x);
  if(di274_ptr(x,16)){fprintf(stderr,"DI275 DEVICE guid=%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x kind=%d out=%08x outer=%08x caller=%08x\n",(uint32_t)LD(MEM+x,4),(unsigned)LD(MEM+x+4,2),(unsigned)LD(MEM+x+6,2),MEM[x+8],MEM[x+9],MEM[x+10],MEM[x+11],MEM[x+12],MEM[x+13],MEM[x+14],MEM[x+15],target,y,z,(uint32_t)LD(MEM+sp(c),4));}
  if(!di274_ptr(y,4))r=DI274_POINTER;else{ST(MEM+y,0,4);if(z)r=DI274_NOAGG;else if(!target)r=DI274_NOTREG;else{uint32_t n=di274_make(c,w,target);r=n?0:DI274_NOMEM;ST(MEM+y,n,4);}}
 }else if(!d&&k==4){
  /* Supported classes ALL, DEVICE (generic none), POINTER, KEYBOARD, GAMECTRL. */
  if(!y||!rt_has_fn(y))r=DI274_INVALID;else if(x>4)r=DI274_NOTIMPL;else if(t&~0x70101u)r=DI274_NOTIMPL;else if((t&0x100u)||x==1||x==4)r=0;else{
   unsigned n=w?1100:580;uint32_t p=gmalloc_try?gmalloc_try(n):0;if(!p)r=DI274_NOMEM;else{
    for(unsigned q=1;q<=2;q++)if(x==0||(x==2&&q==2)||(x==3&&q==1)){di274_info(p,n,w,q);uint32_t args[]={p,z};if(!b133_call(c,a,y,args,2))break;}
    gfree(p);r=0;
   }
  }
 }else{
 pthread_mutex_lock(&di274_lock);
 if(k==0){if(!di274_ptr(y,4))r=DI274_POINTER;else{ST(MEM+y,0,4);if(!di274_ptr(x,16))r=DI274_POINTER;else if(!memcmp(MEM+x,di274_unk,16)||!memcmp(MEM+x,di274_iid[w][d],16)){DI274_P(o,1,DI274_G(o,1)+1);ST(MEM+y,o,4);r=0;}else r=DI274_NOINTERFACE;}}
 else if(k==1){r=DI274_G(o,1)+1;DI274_P(o,1,r);}
 else if(k==2){r=DI274_G(o,1)-1;DI274_P(o,1,r);if(!r){if(kind==2)mouse327_drop(o);DI274_P(o,0,0);gfree(o);}}
 else if(!d){if(k==5)r=di274_kind(x)?0:DI274_NOTREG;else if(k==7)r=y==0x800?0:DI274_INVALID;else r=DI274_NOTIMPL;}
 else switch(k){
 case 3:if(di274_ptr(x,4)){unsigned n=DI274_G(x,0);if((n==24||n==44)&&di274_ptr(x,n)){memset(MEM+x,0,n);DI274_P(x,0,n);DI274_P(x,1,1);DI274_P(x,2,kind==1?0x13:0x12);DI274_P(x,3,kind==1?0:3);DI274_P(x,4,kind==1?256:8);r=0;}}break;
 case 5:case 6: /* DIPROP_BUFFERSIZE and DIPROP_AXISMODE, device-wide DWORD only */
  if((x==1||x==2)&&di274_ptr(y,20)&&DI274_G(y,0)==20&&DI274_G(y,1)==16&&DI274_G(y,2)==0&&DI274_G(y,3)==0){unsigned field=x==1?7:9;uint32_t v=DI274_G(y,4);if(k==5){DI274_P(y,4,DI274_G(o,field));r=0;}else if(DI274_G(o,5))r=DI274_ACQUIRED;else if(x==2&&v!=1)r=DI274_NOTIMPL;else{DI274_P(o,field,v);r=0;}}else r=DI274_NOTIMPL;break;
 case 7:if(DI274_G(o,5))r=1;else if(DI274_G(o,4)&&DI274_G(o,6)){r=kind==2?mouse327_acquire(o):0;if(!r)DI274_P(o,5,1);}break;
 case 8:r=DI274_G(o,5)?0:1;DI274_P(o,5,0);break;
 case 9:if(!DI274_G(o,5))r=DI274_NOTACQUIRED;else if(x==DI274_G(o,4)&&di274_ptr(y,x)){memset(MEM+y,0,x);r=kind==2?mouse327_state(o,y):0;
      if(kind==1){for(unsigned k=0;k<256;k++){
        unsigned off=LD(MEM+o+40+4*k,4);
        if(off<x)MEM[y+off]=atomic_load(&scan350[k]);
      }}}break;
 case 10:if(!DI274_G(o,5))r=DI274_NOTACQUIRED;else if(!DI274_G(o,7))r=DI274_NOTBUFFERED;else if((x==16||x==20)&&di274_ptr(z,4)&&!(t&~1u)){if(kind==2)r=mouse327_read(o,x,y,z,t);else{ST(MEM+z,0,4);r=0;}}break;
 case 11:if(DI274_G(o,5))r=DI274_ACQUIRED;else if(di274_ptr(x,24)&&DI274_G(x,0)==24&&DI274_G(x,1)==16){uint32_t n=DI274_G(x,3),count=DI274_G(x,4),arr=DI274_G(x,5);if(DI274_G(x,2)==2&&n&&n<=65536&&count&&count<=4096&&di274_ptr(arr,count*16)){unsigned ok=1;for(unsigned j=0;j<count;j++){uint32_t off=DI274_G(arr+j*16,1),type=DI274_G(arr+j*16,2)&0xff;unsigned bytes=(type&3)?4:1;if(off>n||bytes>n-off){ok=0;break;}}if(ok){r=kind==2?mouse327_format(o,n,count,arr):0;if(!r && kind==1){
      memset(MEM+o+40,0xff,256*4);
      for(unsigned j=0;j<count;j++){
        uint32_t obj=DI274_G(arr+j*16,2),inst=(obj>>8)&65535;
        if((obj&12)&&inst<256)ST(MEM+o+40+inst*4,DI274_G(arr+j*16,1),4);
      }
    } if(!r)DI274_P(o,4,n);}}}break;
 case 12:if(DI274_G(o,5))r=DI274_ACQUIRED;else{DI274_P(o,8,x);r=0;}break;
 case 13:if((y&3)==1||(y&3)==2){if(((y&12)==4||(y&12)==8)&&!(y&~0x1fu)&&x){DI274_P(o,6,y);r=0;}}break;
 case 15:if(di274_ptr(x,4)){unsigned n=DI274_G(x,0),full=w?1100:580,old=w?1080:560;if((n==full||n==old)&&di274_ptr(x,n)){di274_info(x,n,w,kind);r=0;}}break;
 case 17:r=(y==0x800&&di274_kind(z)==(int)kind)?0:DI274_INVALID;break;
 case 25:r=DI274_G(o,5)?0:DI274_NOTACQUIRED;break;
 default:r=DI274_NOTIMPL;break;
 }
 pthread_mutex_unlock(&di274_lock);
 }
 unsigned calls=__atomic_add_fetch(&di274_logs,1,__ATOMIC_RELAXED);if(calls<=128||r==DI274_NOTIMPL||(calls&4095u)==0)fprintf(stderr,"DI274 METHOD %s::%s self=%08x hr=%08x caller=%08x\n",m->iface,m->name,o,r,(uint32_t)LD(MEM+sp(c),4));
 ret(c,r,m->argc);return 1;
}
