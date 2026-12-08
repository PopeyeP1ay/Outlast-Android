/* DXVK029 experimental XAudio2 2.7 bridge. No fabricated successful calls.
 * Included into the existing import dispatcher after its COM/allocator helpers.
 * Callback-bearing voices are deliberately not implemented here. */
#include <FAudio.h>
#include <FAPOFX.h>
#include <FAudioFX.h>
#include <FAPO.h>
#include <SDL3/SDL.h>
#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>
#include <math.h>
#define XA029_BASE 0xfee0d800u
#define XA029_E_NOTIMPL 0x80004001u
#define XA029_E_POINTER 0x80004003u
#define XA029_E_NOINTERFACE 0x80004002u
#define XA029_E_INVALIDARG 0x80070057u
#define XA029_E_OUTOFMEMORY 0x8007000eu
#define XA029_E_FAIL 0x80004005u
#define XA029_ENGINE 1u
#define XA029_MASTER 2u
#define XA029_SOURCE 3u
#define XA029_SUBMIX 4u
#define XA029_EFFECT 5u
#define XA029_LIMIT 16u
#define XA029_MAX 512u
static const uint8_t xa029_clsid[16]={0x85,0x86,0x50,0x5a,0x54,0xa2,0xba,0x4f,0x9b,0x82,0x9a,0x24,0xb0,0x03,0x06,0xaf};
static const uint8_t xa029_iid[16]={0x58,0x1f,0xcf,0x8b,0xe7,0x9f,0x83,0x45,0x8a,0xc6,0xe2,0xad,0xc4,0x65,0xc8,0xbb};
static const uint8_t xa029_unknown[16]={0,0,0,0,0,0,0,0,0xc0,0,0,0,0,0,0,0x46};
static _Atomic int xa029_ready;
static pthread_mutex_t xa029_mu=PTHREAD_MUTEX_INITIALIZER;
struct xa029_obj { uint32_t guest,kind; void *native; uint32_t guestrefs; };
static struct xa029_obj xa029_objects[XA029_MAX];
static const char *const xa029_engine_names[]={"QueryInterface","AddRef","Release","GetDeviceCount","GetDeviceDetails","Initialize","RegisterForCallbacks","UnregisterForCallbacks","CreateSourceVoice","CreateSubmixVoice","CreateMasteringVoice","StartEngine","StopEngine","CommitChanges","GetPerformanceData","SetDebugConfiguration"};
static const unsigned char xa029_engine_argc[]={3,1,1,2,3,3,2,2,8,8,7,1,1,2,2,3};
static const char *const xa029_voice_names[]={"GetVoiceDetails","SetOutputVoices","SetEffectChain","EnableEffect","DisableEffect","GetEffectState","SetEffectParameters","GetEffectParameters","SetFilterParameters","GetFilterParameters","SetOutputFilterParameters","GetOutputFilterParameters","SetVolume","GetVolume","SetChannelVolumes","GetChannelVolumes","SetOutputMatrix","GetOutputMatrix","DestroyVoice","Start","Stop","SubmitSourceBuffer","FlushSourceBuffers","Discontinuity","ExitLoop","GetState","SetFrequencyRatio","GetFrequencyRatio","SetSourceSampleRate"};
static const unsigned char xa029_voice_argc[]={2,2,2,3,3,3,5,4,3,2,4,3,3,2,4,3,6,5,1,3,3,3,1,1,2,2,3,2,2};
/* Distinct range inside the runtime import window; reserve it only if all
 * original names are absent. A static guest object holds a 32-bit vtable. */
static uint32_t xa029_new(unsigned kind,void *p){
 if(!p||!gmalloc_try)return 0;
 unsigned count=kind==XA029_ENGINE?16:kind==XA029_SOURCE?29:kind==XA029_EFFECT?3:19;
 uint32_t g=gmalloc_try(4+4*count);if(!g)return 0;
 ST(MEM+g,g+4,4);for(unsigned i=0;i<count;i++)ST(MEM+g+4+4*i,XA029_BASE+4*(kind==XA029_ENGINE?i:kind==XA029_EFFECT?16+i:32+i),4);
 pthread_mutex_lock(&xa029_mu);unsigned i=0;while(i<XA029_MAX&&xa029_objects[i].guest)i++;
 if(i<XA029_MAX)xa029_objects[i]=(struct xa029_obj){g,kind,p,1};pthread_mutex_unlock(&xa029_mu);
 if(i==XA029_MAX){gfree(g);return 0;}return g;
}
static struct xa029_obj xa029_find(uint32_t g){
 struct xa029_obj r={0};if(!g)return r;
 static _Thread_local unsigned short slot045[64];
 unsigned h=((g>>2)^(g>>11)^(g>>19))&63u;
 pthread_mutex_lock(&xa029_mu);
 unsigned i=slot045[h];
 if(i && xa029_objects[i-1].guest==g)r=xa029_objects[i-1];
 else for(unsigned j=0;j<XA029_MAX;j++)if(xa029_objects[j].guest==g){r=xa029_objects[j];slot045[h]=(unsigned short)(j+1);break;}
 pthread_mutex_unlock(&xa029_mu);return r;
}
static void xa029_delete(uint32_t g){
 pthread_mutex_lock(&xa029_mu);for(unsigned i=0;i<XA029_MAX;i++)if(g&&xa029_objects[i].guest==g){memset(&xa029_objects[i],0,sizeof xa029_objects[i]);break;}pthread_mutex_unlock(&xa029_mu);gfree(g);
}
static uint32_t xa029_load(CPU*c,uint32_t a,uint32_t p){need(c,a,p,4);return LD(MEM+p,4);}
static void xa029_store(CPU*c,uint32_t a,uint32_t p,uint32_t v){need(c,a,p,4);ST(MEM+p,v,4);}
static float xa029_float(uint32_t b){float f;memcpy(&f,&b,4);return f;}
static void xa029_putfloat(CPU*c,uint32_t a,uint32_t p,float f){uint32_t b;memcpy(&b,&f,4);xa029_store(c,a,p,b);}
static int xa029_supported_guid(const uint8_t *p){return !memcmp(p,xa029_iid,16)||!memcmp(p,xa029_unknown,16);}
JNIEXPORT jboolean JNICALL Java_local_outlast_dev_MainActivity_nativeAudio029Init(JNIEnv*env,jclass cls){
 (void)env;(void)cls;if(atomic_load(&xa029_ready))return JNI_TRUE;
 SDL_SetMainReady();

 /* Preserve the original FAudio mixer, Wwise callbacks, and source format.
  * A/B experiment: select only SDL's Android output backend/latency mode. */
 char mode040[32]="aaudio-safe";
 FILE *f040=fopen("/data/data/local.outlast.dev/files/audio040-mode","rb");
 if(f040){char tmp040[32]={0};if(fgets(tmp040,sizeof tmp040,f040)){
   tmp040[strcspn(tmp040,"\r\n")]=0;
   if(!strcmp(tmp040,"aaudio-safe")||!strcmp(tmp040,"opensles-safe")||!strcmp(tmp040,"aaudio-low"))strcpy(mode040,tmp040);
 }fclose(f040);}
 const char *backend040=!strcmp(mode040,"opensles-safe")?"openslES":"aaudio";
 const char *low040=!strcmp(mode040,"aaudio-low")?"1":"0";
 if(!SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,backend040,SDL_HINT_OVERRIDE)||
    !SDL_SetHintWithPriority(SDL_HINT_ANDROID_LOW_LATENCY_AUDIO,low040,SDL_HINT_OVERRIDE)){
    __android_log_print(ANDROID_LOG_ERROR,"Outlast040","Audio mode hint rejected: %s",mode040);return JNI_FALSE;
 }
 __android_log_print(ANDROID_LOG_INFO,"Outlast040","audio requested mode=%s backend=%s low_latency=%s",mode040,backend040,low040);

#ifdef SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES
 bool hint039=SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES,"2048");
 __android_log_print(ANDROID_LOG_INFO,"Outlast039","SDL output buffer request=2048 sample frames accepted=%d (device may override)",(int)hint039);
#endif
 if(!SDL_Init(SDL_INIT_AUDIO)){__android_log_print(ANDROID_LOG_ERROR,"Outlast029","SDL audio init: %s",SDL_GetError());return JNI_FALSE;}
 const char*d=SDL_GetCurrentAudioDriver();if(!d||(SDL_strcasecmp(d,"aaudio")&&SDL_strcasecmp(d,"opensles"))){SDL_QuitSubSystem(SDL_INIT_AUDIO);return JNI_FALSE;}
 if(SDL_strcasecmp(d,backend040)){__android_log_print(ANDROID_LOG_ERROR,"Outlast040","Requested %s but got %s",backend040,d);SDL_QuitSubSystem(SDL_INIT_AUDIO);return JNI_FALSE;}
 __android_log_print(ANDROID_LOG_INFO,"Outlast040","audio actual driver=%s mode=%s",d,mode040);
 atomic_store(&xa029_ready,1);__android_log_print(ANDROID_LOG_INFO,"Outlast029","native mixer available: %s version=%u",d,FAudioLinkedVersion());return JNI_TRUE;
}
/* Reverb is a different legacy COM class from XAPOFX CreateFX. */
static const uint8_t xa030_reverb[16]={0x0e,0x13,0x93,0x6a,0x53,0x1d,0xd1,0x41,0xa9,0xcf,0xe7,0x58,0x80,0x0b,0xb1,0x79};
static void xa030_trace(CPU*c,const char*name,unsigned argc){
 uint32_t p=sp(c);if(p<0x10000u || (uint64_t)p+4+4*argc>UINT64_C(0x100000000))return;
 fprintf(stderr,"AUDIO030 TRACE %s caller=%08x sp=%08x eax=%08x ecx=%08x edx=%08x ebx=%08x ebp=%08x esi=%08x edi=%08x argc=%u\n",name,(unsigned)LD(MEM+p,4),p,(unsigned)LD(c->r,4),(unsigned)LD(c->r+4,4),(unsigned)LD(c->r+8,4),(unsigned)LD(c->r+12,4),(unsigned)LD(c->r+20,4),(unsigned)LD(c->r+24,4),(unsigned)LD(c->r+28,4),argc);
 for(unsigned i=0;i<argc;i++)fprintf(stderr,"AUDIO030 ARG %s index=%u value=%08x\n",name,i,arg(c,i));
}
static int xa030_reverb_com(CPU*c,uint32_t a,uint32_t cls,uint32_t outer,uint32_t ctx,uint32_t iid,uint32_t out){
 if(memcmp(MEM+cls,xa030_reverb,16))return 0;
 xa030_trace(c,"AudioReverb",5);
 uint32_t p=sp(c),caller=LD(MEM+p,4);
 /* At the observed CALL 0xf4e773, its enclosing x86 function has
    sub esp,0x58; 4 saved registers; 5 args; 1 return. Entry sp=p+0x80. */
 if(caller==0x00f4e779u && (uint64_t)p+0x88<=UINT64_C(0x100000000)){
  fprintf(stderr,"AUDIO030 REVERB parent_return=%08x this=%08x output=%08x entry_arg=%08x\n",(unsigned)LD(MEM+p+0x80,4),(unsigned)LD(c->r+24,4),out,(unsigned)LD(MEM+p+0x84,4));
 }
 if(out<0x10000u || (uint64_t)out+4>UINT64_C(0x100000000)){
  fprintf(stderr,"AUDIO030 invalid reverb destination; retaining memory guard\n");fflush(stderr);rt_trap(c,TRAP_UNSUPPORTED,a);return 1;
 }
 xa029_store(c,a,out,0);
 if(outer||ctx!=1||memcmp(MEM+iid,xa029_unknown,16)){ret(c,XA029_E_NOINTERFACE,5);return 1;}
 FAPO*fx=NULL;uint32_t r=FAudioCreateReverb(&fx,0),g=0;
 if(!r&&fx){g=xa029_new(XA029_EFFECT,fx);if(!g){fx->Release(fx);r=XA029_E_OUTOFMEMORY;}}
 else if(!r)r=XA029_E_FAIL;
 if(!r)xa029_store(c,a,out,g);
 fprintf(stderr,"AUDIO030 AudioReverb hr=%08x guest=%08x\n",r,g);ret(c,r,5);return 1;
}
static int xa029_com(CPU*c,uint32_t a,const char*s){
 if(strcmp(s,"ole32.dll!CoCreateInstance"))return 0;
 need(c,a,sp(c),24);uint32_t cls=arg(c,0),outer=arg(c,1),ctx=arg(c,2),iid=arg(c,3),out=arg(c,4);
 if(!cls||!iid||!out||outer||ctx!=1||!ol107_depth||!atomic_load(&xa029_ready))return 0;
 need(c,a,cls,16);need(c,a,iid,16);if(xa030_reverb_com(c,a,cls,outer,ctx,iid,out))return 1;if(memcmp(MEM+cls,xa029_clsid,16))return 0;
 xa029_store(c,a,out,0);if(!xa029_supported_guid(MEM+iid)){ret(c,XA029_E_NOINTERFACE,5);return 1;}
 for(unsigned i=0;i<64;i++)if(riptide_import_name(XA029_BASE+4*i)){fprintf(stderr,"AUDIO029 thunk collision\n");ret(c,XA029_E_FAIL,5);return 1;}
 FAudio*p=NULL;uint32_t hr=FAudioCOMConstructEXT(&p,7),g=0;
 if(!hr){g=xa029_new(XA029_ENGINE,p);if(!g){FAudio_Release(p);hr=XA029_E_OUTOFMEMORY;}}
 if(!hr)xa029_store(c,a,out,g);fprintf(stderr,"AUDIO029 CoCreateInstance hr=%08x guest=%08x driver=%s\n",hr,g,SDL_GetCurrentAudioDriver());ret(c,hr,5);return 1;
}
/* XAPOFX 1.5 is the legacy two-argument CreateFX, not the 2.8+ four-argument API. */
static int xa029_fx(CPU*c,uint32_t a,const char*s){
 if(strcmp(s,"xapofx1_5.dll!CreateFX"))return 0;
 need(c,a,sp(c),12);xa030_trace(c,"CreateFX",2);uint32_t p=arg(c,0),out=arg(c,1),g=0,r=XA029_E_POINTER;
 if(!out){ret(c,r,0);return 1;}xa029_store(c,a,out,0);
 if(!p){ret(c,r,0);return 1;}need(c,a,p,16);
 FAudioGUID guid;memcpy(&guid,MEM+p,16);FAPO*fx=NULL;
 if(!atomic_load(&xa029_ready)){ret(c,XA029_E_FAIL,0);return 1;}
 for(unsigned i=16;i<19;i++)if(riptide_import_name(XA029_BASE+4*i)){ret(c,XA029_E_FAIL,0);return 1;}
 r=FAPOFX_CreateFX(&guid,&fx,NULL,0);
 if(!r&&fx){g=xa029_new(XA029_EFFECT,fx);if(!g){fx->Release(fx);r=XA029_E_OUTOFMEMORY;}}
 else if(!r||r==UINT32_MAX)r=XA029_E_FAIL;
 if(!r)xa029_store(c,a,out,g);
 fprintf(stderr,"AUDIO029 CreateFX guid=%08x hr=%08x guest=%08x\n",(unsigned)LD(MEM+p,4),r,g);ret(c,r,0);return 1;
}
#include "audio036_callbacks.h"
#include "effect038.h"
static uint32_t xa029_chain(CPU*c,uint32_t a,uint32_t p,FAudioEffectChain *chain,FAudioEffectDescriptor *items,Fx038Refs *refs){
 if(!p)return 0;need(c,a,p,8);uint32_t n=LD(MEM+p,4),q=LD(MEM+p+4,4);
 if(n>XA029_LIMIT||(!q&&n))return XA029_E_INVALIDARG;
 if(n)need(c,a,q,n*12);
 for(unsigned i=0;i<n;i++){
  uint32_t at=q+12*i;struct xa029_obj o=xa029_find(LD(MEM+at,4));uint32_t ch=LD(MEM+at+8,4);
  if (!ch || ch>8) return XA029_E_INVALIDARG;
  if (o.kind!=XA029_EFFECT) {
      uint32_t guest=LD(MEM+at,4);
      o.native=ch==6 ? fx038_new(c,a,guest,refs) : NULL;
      if (!o.native) return XA029_E_INVALIDARG;
  }
  items[i].pEffect=o.native;items[i].InitialState=!!LD(MEM+at+4,4);items[i].OutputChannels=ch;
 }
 chain->EffectCount=n;chain->pEffectDescriptors=n?items:NULL;return 0;
}
static uint32_t xa029_sends(CPU*c,uint32_t a,uint32_t p,FAudioVoiceSends *sends,FAudioSendDescriptor *items){
 if(!p)return 0;need(c,a,p,8);uint32_t n=LD(MEM+p,4),q=LD(MEM+p+4,4);
 if(n>XA029_LIMIT||(!q&&n))return XA029_E_INVALIDARG;
 if(n)need(c,a,q,n*8);
 for(unsigned i=0;i<n;i++){
  uint32_t at=q+8*i,flags=LD(MEM+at,4);struct xa029_obj o=xa029_find(LD(MEM+at+4,4));
  if((o.kind!=XA029_MASTER&&o.kind!=XA029_SUBMIX)||(flags&~FAUDIO_SEND_USEFILTER)){
   fprintf(stderr,"AUDIO035 SEND_REJECT guest=%08x kind=%u flags=%08x index=%u caller=%08x\n",(unsigned)LD(MEM+at+4,4),o.kind,flags,i,(unsigned)LD(MEM+sp(c),4));
   return XA029_E_INVALIDARG;
  }
  items[i].Flags=flags;items[i].pOutputVoice=o.native;
 }
 sends->SendCount=n;sends->pSends=n?items:NULL;return 0;
}
static int xa029_effect_method(CPU*c,uint32_t a,unsigned slot){
 unsigned argc=slot==16?3:1;need(c,a,sp(c),4+argc*4);uint32_t g=arg(c,0),r=XA029_E_NOINTERFACE;
 if(slot==16){uint32_t iid=arg(c,1),out=arg(c,2);need(c,a,iid,16);xa029_store(c,a,out,0);if(memcmp(MEM+iid,xa029_unknown,16)){ret(c,r,argc);return 1;}}
 pthread_mutex_lock(&xa029_mu);unsigned i=0;while(i<XA029_MAX&&xa029_objects[i].guest!=g)i++;
 if(!g||i==XA029_MAX||xa029_objects[i].kind!=XA029_EFFECT){pthread_mutex_unlock(&xa029_mu);rt_trap(c,TRAP_UNSUPPORTED,a);return 1;}
 struct xa029_obj *o=&xa029_objects[i];FAPO*fx=o->native;int destroy=0;
 if(slot==18){r=--o->guestrefs;fx->Release(fx);if(!r){memset(o,0,sizeof *o);destroy=1;}}
 else{fx->AddRef(fx);r=++o->guestrefs;if(slot==16)r=0;}
 pthread_mutex_unlock(&xa029_mu);if(destroy)gfree(g);if(slot==16)xa029_store(c,a,arg(c,2),g);
 ret(c,r,argc);return 1;
}
static void xa029_missing(CPU*c,uint32_t a,const char*name){fprintf(stderr,"AUDIO029 UNSUPPORTED %s caller=%08x\n",name,(unsigned)LD(MEM+sp(c),4));rt_trap(c,TRAP_UNSUPPORTED,a);}

static int xa029_method(CPU*c,uint32_t a){
 if(a<XA029_BASE||a>=XA029_BASE+64*4||(a-XA029_BASE)%4)return 0;
 unsigned slot=(a-XA029_BASE)/4;if(slot>=16&&slot<19)return xa029_effect_method(c,a,slot);int eng=slot<16;unsigned m=eng?slot:slot-32;
 if(!eng&&(slot<32||m>=29))return 0;
 unsigned argc=eng?xa029_engine_argc[m]:xa029_voice_argc[m];const char*name=eng?xa029_engine_names[m]:xa029_voice_names[m];
 need(c,a,sp(c),4+4*argc);struct xa029_obj o=xa029_find(arg(c,0));
 if(!o.guest||o.kind==XA029_EFFECT||((o.kind==XA029_ENGINE)!=eng)||(!eng&&m>=19&&o.kind!=XA029_SOURCE)){xa029_missing(c,a,"invalid object");return 1;}
 static _Atomic unsigned trace030_count;
 if(atomic_fetch_add(&trace030_count,1)<32)xa030_trace(c,name,argc);
 Fx038Refs owned={0}; uint32_t r=0;unsigned isvoid=0;
 if(eng){FAudio*e=o.native;uint32_t p=argc>1?arg(c,1):0;
  switch(m){
  case 0: need(c,a,p,16);xa029_store(c,a,arg(c,2),0);if(xa029_supported_guid(MEM+p)){FAudio_AddRef(e);xa029_store(c,a,arg(c,2),o.guest);}else r=XA029_E_NOINTERFACE;break;
  case 1:r=FAudio_AddRef(e);break;
  case 2:r=FAudio_Release(e);if(!r){xa036_engine_release(c,a,e);xa029_delete(o.guest);}break;
  case 3:{uint32_t n=0;need(c,a,p,4);r=FAudio_GetDeviceCount(e,&n);if(!r)xa029_store(c,a,p,n);break;}
  case 4:{FAudioDeviceDetails d={0};_Static_assert(sizeof(FAudioDeviceDetails)==1068,"legacy device details layout");need(c,a,arg(c,2),1068);r=FAudio_GetDeviceDetails(e,p,&d);if(!r)memcpy(MEM+arg(c,2),&d,1068);break;}
  case 5:r=FAudio_Initialize(e,p,arg(c,2));break;
  case 6:r=xa036_register(c,a,e,p);break;
  case 7:xa036_unregister(c,a,e,p);isvoid=1;break;
  case 8:{uint32_t fmt=arg(c,2),cb=arg(c,5),sends=arg(c,6),fx=arg(c,7),g=0;xa029_store(c,a,p,0);
   /* Callback is translated below, after validating format and sends. */
   FAudioVoiceSends sl={0};FAudioSendDescriptor sd[XA029_LIMIT];FAudioEffectChain ec={0};FAudioEffectDescriptor ed[XA029_LIMIT];
   r=xa029_sends(c,a,sends,&sl,sd);
   if(r)fprintf(stderr,"AUDIO035 SEND_BUILD_FAIL hr=%08x ptr=%08x caller=%08x\n",r,sends,(unsigned)LD(MEM+sp(c),4));
   if(!r){r=xa029_chain(c,a,fx,&ec,ed,&owned);if(r)fprintf(stderr,"AUDIO035 EFFECT_BUILD_FAIL hr=%08x ptr=%08x caller=%08x\n",r,fx,(unsigned)LD(MEM+sp(c),4));}
   if(r)break;
   need(c,a,fmt,18);FAudioWaveFormatEx f={0};f.wFormatTag=LD(MEM+fmt,2);f.nChannels=LD(MEM+fmt+2,2);f.nSamplesPerSec=LD(MEM+fmt+4,4);f.nAvgBytesPerSec=LD(MEM+fmt+8,4);f.nBlockAlign=LD(MEM+fmt+12,2);f.wBitsPerSample=LD(MEM+fmt+14,2);f.cbSize=LD(MEM+fmt+16,2);
   /* Preserve the actual Windows format, not an invented PCM format. */
   fprintf(stderr,"AUDIO037 FORMAT tag=%04x cb=%u ch=%u rate=%u avg=%u align=%u bits=%u callback=%08x caller=%08x\n",f.wFormatTag,f.cbSize,f.nChannels,f.nSamplesPerSec,f.nAvgBytesPerSec,f.nBlockAlign,f.wBitsPerSample,cb,(unsigned)LD(MEM+sp(c),4));
   FAudioWaveFormatExtensible ext037={0};
   _Static_assert(sizeof(FAudioWaveFormatEx)==18,"WAVEFORMATEX layout");
   _Static_assert(sizeof(FAudioWaveFormatExtensible)==40,"WAVEFORMATEXTENSIBLE layout");
   FAudioWaveFormatEx *fmt037=&f;
   unsigned kind037=f.wFormatTag;
   if(kind037==0xfffe){
    if(f.cbSize!=22){r=XA029_E_NOTIMPL;fprintf(stderr,"AUDIO037 FORMAT_REJECT invalid extension length\n");break;}
    need(c,a,fmt,40);
    static const unsigned char tail037[12]={0,0,0x10,0,0x80,0,0,0xaa,0,0x38,0x9b,0x71};
    kind037=LD(MEM+fmt+24,4);unsigned valid037=LD(MEM+fmt+18,2);
    fprintf(stderr,"AUDIO037 EXTENSIBLE subtype=%08x valid=%u mask=%08x\n",kind037,valid037,(unsigned)LD(MEM+fmt+20,4));
    if(memcmp(MEM+fmt+28,tail037,12)||(kind037!=1&&kind037!=3)||!valid037||valid037>f.wBitsPerSample){r=XA029_E_NOTIMPL;fprintf(stderr,"AUDIO037 FORMAT_REJECT unsupported subtype\n");break;}
    memcpy(&ext037,MEM+fmt,40);fmt037=&ext037.Format;
   }else if(kind037==1){/* PCM cbSize is ignored by Win32. */ f.cbSize=0;}
   else if(kind037!=3||f.cbSize){r=XA029_E_NOTIMPL;fprintf(stderr,"AUDIO037 FORMAT_REJECT unsupported codec\n");break;}
   if(!f.nChannels||f.nChannels>8||!f.nSamplesPerSec||!f.nBlockAlign||!isfinite(xa029_float(arg(c,4)))||
      (kind037==3&&f.wBitsPerSample!=32)||(kind037==1&&f.wBitsPerSample!=8&&f.wBitsPerSample!=16&&f.wBitsPerSample!=24&&f.wBitsPerSample!=32)||
      f.nBlockAlign!=f.nChannels*(f.wBitsPerSample/8u)){
    r=XA029_E_NOTIMPL;fprintf(stderr,"AUDIO037 FORMAT_REJECT invalid PCM/float layout\n");break;
   }
   struct xa036_cb *cb036=NULL;
   if(cb){cb036=xa036_new(c,a,e,cb,2,&r);if(!cb036)break;}
   FAudioSourceVoice*v=NULL;r=FAudio_CreateSourceVoice(e,&v,fmt037,arg(c,3),xa029_float(arg(c,4)),cb036?&cb036->vc:NULL,sends?&sl:NULL,fx?&ec:NULL);
   if(!r){g=xa029_new(XA029_SOURCE,v);if(!g){FAudioVoice_DestroyVoice(v);r=XA029_E_OUTOFMEMORY;}}
   if(r){xa036_retire(c,a,cb036);fprintf(stderr,"AUDIO036 SOURCE_FAIL hr=%08x format=%04x ch=%u rate=%u callback=%08x\n",r,f.wFormatTag,f.nChannels,f.nSamplesPerSec,cb);}
   else{if(cb036){pthread_mutex_lock(&xa036_mu);cb036->voice=v;pthread_mutex_unlock(&xa036_mu);}xa029_store(c,a,p,g);fprintf(stderr,"AUDIO036 SOURCE_CREATED guest=%08x callback=%08x format=%04x ch=%u rate=%u\n",g,cb,f.wFormatTag,f.nChannels,f.nSamplesPerSec);}break;}
  case 9:{xa029_store(c,a,p,0);uint32_t sends=arg(c,6),fx=arg(c,7),g=0;FAudioVoiceSends sl={0};FAudioSendDescriptor sd[XA029_LIMIT];FAudioEffectChain ec={0};FAudioEffectDescriptor ed[XA029_LIMIT];
   r=xa029_sends(c,a,sends,&sl,sd);
   if(r)fprintf(stderr,"AUDIO035 SEND_BUILD_FAIL hr=%08x ptr=%08x caller=%08x\n",r,sends,(unsigned)LD(MEM+sp(c),4));
   if(!r){r=xa029_chain(c,a,fx,&ec,ed,&owned);if(r)fprintf(stderr,"AUDIO035 EFFECT_BUILD_FAIL hr=%08x ptr=%08x caller=%08x\n",r,fx,(unsigned)LD(MEM+sp(c),4));}
   if(r)break;
   /* The linked FAudio factory ignores SetEffectChain's HRESULT. For the
    * equal-channel guest effect install the chain before publishing the voice
    * and propagate a real LockForProcess failure to the guest. */
   FAudioSubmixVoice*v=NULL;r=FAudio_CreateSubmixVoice(e,&v,arg(c,2),arg(c,3),arg(c,4),arg(c,5),sends?&sl:NULL,fx&&!owned.count?&ec:NULL);
   if(!r && owned.count) {
       r=FAudioVoice_SetEffectChain(v,&ec);
       fprintf(stderr,"AUDIO038 submix_effect hr=%08x channels=%u\n",r,arg(c,2));
       if(r) {FAudioVoice_DestroyVoice(v);v=NULL;}
   }
   if(r)fprintf(stderr,"AUDIO035 NATIVE_SUBMIX_FAIL hr=%08x channels=%u rate=%u flags=%u stage=%u sends=%u effects=%u caller=%08x\n",r,arg(c,2),arg(c,3),arg(c,4),arg(c,5),sl.SendCount,ec.EffectCount,(unsigned)LD(MEM+sp(c),4));
   if(!r){g=xa029_new(XA029_SUBMIX,v);if(!g){FAudioVoice_DestroyVoice(v);r=XA029_E_OUTOFMEMORY;}}if(!r)xa029_store(c,a,p,g);break;}
  case 10:{xa029_store(c,a,p,0);uint32_t fx=arg(c,6);FAudioEffectChain ec={0};FAudioEffectDescriptor ed[XA029_LIMIT];r=xa029_chain(c,a,fx,&ec,ed,&owned);if(r)break;FAudioMasteringVoice*v=NULL;r=FAudio_CreateMasteringVoice(e,&v,arg(c,2),arg(c,3),arg(c,4),arg(c,5),fx?&ec:NULL);if(!r){uint32_t g=xa029_new(XA029_MASTER,v);if(g)xa029_store(c,a,p,g);else{FAudioVoice_DestroyVoice(v);r=XA029_E_OUTOFMEMORY;}}break;}
  case 11:r=FAudio_StartEngine(e);break;
  case 12:FAudio_StopEngine(e);isvoid=1;break;
  case 13:r=FAudio_CommitOperationSet(e,p);break;
  case 14:case 15:xa029_missing(c,a,name);break;
  default:xa029_missing(c,a,name);
  }
 }else{FAudioVoice*v=o.native;FAudioSourceVoice*src=o.native;uint32_t p=argc>1?arg(c,1):0;
  switch(m){
  case 0:{FAudioVoiceDetails d={0};need(c,a,p,12);FAudioVoice_GetVoiceDetails(v,&d);ST(MEM+p,d.CreationFlags,4);ST(MEM+p+4,d.InputChannels,4);ST(MEM+p+8,d.InputSampleRate,4);isvoid=1;break;}
  case 1:{FAudioVoiceSends sl={0};FAudioSendDescriptor sd[XA029_LIMIT];r=xa029_sends(c,a,p,&sl,sd);if(!r)r=FAudioVoice_SetOutputVoices(v,p?&sl:NULL);break;}
  case 2:{FAudioEffectChain ec={0};FAudioEffectDescriptor ed[XA029_LIMIT];r=xa029_chain(c,a,p,&ec,ed,&owned);if(!r)r=FAudioVoice_SetEffectChain(v,p?&ec:NULL);break;}
  case 3:r=FAudioVoice_EnableEffect(v,p,arg(c,2));break;
  case 4:r=FAudioVoice_DisableEffect(v,p,arg(c,2));break;
  case 5:{int32_t enabled=0;need(c,a,arg(c,2),4);FAudioVoice_GetEffectState(v,p,&enabled);xa029_store(c,a,arg(c,2),enabled);isvoid=1;break;}
  case 6:{uint32_t q=arg(c,2),n=arg(c,3);if(!n||n>65536){r=XA029_E_INVALIDARG;break;}need(c,a,q,n);r=FAudioVoice_SetEffectParameters(v,p,MEM+q,n,arg(c,4));break;}
  case 7:{uint32_t q=arg(c,2),n=arg(c,3);if(!n||n>65536){r=XA029_E_INVALIDARG;break;}need(c,a,q,n);r=FAudioVoice_GetEffectParameters(v,p,MEM+q,n);break;}
  case 12:r=FAudioVoice_SetVolume(v,xa029_float(p),arg(c,2));break;
  case 13:{float f=0;need(c,a,p,4);FAudioVoice_GetVolume(v,&f);xa029_putfloat(c,a,p,f);isvoid=1;break;}
  case 14:{uint32_t q=arg(c,2);float f[8];if(!p||p>8){r=XA029_E_INVALIDARG;break;}need(c,a,q,p*4);memcpy(f,MEM+q,p*4);r=FAudioVoice_SetChannelVolumes(v,p,f,arg(c,3));break;}
  case 15:{uint32_t q=arg(c,2);float f[8]={0};if(!p||p>8){xa029_missing(c,a,name);break;}need(c,a,q,p*4);FAudioVoice_GetChannelVolumes(v,p,f);memcpy(MEM+q,f,p*4);isvoid=1;break;}
  case 16:{uint32_t sc=arg(c,2),dc=arg(c,3),q=arg(c,4);float f[64];struct xa029_obj d=xa029_find(p);if((p&&(d.kind!=XA029_MASTER&&d.kind!=XA029_SUBMIX))||!sc||sc>8||!dc||dc>8){r=XA029_E_INVALIDARG;break;}need(c,a,q,sc*dc*4);memcpy(f,MEM+q,sc*dc*4);r=FAudioVoice_SetOutputMatrix(v,d.native,sc,dc,f,arg(c,5));break;}
  case 18:{struct xa036_cb*b=o.kind==XA029_SOURCE?xa036_lookup(NULL,0,src):NULL;FAudioVoice_DestroyVoice(v);xa036_retire(c,a,b);xa029_delete(o.guest);isvoid=1;break;}
  case 19:r=FAudioSourceVoice_Start(src,p,arg(c,2));break;
  case 20:r=FAudioSourceVoice_Stop(src,p,arg(c,2));break;
  case 21:{FAudioBuffer b={0};if(arg(c,2)){r=XA029_E_NOTIMPL;break;}need(c,a,p,36);b.Flags=LD(MEM+p,4);b.AudioBytes=LD(MEM+p+4,4);uint32_t data=LD(MEM+p+8,4);if(!b.AudioBytes||b.AudioBytes>64u*1024u*1024u){r=XA029_E_INVALIDARG;break;}need(c,a,data,b.AudioBytes);b.pAudioData=MEM+data;b.PlayBegin=LD(MEM+p+12,4);b.PlayLength=LD(MEM+p+16,4);b.LoopBegin=LD(MEM+p+20,4);b.LoopLength=LD(MEM+p+24,4);b.LoopCount=LD(MEM+p+28,4);b.pContext=(void*)(uintptr_t)LD(MEM+p+32,4);r=FAudioSourceVoice_SubmitSourceBuffer(src,&b,NULL);if(!r){
    static _Atomic unsigned submits;
    unsigned n=atomic_fetch_add(&submits,1)+1;
    if(n<=8 || !(n%256)){
        unsigned active=0; for(unsigned j=0;j<b.AudioBytes;j++) if(b.pAudioData[j]){active=1;break;}
        fprintf(stderr,"AUDIO038 submit voice=%08x bytes=%u nonzero=%u count=%u\n",o.guest,b.AudioBytes,active,n);
    }
   }break;}
  case 22:r=FAudioSourceVoice_FlushSourceBuffers(src);break;
  case 23:r=FAudioSourceVoice_Discontinuity(src);break;
  case 24:r=FAudioSourceVoice_ExitLoop(src,p);break;
  case 25:{FAudioVoiceState st={0};need(c,a,p,16);FAudioSourceVoice_GetState(src,&st,0);ST(MEM+p,(uintptr_t)st.pCurrentBufferContext,4);ST(MEM+p+4,st.BuffersQueued,4);ST(MEM+p+8,st.SamplesPlayed,8);
    static _Atomic unsigned states, observations039, empty039;
    if(st.SamplesPlayed){
        if(!st.BuffersQueued)atomic_fetch_add(&empty039,1);
        unsigned count039=atomic_fetch_add(&observations039,1)+1;
        if(!(count039%1024))fprintf(stderr,"AUDIO039 queue observations=%u empty=%u voice=%08x current=%u\n",count039,atomic_load(&empty039),o.guest,st.BuffersQueued);
    }
    if(!(atomic_fetch_add(&states,1)%512))fprintf(stderr,"AUDIO038 state voice=%08x queued=%u played=%llu\n",o.guest,st.BuffersQueued,(unsigned long long)st.SamplesPlayed);
    isvoid=1;break;}
  case 26:r=FAudioSourceVoice_SetFrequencyRatio(src,xa029_float(p),arg(c,2));break;
  case 27:{float f=0;need(c,a,p,4);FAudioSourceVoice_GetFrequencyRatio(src,&f);xa029_putfloat(c,a,p,f);isvoid=1;break;}
  case 28:r=FAudioSourceVoice_SetSourceSampleRate(src,p);break;
  default:xa029_missing(c,a,name);
  }
 }
 for(unsigned i=0;i<owned.count;i++)owned.items[i]->Release(owned.items[i]);
 static _Atomic unsigned reports;unsigned n=atomic_fetch_add(&reports,1);if(n<128||r)fprintf(stderr,"AUDIO029 %s hr/result=%08x object=%08x\n",name,r,o.guest);
 ret(c,isvoid?(uint32_t)LD(c->r,4):r,argc);return 1;
}
