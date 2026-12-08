#define XA036_CAP 2048u

struct xa036_cb {
 FAudioEngineCallback ec;
 FAudioVoiceCallback vc;
 FAudio *engine;
 FAudioSourceVoice *voice;
 uint32_t guest,fn[7],generation;
 unsigned live,kind,inflight;
};
static struct xa036_cb xa036_cbs[XA036_CAP];
static unsigned xa036_started,xa036_fault;
static pthread_mutex_t xa036_mu=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t xa036_cv=PTHREAD_COND_INITIALIZER;
static struct ol62_thread xa036_thread;
static pthread_t xa036_tid;
#include "dispatch038.h"
#define XA036_EC(p) ((struct xa036_cb*)((char*)(p)-offsetof(struct xa036_cb,ec)))
#define XA036_VC(p) ((struct xa036_cb*)((char*)(p)-offsetof(struct xa036_cb,vc)))
static void FAUDIOCALL xa036_es(FAudioEngineCallback*p){xa036_enqueue(XA036_EC(p),0,0,0,0);}
static void FAUDIOCALL xa036_ee(FAudioEngineCallback*p){xa036_enqueue(XA036_EC(p),1,0,0,0);}
static void FAUDIOCALL xa036_er(FAudioEngineCallback*p,uint32_t e){xa036_enqueue(XA036_EC(p),2,1,e,0);}
static void FAUDIOCALL xa036_vs(FAudioVoiceCallback*p,uint32_t n){xa036_enqueue(XA036_VC(p),0,1,n,0);}
static void FAUDIOCALL xa036_ve(FAudioVoiceCallback*p){xa036_enqueue(XA036_VC(p),1,0,0,0);}
static void FAUDIOCALL xa036_stream(FAudioVoiceCallback*p){xa036_enqueue(XA036_VC(p),2,0,0,0);}
static void FAUDIOCALL xa036_bs(FAudioVoiceCallback*p,void*x){xa036_enqueue(XA036_VC(p),3,1,(uint32_t)(uintptr_t)x,0);}
static void FAUDIOCALL xa036_be(FAudioVoiceCallback*p,void*x){xa036_enqueue(XA036_VC(p),4,1,(uint32_t)(uintptr_t)x,0);}
static void FAUDIOCALL xa036_loop(FAudioVoiceCallback*p,void*x){xa036_enqueue(XA036_VC(p),5,1,(uint32_t)(uintptr_t)x,0);}
static void FAUDIOCALL xa036_error(FAudioVoiceCallback*p,void*x,uint32_t e){xa036_enqueue(XA036_VC(p),6,2,(uint32_t)(uintptr_t)x,e);}
static uint32_t xa036_start(CPU*c,uint32_t a){
 /* Caller holds xa036_mu; worker cannot consume until released. */
 if(xa036_started)return xa036_fault?XA029_E_FAIL:0;
 if(ol62_monitor()||rt_workers_stopping())return XA029_E_FAIL;
 uint32_t teb=LD(c->r+272,4);if(!good(teb,0x38))return XA029_E_POINTER;
 if(ol62_layout(&xa036_thread,1024u*1024u,LD(MEM+teb+0x30,4),1))return XA029_E_OUTOFMEMORY;
 pthread_mutex_lock(&ol61_mu);ol62_active++;pthread_mutex_unlock(&ol61_mu);
 if(pthread_create(&xa036_tid,NULL,xa036_worker,NULL)){
  pthread_mutex_lock(&ol61_mu);ol62_active--;pthread_cond_broadcast(&ol61_cv);pthread_mutex_unlock(&ol61_mu);
  ol62_dispose(&xa036_thread);return XA029_E_OUTOFMEMORY;
 }
 pthread_detach(xa036_tid);xa036_started=1;fprintf(stderr,"AUDIO036 CALLBACK_WORKER_STARTED\n");return 0;
}
static struct xa036_cb *xa036_new(CPU*c,uint32_t a,FAudio*e,uint32_t guest,unsigned kind,uint32_t *hr){
 *hr=XA029_E_POINTER;if(!guest)return NULL;need(c,a,guest,4);uint32_t vt=LD(MEM+guest,4);unsigned n=kind==1?3:7;
 if(!vt)return NULL;need(c,a,vt,4*n);uint32_t fn[7]={0};
 for(unsigned i=0;i<n;i++){fn[i]=LD(MEM+vt+4*i,4);fprintf(stderr,"AUDIO036 CALLBACK_TARGET kind=%u guest=%08x vtable=%08x slot=%u fn=%08x\n",kind,guest,vt,i,fn[i]);if(!fn[i]||!rt_has_fn(fn[i])){fprintf(stderr,"AUDIO036 CALLBACK_MISSING fn=%08x slot=%u\n",fn[i],i);*hr=XA029_E_NOTIMPL;return NULL;}}
 pthread_mutex_lock(&xa036_mu);
 /* A duplicate engine registration is rejected rather than adding twice. */
 if(kind==1)for(unsigned i=0;i<XA036_CAP;i++)if(xa036_cbs[i].live&&xa036_cbs[i].kind==1&&xa036_cbs[i].engine==e&&xa036_cbs[i].guest==guest){pthread_mutex_unlock(&xa036_mu);*hr=XA029_E_INVALIDARG;return NULL;}
 *hr=xa036_start(c,a);if(*hr){pthread_mutex_unlock(&xa036_mu);return NULL;}
 unsigned i=0;while(i<XA036_CAP&&(xa036_cbs[i].live||xa036_cbs[i].inflight))i++;
 if(i==XA036_CAP){pthread_mutex_unlock(&xa036_mu);*hr=XA029_E_OUTOFMEMORY;return NULL;}
 struct xa036_cb*b=&xa036_cbs[i];uint32_t gen=b->generation+1;memset(b,0,sizeof *b);b->generation=gen;b->engine=e;b->guest=guest;b->kind=kind;memcpy(b->fn,fn,sizeof fn);
 b->ec=(FAudioEngineCallback){.OnProcessingPassStart=xa036_es,.OnProcessingPassEnd=xa036_ee,.OnCriticalError=xa036_er};
 b->vc=(FAudioVoiceCallback){.OnVoiceProcessingPassStart=xa036_vs,.OnVoiceProcessingPassEnd=xa036_ve,.OnStreamEnd=xa036_stream,.OnBufferStart=xa036_bs,.OnBufferEnd=xa036_be,.OnLoopEnd=xa036_loop,.OnVoiceError=xa036_error};
 b->live=1;pthread_mutex_unlock(&xa036_mu);*hr=0;return b;
}
static struct xa036_cb *xa036_lookup(FAudio*e,uint32_t guest,FAudioSourceVoice*v){
 struct xa036_cb*b=NULL;pthread_mutex_lock(&xa036_mu);for(unsigned i=0;i<XA036_CAP;i++){struct xa036_cb*x=&xa036_cbs[i];if(x->live&&((v&&x->kind==2&&x->voice==v)||(!v&&x->kind==1&&x->engine==e&&x->guest==guest))){b=x;break;}}pthread_mutex_unlock(&xa036_mu);return b;
}
static void xa036_retire(CPU*c,uint32_t a,struct xa036_cb*b){
 if(!b)return;pthread_mutex_lock(&xa036_mu);b->live=0;b->generation++;
 /* Native registration/voice has already been removed, so no future enqueue.
    In-flight guest callback must complete before its owner may be freed. */
 struct timespec ts;clock_gettime(CLOCK_REALTIME,&ts);ts.tv_sec+=3;
 while(b->inflight&&!pthread_equal(pthread_self(),xa036_tid)){
  if(pthread_cond_timedwait(&xa036_cv,&xa036_mu,&ts)){fprintf(stderr,"AUDIO036 CALLBACK_RETIRE_TIMEOUT guest=%08x\n",b->guest);pthread_mutex_unlock(&xa036_mu);rt_trap(c,TRAP_UNSUPPORTED,a);return;}
 }
 pthread_mutex_unlock(&xa036_mu);
}
static uint32_t xa036_register(CPU*c,uint32_t a,FAudio*e,uint32_t guest){
 uint32_t hr;struct xa036_cb*b=xa036_new(c,a,e,guest,1,&hr);if(!b)return hr;
 hr=FAudio_RegisterForCallbacks(e,&b->ec);if(hr)xa036_retire(c,a,b);
 fprintf(stderr,"AUDIO036 REGISTER hr=%08x guest=%08x\n",hr,guest);return hr;
}
static void xa036_unregister(CPU*c,uint32_t a,FAudio*e,uint32_t guest){
 struct xa036_cb*b=xa036_lookup(e,guest,NULL);if(!b){fprintf(stderr,"AUDIO036 UNREGISTER no successful registration guest=%08x\n",guest);return;}
 FAudio_UnregisterForCallbacks(e,&b->ec);xa036_retire(c,a,b);fprintf(stderr,"AUDIO036 UNREGISTER guest=%08x\n",guest);
}
static void xa036_engine_release(CPU*c,uint32_t a,FAudio*e){
 /* Called only after FAudio reports final release. Native callback list is gone. */
 for(unsigned i=0;i<XA036_CAP;i++){
  pthread_mutex_lock(&xa036_mu);int match=xa036_cbs[i].live&&xa036_cbs[i].engine==e&&xa036_cbs[i].kind==1;pthread_mutex_unlock(&xa036_mu);
  if(match)xa036_retire(c,a,&xa036_cbs[i]);
 }
}
