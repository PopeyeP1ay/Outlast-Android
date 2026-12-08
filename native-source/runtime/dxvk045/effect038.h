#include <FAPOBase.h>

/* Adapter for the original game's in-place six-channel XAPO. Format lock,
 * processing, parameter changes and lifetime run the original guest methods. */
typedef struct {
    FAPOBase base;
    FAPORegistrationProperties props;
    uint32_t guest, scratch, frames, channels;
    unsigned locked, calls;
} Fx038;
typedef struct { FAPO *items[XA029_LIMIT]; unsigned count; } Fx038Refs;

static uint32_t fx038_method(Fx038 *f,unsigned slot,uint32_t *words,unsigned argc) {
    uint32_t vt=LD(MEM+f->guest,4), fn=LD(MEM+vt+4*slot,4), result=XA029_E_FAIL;
    words[0]=f->guest;
    return xa038_call(fn,words,argc,&result) ? XA029_E_FAIL : result;
}

static uint32_t FAPOCALL fx038_lock(void *obj,uint32_t ni,const FAPOLockForProcessBufferParameters *in,
                                   uint32_t no,const FAPOLockForProcessBufferParameters *out) {
    Fx038 *f=obj;
    if (ni!=1 || no!=1 || f->locked || !in || !out) return XA029_E_INVALIDARG;
    const FAudioWaveFormatEx *formats[]={in->pFormat,out->pFormat};
    uint32_t frames=in->MaxFrameCount;
    if (!frames || frames>UINT32_MAX/24-8 || frames!=out->MaxFrameCount) return XA029_E_INVALIDARG;
    uint32_t scratch=gmalloc_try(128+frames*24);
    if (!scratch) return XA029_E_OUTOFMEMORY;
    for (int i=0;i<2;i++) {
        const FAudioWaveFormatEx *fmt=formats[i];
        if (!fmt || fmt->nChannels!=6 || fmt->wBitsPerSample!=32 ||
            !((fmt->wFormatTag==0xfffe && fmt->cbSize==22) || (fmt->wFormatTag==3 && !fmt->cbSize))) {
            gfree(scratch); return XA029_E_INVALIDARG;
        }
        uint32_t p=scratch+40*i;
        memcpy(MEM+p,fmt,18+fmt->cbSize);
        ST(MEM+scratch+80+8*i,p,4);
        ST(MEM+scratch+84+8*i,frames,4);
    }
    uint32_t words[]={0,1,scratch+80,1,scratch+88};
    uint32_t hr=fx038_method(f,8,words,5);
    if (hr) { gfree(scratch); return hr; }
    f->scratch=scratch; f->frames=frames; f->channels=6; f->locked=1;
    fprintf(stderr,"AUDIO038 effect_lock channels=6 frames=%u guest=%08x\n",frames,f->guest);
    return 0;
}

static void FAPOCALL fx038_unlock(void *obj) {
    Fx038 *f=obj;
    if (f->locked) {
        uint32_t args[1];
        fx038_method(f,9,args,1);
        f->locked=0;
        gfree(f->scratch);
        f->scratch=0;
    }
}

static void FAPOCALL fx038_process(void *obj,uint32_t ni,const FAPOProcessBufferParameters *in,
                                   uint32_t no,FAPOProcessBufferParameters *out,int32_t enabled) {
    Fx038 *f=obj;
    if (!f->locked || ni!=1 || no!=1 || !in || !out || in->ValidFrameCount>f->frames) {
        rt_worker_failure(TRAP_UNSUPPORTED,0xf4e420); return;
    }
    uint32_t buf=f->scratch+128, desc=f->scratch+96;
    uint32_t frames=in->ValidFrameCount, bytes=frames*24;
    if (in->BufferFlags==FAPO_BUFFER_VALID && bytes) memcpy(MEM+buf,in->pBuffer,bytes);
    else if (bytes) memset(MEM+buf,0,bytes);
    ST(MEM+desc,buf,4); ST(MEM+desc+4,in->BufferFlags,4); ST(MEM+desc+8,frames,4);
    memcpy(MEM+desc+12,MEM+desc,12);
    uint32_t args[]={0,1,desc,1,desc+12,enabled};
    fx038_method(f,10,args,6);
    out->BufferFlags=LD(MEM+desc+16,4);
    out->ValidFrameCount=LD(MEM+desc+20,4);
    if (out->ValidFrameCount>frames) {rt_worker_failure(TRAP_UNSUPPORTED,0xf4e420);return;}
    if (out->BufferFlags==FAPO_BUFFER_VALID && out->ValidFrameCount)
        memcpy(out->pBuffer,MEM+buf,out->ValidFrameCount*24);
    if (++f->calls==1) fprintf(stderr,"AUDIO038 effect_process guest=%08x frames=%u enabled=%d\n",f->guest,frames,enabled);
}

static void fx038_params(Fx038 *f,void *data,uint32_t bytes,unsigned slot) {
    /* Constructor passes a one-byte parameter block to CXAPOParametersBase. */
    if (!data || bytes!=1) {rt_worker_failure(TRAP_UNSUPPORTED,0x1918438);return;}
    uint32_t tmp=gmalloc_try(1);
    if (!tmp) {rt_worker_failure(TRAP_UNSUPPORTED,0x1918438);return;}
    uint32_t iface=f->guest+0x20, vt=LD(MEM+iface,4), args[]={iface,tmp,bytes};
    if (slot==3) memcpy(MEM+tmp,data,1);
    if (!xa038_call(LD(MEM+vt+4*slot,4),args,3,NULL) && slot==4) memcpy(data,MEM+tmp,1);
    gfree(tmp);
}
static void FAPOCALL fx038_set(void *obj,const void *p,uint32_t bytes) { fx038_params(obj,(void*)p,bytes,3); }
static void FAPOCALL fx038_get(void *obj,void *p,uint32_t bytes) { fx038_params(obj,p,bytes,4); }
static void FAPOCALL fx038_free(void *obj) {
    Fx038 *f=obj;
    fx038_unlock(f);
    uint32_t args[1];
    fx038_method(f,2,args,1);
    free(f);
}

static FAPO *fx038_new(CPU *c,uint32_t a,uint32_t guest,Fx038Refs *refs) {
    if (!good(guest,0x6c) || LD(MEM+guest,4)!=0x1918450 ||
        LD(MEM+guest+0x20,4)!=0x1918438 || refs->count==XA029_LIMIT) return NULL;
    uint32_t props=LD(MEM+guest+4,4);
    _Static_assert(sizeof(FAPORegistrationProperties)==0x42c,"Win32 XAPO registration");
    need(c,a,props,sizeof(FAPORegistrationProperties));
    pthread_mutex_lock(&xa036_mu);
    uint32_t hr=xa036_start(c,a);
    pthread_mutex_unlock(&xa036_mu);
    if (hr) return NULL;
    Fx038 *f=calloc(1,sizeof *f);
    if (!f) return NULL;
    f->guest=guest;
    memcpy(&f->props,MEM+props,sizeof f->props);
    CreateFAPOBase(&f->base,&f->props,NULL,0,0);
    FAPO *native=&f->base.base;
    f->base.Destructor=fx038_free;
    native->LockForProcess=fx038_lock; native->UnlockForProcess=fx038_unlock;
    native->Process=fx038_process; native->SetParameters=fx038_set; native->GetParameters=fx038_get;
    uint32_t args[1]={guest};
    if (xa038_call(0xf4e380,args,1,NULL)) {free(f);return NULL;}
    refs->items[refs->count++]=native;
    return native;
}
