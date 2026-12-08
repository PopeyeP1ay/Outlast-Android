#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unordered_map>
#include <vector>
#include <mutex>
#include <android/native_window.h>
#include <android/log.h>
#include <windows.h>
#include <d3d9.h>
extern "C" {
#include "d3d9_backend.h"
#include "android_texture.h"
void dxvkAndroidSetWindow(ANativeWindow*);
HWND dxvkAndroidGetWindowHandle();
void dxvkAndroidSetRenderSize(uint32_t,uint32_t);
}
static_assert(sizeof(D3DVERTEXELEMENT9)==8,"vertex declaration ABI");
static_assert(sizeof(D3DVIEWPORT9)==24,"viewport ABI");
static_assert(sizeof(RECT)==16,"rectangle ABI");
static_assert(sizeof(D3DRECT)==16,"clear rectangle ABI");
static_assert(sizeof(BOOL)==4 && sizeof(DWORD)==4 && sizeof(INT)==4,"D3D scalar ABI");
#define LOG(...) do { fprintf(stderr,"DXVK012 ");fprintf(stderr,__VA_ARGS__);fprintf(stderr,"\n");__android_log_print(ANDROID_LOG_INFO,"OutlastDXVK012",__VA_ARGS__); } while(0)
static IDirect3D9* api=nullptr;
static IDirect3DDevice9* dev=nullptr;
static D3DState* state=nullptr;
static uint8_t* mem=nullptr;
static ANativeWindow* window=nullptr;
static thread_local char error[256];
static std::recursive_mutex adapter_mutex;
static unsigned long long submitted=0;
static uint64_t lastframe=0,lastcpu=0;
static bool scene=false;
struct Obj { IUnknown* ptr=nullptr; unsigned kind=0; bool dirty=true; bool decoded=false; };
static std::unordered_map<uint32_t,Obj> objs;
static uint32_t g(uint32_t a){uint32_t v;memcpy(&v,mem+a,4);return v;}
static uint32_t f(uint32_t a,unsigned i){return g(a+16+i*4);}
static unsigned kind(uint32_t a){return g(a+8);}
static bool good(HRESULT hr,const char* op){if(SUCCEEDED(hr))return true;snprintf(error,sizeof error,"%s HRESULT=%08x",op,(unsigned)hr);LOG("FAIL %s",error);return false;}
static bool fail(const char* op){return good(D3DERR_INVALIDCALL,op);}
#define OK(expr) do{if(!good((expr),#expr))return false;}while(0)
static uint64_t ns(clockid_t id){timespec t{};clock_gettime(id,&t);return uint64_t(t.tv_sec)*1000000000ull+t.tv_nsec;}
static void erase(uint32_t a){auto i=objs.find(a);if(i!=objs.end()){if(i->second.ptr)i->second.ptr->Release();objs.erase(i);}}
static void shutdown(){if(dev&&scene)dev->EndScene();scene=false;for(auto &p:objs)if(p.second.ptr)p.second.ptr->Release();objs.clear();if(dev)dev->Release();dev=nullptr;if(api)api->Release();api=nullptr;dxvkAndroidSetWindow(nullptr);window=nullptr;state=nullptr;lastframe=lastcpu=0;submitted=0;}
static bool create(ANativeWindow* w,D3DState* s,uint8_t* m){
 if(!w||!s||!m||!s->width||!s->height)return fail("missing surface or state");
 if(dev)return fail("second CreateDevice not implemented");
 mem=m;state=s;window=w;dxvkAndroidSetRenderSize(s->width,s->height);dxvkAndroidSetWindow(w);
 HWND hwnd=dxvkAndroidGetWindowHandle();api=Direct3DCreate9(D3D_SDK_VERSION);
 if(!hwnd||!api)return fail("Direct3DCreate9/window");
 uint32_t p[14];memcpy(p,s->pp,sizeof p);
 D3DPRESENT_PARAMETERS pp{};pp.BackBufferWidth=s->width;pp.BackBufferHeight=s->height;pp.BackBufferFormat=(D3DFORMAT)p[2];pp.BackBufferCount=p[3];pp.MultiSampleType=(D3DMULTISAMPLE_TYPE)p[4];pp.MultiSampleQuality=p[5];pp.SwapEffect=(D3DSWAPEFFECT)p[6];pp.hDeviceWindow=hwnd;pp.Windowed=p[8]!=0;pp.EnableAutoDepthStencil=p[9]!=0;pp.AutoDepthStencilFormat=(D3DFORMAT)p[10];pp.Flags=p[11];pp.FullScreen_RefreshRateInHz=p[12];pp.PresentationInterval=p[13];
 OK(api->CreateDevice(0,D3DDEVTYPE_HAL,hwnd,D3DCREATE_HARDWARE_VERTEXPROCESSING|D3DCREATE_MULTITHREADED,&pp,&dev));if(!dev)return fail("null native device");
 IDirect3DSurface9* b=nullptr;OK(dev->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&b));if(!b)return fail("null backbuffer");D3DSURFACE_DESC desc{};if(!good(b->GetDesc(&desc),"GetBackBuffer desc")){b->Release();return false;}if(desc.Width!=s->width||desc.Height!=s->height){b->Release();return fail("CreateDevice backbuffer differs from actual guest request");}objs[s->backbuffer]={b,4,false,false};
 if(s->ds){IDirect3DSurface9* ds=nullptr;OK(dev->GetDepthStencilSurface(&ds));if(!ds)return fail("null depth surface");objs[s->ds]={ds,4,false,false};}
 LOG("DEVICE LIVE %ux%u backbuffer=%08x; continuing original engine",s->width,s->height,s->backbuffer);return true;
}
static D3DFORMAT fmt(uint32_t a){return (D3DFORMAT)a;}
static bool bc(uint32_t a){return d3d_fmt_block(a)!=0;}
static IDirect3DBaseTexture9* texture(uint32_t a);
static IDirect3DSurface9* surface(uint32_t a){
 if(!a)return nullptr;auto &o=objs[a];if(o.ptr)return static_cast<IDirect3DSurface9*>(o.ptr);
 if(kind(a)!=4){fail("non-surface guest object");return nullptr;}
 uint32_t parent=f(a,7),lev=f(a,9),usage=f(a,3);IDirect3DSurface9* p=nullptr;HRESULT hr=D3DERR_INVALIDCALL;
 if(parent){auto t=texture(parent);if(!t)return nullptr;
  if(kind(parent)==1)hr=static_cast<IDirect3DTexture9*>(t)->GetSurfaceLevel(lev&65535,&p);
  else if(kind(parent)==2)hr=static_cast<IDirect3DCubeTexture9*>(t)->GetCubeMapSurface((D3DCUBEMAP_FACES)(lev>>16),lev&65535,&p);
  o.decoded=objs[parent].decoded;
 }else if(usage&D3DUSAGE_RENDERTARGET)hr=dev->CreateRenderTarget(f(a,0),f(a,1),fmt(f(a,2)),(D3DMULTISAMPLE_TYPE)f(a,8),0,FALSE,&p,nullptr);
 else if(usage&D3DUSAGE_DEPTHSTENCIL)hr=dev->CreateDepthStencilSurface(f(a,0),f(a,1),fmt(f(a,2)),(D3DMULTISAMPLE_TYPE)f(a,8),0,TRUE,&p,nullptr);
 else hr=dev->CreateOffscreenPlainSurface(f(a,0),f(a,1),fmt(f(a,2)),(D3DPOOL)f(a,4),&p,nullptr);
 if(!good(hr,"Create/GetSurface")||!p){LOG("surface guest=%08x fmt=%08x usage=%x pool=%u size=%ux%u parent=%08x",a,f(a,2),usage,f(a,4),f(a,0),f(a,1),parent);return nullptr;}
 o.ptr=p;o.kind=4;return p;
}
static IDirect3DBaseTexture9* texture(uint32_t a){
 if(!a)return nullptr;auto &o=objs[a];if(o.ptr)return static_cast<IDirect3DBaseTexture9*>(o.ptr);
 unsigned k=kind(a);if(k!=1&&k!=2){fail("unsupported guest texture kind");return nullptr;}
 uint32_t format=f(a,3),usage=f(a,4);HRESULT hr;IDirect3DBaseTexture9* p=nullptr;
 auto make=[&](D3DFORMAT format){if(k==1){IDirect3DTexture9* t=nullptr;auto h=dev->CreateTexture(f(a,0),f(a,1),f(a,2),usage,format,(D3DPOOL)f(a,5),&t,nullptr);p=t;return h;}IDirect3DCubeTexture9* t=nullptr;auto h=dev->CreateCubeTexture(f(a,0),f(a,2),usage,format,(D3DPOOL)f(a,5),&t,nullptr);p=t;return h;};
 hr=make(fmt(format));
 if(FAILED(hr)&&bc(format)&&!(usage&(D3DUSAGE_RENDERTARGET|D3DUSAGE_DEPTHSTENCIL))){if(p)p->Release();p=nullptr;hr=make(D3DFMT_A8R8G8B8);if(SUCCEEDED(hr)){o.decoded=true;LOG("BC fallback guest=%08x format=%08x -> A8R8G8B8",a,format);}}
 if(!good(hr,"CreateTexture/CubeTexture")||!p){LOG("texture guest=%08x fmt=%08x usage=%x pool=%u size=%ux%u levels=%u",a,format,usage,f(a,5),f(a,0),f(a,1),f(a,2));return nullptr;}
 static unsigned quality_texture_samples=0;
 if(!(usage&(D3DUSAGE_RENDERTARGET|D3DUSAGE_DEPTHSTENCIL))&&quality_texture_samples<96){
  ++quality_texture_samples;LOG("QUALITY023 texture kind=%u requested=%ux%u levels=%u format=%08x",k,f(a,0),f(a,1),f(a,2),format);
 }
 o.ptr=p;o.kind=k;return p;
}
// Guest locks keep the original guest storage. Upload only when a guest Unlock/Update marks dirty.
static bool upload(uint32_t a){
 auto p=surface(a);if(!p)return false;auto &o=objs[a];if(!o.dirty)return true;
 uint32_t width=f(a,0),height=f(a,1),format=f(a,2),pitch=f(a,6),usage=f(a,3);
 const uint8_t* src=d3d_surf_begin(a);if(!src){d3d_surf_end();o.dirty=false;return true;}
 if(usage&(D3DUSAGE_RENDERTARGET|D3DUSAGE_DEPTHSTENCIL)){d3d_surf_end();return fail("CPU upload to render/depth target unsupported");}
 unsigned block=d3d_fmt_block(format);unsigned rows=block?(height+3)/4:height;unsigned row=block?((width+3)/4)*block:width*d3d_fmt_bpp(format);
 std::vector<uint8_t> decoded;
 if(o.decoded){if(!width||!height||uint64_t(width)*height>16777216){d3d_surf_end();return fail("BC decode size");}decoded.resize(size_t(width)*height*4);if(!android_texture_rgba(format,width,height,pitch,src,decoded.data())){d3d_surf_end();return fail("BC decode failed");}for(size_t i=0;i<decoded.size();i+=4){auto tmp=decoded[i];decoded[i]=decoded[i+2];decoded[i+2]=tmp;}src=decoded.data();pitch=row=width*4;rows=height;}
 D3DLOCKED_RECT lr{};IDirect3DSurface9* staging=nullptr;auto hr=p->LockRect(&lr,nullptr,0);
 if(FAILED(hr)){hr=dev->CreateOffscreenPlainSurface(width,height,o.decoded?D3DFMT_A8R8G8B8:fmt(format),D3DPOOL_SYSTEMMEM,&staging,nullptr);if(SUCCEEDED(hr)&&staging)hr=staging->LockRect(&lr,nullptr,0);}
 if(FAILED(hr)||!lr.pBits){d3d_surf_end();if(staging)staging->Release();return good(FAILED(hr)?hr:D3DERR_INVALIDCALL,"texture LockRect/staging");}
 bool valid=lr.Pitch>0&&uint32_t(lr.Pitch)>=row&&pitch>=row;
 if(valid)for(unsigned y=0;y<rows;++y)memcpy(static_cast<uint8_t*>(lr.pBits)+size_t(y)*lr.Pitch,src+size_t(y)*pitch,row);
 d3d_surf_end();hr=(staging?staging:p)->UnlockRect();if(valid&&SUCCEEDED(hr)&&staging)hr=dev->UpdateSurface(staging,nullptr,p,nullptr);if(staging)staging->Release();if(!valid)return fail("texture pitch mismatch");if(!good(hr,"texture Unlock/UpdateSurface"))return false;o.dirty=false;return true;
}
static bool sync_tex(uint32_t a){if(!a)return true;if(!texture(a))return false;auto &o=objs[a];if(!o.dirty)return true;uint32_t arr=f(a,6),n=f(a,2)*f(a,7);if(!arr||n>128)return fail("texture level table");for(unsigned i=0;i<n;i++)if(!upload(g(arr+4*i)))return false;o.dirty=false;return true;}
static IUnknown* buffer(uint32_t a){
 if(!a)return nullptr;auto &o=objs[a];unsigned k=kind(a);if(k!=5&&k!=6){fail("non-buffer guest object");return nullptr;}
 if(!o.ptr){HRESULT hr; if(k==5){IDirect3DVertexBuffer9* b=nullptr;hr=dev->CreateVertexBuffer(f(a,0),f(a,1),f(a,2),(D3DPOOL)f(a,3),&b,nullptr);o.ptr=b;}else{IDirect3DIndexBuffer9* b=nullptr;hr=dev->CreateIndexBuffer(f(a,0),f(a,1),fmt(f(a,2)),(D3DPOOL)f(a,3),&b,nullptr);o.ptr=b;}if(!good(hr,"CreateVertex/IndexBuffer")||!o.ptr)return nullptr;o.kind=k;o.dirty=true;}
 if(o.dirty){void* bytes=nullptr;HRESULT hr;DWORD flags=(f(a,1)&D3DUSAGE_DYNAMIC)?D3DLOCK_DISCARD:0;uint32_t n=f(a,0);if(k==5)hr=static_cast<IDirect3DVertexBuffer9*>(o.ptr)->Lock(0,n,&bytes,flags);else hr=static_cast<IDirect3DIndexBuffer9*>(o.ptr)->Lock(0,n,&bytes,flags);if(!good(hr,"buffer Lock")||!bytes)return nullptr;memcpy(bytes,mem+f(a,4),n);hr=k==5?static_cast<IDirect3DVertexBuffer9*>(o.ptr)->Unlock():static_cast<IDirect3DIndexBuffer9*>(o.ptr)->Unlock();if(!good(hr,"buffer Unlock"))return nullptr;o.dirty=false;}return o.ptr;
}
static IUnknown* shader(uint32_t a,unsigned k){if(!a)return nullptr;auto &o=objs[a];if(o.ptr)return o.ptr;if(kind(a)!=k){fail("wrong shader/declaration kind");return nullptr;}HRESULT hr;const void* p=mem+f(a,0);if(k==7){IDirect3DVertexDeclaration9* d=nullptr;hr=dev->CreateVertexDeclaration(static_cast<const D3DVERTEXELEMENT9*>(p),&d);o.ptr=d;}else if(k==8){IDirect3DVertexShader9* d=nullptr;hr=dev->CreateVertexShader(static_cast<const DWORD*>(p),&d);o.ptr=d;}else{IDirect3DPixelShader9* d=nullptr;hr=dev->CreatePixelShader(static_cast<const DWORD*>(p),&d);o.ptr=d;}if(!good(hr,"CreateDeclaration/Shader")||!o.ptr)return nullptr;o.kind=k;return o.ptr;}
// State is applied on guest state-change calls, not by replaying 256 states per draw.
static bool targets(D3DState* s){if(!dev)return fail("missing device");for(unsigned i=0;i<4;i++){auto p=surface(s->rt[i]);if(s->rt[i]&&!p)return false;OK(dev->SetRenderTarget(i,p));}auto ds=surface(s->ds);if(s->ds&&!ds)return false;OK(dev->SetDepthStencilSurface(ds));D3DVIEWPORT9 v;memcpy(&v,s->viewport,sizeof v);OK(dev->SetViewport(&v));return true;}
static uint32_t lastRT[4]={},lastDS=0,lastVP[6]={};static bool targets_valid=false;
static bool sync_targets(D3DState* s){if(targets_valid&&lastDS==s->ds&&!memcmp(lastRT,s->rt,sizeof lastRT)&&!memcmp(lastVP,s->viewport,sizeof lastVP))return true;if(!targets(s))return false;memcpy(lastRT,s->rt,sizeof lastRT);memcpy(lastVP,s->viewport,sizeof lastVP);lastDS=s->ds;targets_valid=true;return true;}
static uint32_t lasttex[20]={},laststream[16]={},lastoff[16]={},laststride[16]={},lastfreq[16]={},lastindex=0,lastdecl=0,lastfvf=0,lastvs=0,lastps=0;static bool bindvalid=false;
static bool prepare_draw(D3DState* s,bool up,bool indexed){if(!sync_targets(s))return false;
 for(unsigned i=0;i<20;i++){auto a=s->tex[i];if(!sync_tex(a))return false;auto p=a?texture(a):nullptr;if(!bindvalid||lasttex[i]!=a){OK(dev->SetTexture(i<16?i:D3DVERTEXTEXTURESAMPLER0+i-16,p));lasttex[i]=a;}}
 if(s->decl){auto d=shader(s->decl,7);if(!d)return false;if(!bindvalid||lastdecl!=s->decl){OK(dev->SetVertexDeclaration(static_cast<IDirect3DVertexDeclaration9*>(d)));}}else if(s->fvf&&(!bindvalid||lastdecl||lastfvf!=s->fvf)){OK(dev->SetFVF(s->fvf));}else if(!s->decl&&!s->fvf)return fail("missing guest vertex layout");lastdecl=s->decl;lastfvf=s->fvf;
 if(!bindvalid||lastvs!=s->vs){auto p=shader(s->vs,8);if(s->vs&&!p)return false;OK(dev->SetVertexShader(static_cast<IDirect3DVertexShader9*>(p)));lastvs=s->vs;}
 if(!bindvalid||lastps!=s->ps){auto p=shader(s->ps,9);if(s->ps&&!p)return false;OK(dev->SetPixelShader(static_cast<IDirect3DPixelShader9*>(p)));lastps=s->ps;}
 if(!up){for(unsigned i=0;i<16;i++){auto a=s->stream[i];auto p=buffer(a);if(a&&!p)return false;if(!bindvalid||laststream[i]!=a||lastoff[i]!=s->stream_off[i]||laststride[i]!=s->stream_stride[i]){OK(dev->SetStreamSource(i,static_cast<IDirect3DVertexBuffer9*>(p),a?s->stream_off[i]:0,a?s->stream_stride[i]:0));laststream[i]=a;lastoff[i]=s->stream_off[i];laststride[i]=s->stream_stride[i];}if(!bindvalid||lastfreq[i]!=s->stream_freq[i]){OK(dev->SetStreamSourceFreq(i,s->stream_freq[i]?s->stream_freq[i]:1));lastfreq[i]=s->stream_freq[i];}}
 if(indexed){auto p=buffer(s->indices);if(!p)return fail("index buffer unavailable");if(!bindvalid||lastindex!=s->indices){OK(dev->SetIndices(static_cast<IDirect3DIndexBuffer9*>(p)));lastindex=s->indices;}}}
 bindvalid=true;return true;}
static IDirect3DQuery9* query(uint32_t a){auto &o=objs[a];if(o.ptr)return static_cast<IDirect3DQuery9*>(o.ptr);IDirect3DQuery9* q=nullptr;if(!good(dev->CreateQuery((D3DQUERYTYPE)f(a,0),&q),"CreateQuery")||!q)return nullptr;o.ptr=q;o.kind=10;return q;}
// Copy source through an independent GPU render target if guest surfaces alias.
// Keep the original rectangle/filter for the second leg; no CPU readback or fake success.
static bool rect015_valid(const RECT& r,const D3DSURFACE_DESC& d){
 return r.left>=0 && r.top>=0 && r.right>r.left && r.bottom>r.top &&
        (uint32_t)r.right<=d.Width && (uint32_t)r.bottom<=d.Height;
}
static HRESULT stretch015_stage(IDirect3DSurface9* a,IDirect3DSurface9* b,
 const D3DSURFACE_DESC& ad,const D3DSURFACE_DESC& bd,const RECT* sr,const RECT* dr,
 D3DTEXTUREFILTERTYPE filter){
 // Staging a depth surface as color or writing a multisampled destination is not equivalent.
 if(ad.Pool!=D3DPOOL_DEFAULT||bd.Pool!=D3DPOOL_DEFAULT||
    (ad.Usage&D3DUSAGE_DEPTHSTENCIL)||(bd.Usage&D3DUSAGE_DEPTHSTENCIL)||
    bd.MultiSampleType!=D3DMULTISAMPLE_NONE)return D3DERR_INVALIDCALL;
 IDirect3DSurface9* tmp=nullptr;
 HRESULT hr=dev->CreateRenderTarget(ad.Width,ad.Height,ad.Format,D3DMULTISAMPLE_NONE,0,FALSE,&tmp,nullptr);
 if(FAILED(hr)||!tmp){if(tmp)tmp->Release();LOG("STRETCH015 scratch allocation hr=%08x",(unsigned)hr);return FAILED(hr)?hr:D3DERR_INVALIDCALL;}
 hr=dev->StretchRect(a,nullptr,tmp,nullptr,D3DTEXF_NONE);
 if(SUCCEEDED(hr)){
  hr=dev->StretchRect(tmp,sr,b,dr,filter);
  if(FAILED(hr))LOG("STRETCH015 scratch destination copy hr=%08x",(unsigned)hr);
 }else LOG("STRETCH015 scratch source copy hr=%08x",(unsigned)hr);
 tmp->Release();return hr;
}

extern "C" {
const char* vk009_error(){return error;}
int vk009_init(ANativeWindow* w,D3DState* s,uint8_t* m){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);targets_valid=bindvalid=false;return create(w,s,m);}
void vk009_shutdown(){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);shutdown();targets_valid=bindvalid=false;}
int vk009_window_matches(ANativeWindow* w){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);return window==w;}
void vk009_created(uint32_t a){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);erase(a);objs[a]=Obj{};}
void vk009_dirty(uint32_t a,uint32_t parent){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);objs[a].dirty=true;if(parent)objs[parent].dirty=true;}
void vk009_freed(uint32_t a){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);erase(a);targets_valid=bindvalid=false;}
// Reset the existing native device; never fall back to EGL or report a fake success.
int vk009_reset(D3DState* s){
 std::lock_guard<std::recursive_mutex> lock(adapter_mutex);
 if(!dev||!window||!s)return fail("Reset missing device/window/state");
 if(scene)return fail("Reset requested inside BeginScene/EndScene");
 HWND hwnd=dxvkAndroidGetWindowHandle();if(!hwnd)return fail("Reset missing HWND");
 uint32_t p[14];memcpy(p,s->pp,sizeof p);
 D3DPRESENT_PARAMETERS pp{};pp.BackBufferWidth=s->width;pp.BackBufferHeight=s->height;pp.BackBufferFormat=(D3DFORMAT)p[2];pp.BackBufferCount=p[3];pp.MultiSampleType=(D3DMULTISAMPLE_TYPE)p[4];pp.MultiSampleQuality=p[5];pp.SwapEffect=(D3DSWAPEFFECT)p[6];pp.hDeviceWindow=hwnd;pp.Windowed=p[8]!=0;pp.EnableAutoDepthStencil=p[9]!=0;pp.AutoDepthStencilFormat=(D3DFORMAT)p[10];pp.Flags=p[11];pp.FullScreen_RefreshRateInHz=p[12];pp.PresentationInterval=p[13];
 LOG("RESET REQUEST %ux%u format=%u buffers=%u windowed=%u autoDS=%u depth=%u interval=%08x",s->width,s->height,p[2],p[3],p[8],p[9],p[10],p[13]);
 // Native references are held by the adapter independently of guest COM refcounts.
 // Drop default-pool surfaces first, then their parents/buffers; managed textures and
 // shader objects survive D3D9 Reset. Queries are discarded and recreated on Issue.
 unsigned released=0;
 auto drop=[&](Obj& o){if(o.ptr){o.ptr->Release();o.ptr=nullptr;o.dirty=true;o.decoded=false;++released;}};
 for(auto& kv:objs){auto& o=kv.second;if(o.ptr&&o.kind==4&&f(kv.first,4)==D3DPOOL_DEFAULT)drop(o);}
 for(auto& kv:objs){auto& o=kv.second;auto a=kv.first;if(!o.ptr)continue;
   if(((o.kind==1||o.kind==2)&&f(a,5)==D3DPOOL_DEFAULT)||((o.kind==5||o.kind==6)&&f(a,3)==D3DPOOL_DEFAULT)||o.kind==10)drop(o);
 }
 targets_valid=bindvalid=false;
 dxvkAndroidSetRenderSize(s->width,s->height);
 HRESULT hr=dev->Reset(&pp);LOG("RESET HRESULT=%08x released_native_refs=%u",(unsigned)hr,released);if(!good(hr,"IDirect3DDevice9::Reset"))return 0;
 // Reacquire the new implicit surfaces (guest IDs allocated by Dev_Reset).
 IDirect3DSurface9* b=nullptr;OK(dev->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&b));if(!b)return fail("Reset null backbuffer");
 D3DSURFACE_DESC desc{};if(!good(b->GetDesc(&desc),"Reset backbuffer GetDesc")){b->Release();return 0;}
 if(desc.Width!=s->width||desc.Height!=s->height){b->Release();return fail("Reset backbuffer dimensions differ from guest request");}
 objs[s->backbuffer]={b,4,false,false};
 auto put=[&](uint32_t a,unsigned i,uint32_t v){memcpy(mem+a+16+i*4,&v,4);};
 put(s->backbuffer,2,(uint32_t)desc.Format);put(s->backbuffer,6,desc.Width*d3d_fmt_bpp((uint32_t)desc.Format));put(s->backbuffer,8,(uint32_t)desc.MultiSampleType);
 if(pp.EnableAutoDepthStencil){if(!s->ds)return fail("Reset missing guest implicit depth surface");IDirect3DSurface9* ds=nullptr;OK(dev->GetDepthStencilSurface(&ds));if(!ds)return fail("Reset null depth surface");D3DSURFACE_DESC dd{};if(!good(ds->GetDesc(&dd),"Reset depth GetDesc")){ds->Release();return 0;}if(dd.Width!=s->width||dd.Height!=s->height){ds->Release();return fail("Reset depth dimensions differ");}objs[s->ds]={ds,4,false,false};put(s->ds,2,(uint32_t)dd.Format);put(s->ds,6,dd.Width*d3d_fmt_bpp((uint32_t)dd.Format));put(s->ds,8,(uint32_t)dd.MultiSampleType);}
 // D3D9 may modify presentation parameters. Preserve the guest HWND, not the 64-bit native handle.
 p[0]=desc.Width;p[1]=desc.Height;p[2]=(uint32_t)desc.Format;p[3]=pp.BackBufferCount;p[4]=(uint32_t)pp.MultiSampleType;p[5]=pp.MultiSampleQuality;p[6]=(uint32_t)pp.SwapEffect;p[8]=pp.Windowed;p[9]=pp.EnableAutoDepthStencil;p[10]=(uint32_t)pp.AutoDepthStencilFormat;p[11]=pp.Flags;p[12]=pp.FullScreen_RefreshRateInHz;p[13]=pp.PresentationInterval;memcpy(s->pp,p,sizeof p);
 // Reset clears the device state; rebuild the guest mirror from the native device.
 memset(s->rt,0,sizeof s->rt);s->rt[0]=s->backbuffer;
 memset(s->tex,0,sizeof s->tex);memset(s->stream,0,sizeof s->stream);memset(s->stream_off,0,sizeof s->stream_off);memset(s->stream_stride,0,sizeof s->stream_stride);for(unsigned i=0;i<16;++i)s->stream_freq[i]=1;
 s->indices=s->decl=s->vs=s->ps=s->fvf=0;
 D3DVIEWPORT9 viewport{};OK(dev->GetViewport(&viewport));memcpy(s->viewport,&viewport,sizeof viewport);RECT scissor{};OK(dev->GetScissorRect(&scissor));memcpy(s->scissor,&scissor,sizeof scissor);
 memset(s->rs,0,sizeof s->rs);const unsigned rs[]={7,8,9,14,15,16,19,20,22,23,24,25,26,27,28,29,34,35,36,37,38,48,52,53,54,55,56,57,58,59,60,128,129,130,131,132,133,134,135,136,137,139,140,141,142,143,145,146,147,148,151,152,154,155,156,157,158,159,160,161,162,163,165,166,167,168,170,171,172,173,174,175,176,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,198,199,200,201,202,203,204,205,206,207,208,209};
 for(auto i:rs){DWORD v=0;if(SUCCEEDED(dev->GetRenderState((D3DRENDERSTATETYPE)i,&v)))s->rs[i]=v;}
 memset(s->ss,0,sizeof s->ss);for(unsigned i=0;i<20;++i)for(unsigned j=1;j<14;++j){DWORD v=0;if(SUCCEEDED(dev->GetSamplerState(i<16?i:D3DVERTEXTEXTURESAMPLER0+i-16,(D3DSAMPLERSTATETYPE)j,&v)))s->ss[i][j]=v;}
 memset(s->tss,0,sizeof s->tss);const unsigned ts[]={1,2,3,4,5,6,7,8,9,10,11,22,23,24,26,27,28,32};for(unsigned i=0;i<8;++i)for(auto j:ts){DWORD v=0;if(SUCCEEDED(dev->GetTextureStageState(i,(D3DTEXTURESTAGESTATETYPE)j,&v)))s->tss[i][j]=v;}
 memset(s->transform,0,sizeof s->transform);for(unsigned i=0;i<512;++i){if(i!=2&&i!=3&&!(i>=16&&i<=23)&&i<256)continue;D3DMATRIX mat{};if(SUCCEEDED(dev->GetTransform((D3DTRANSFORMSTATETYPE)i,&mat)))memcpy(s->transform[i],&mat,sizeof mat);}
 memset(s->clip_planes,0,sizeof s->clip_planes);for(unsigned i=0;i<6;++i)dev->GetClipPlane(i,s->clip_planes[i]);
 memset(s->vsc,0,sizeof s->vsc);memset(s->psc,0,sizeof s->psc);memset(s->vsb,0,sizeof s->vsb);memset(s->psb,0,sizeof s->psb);memset(s->vsi,0,sizeof s->vsi);memset(s->psi,0,sizeof s->psi);s->vsc_dirty=s->psc_dirty=1;
 lastframe=lastcpu=0;LOG("RESET PASS backbuffer=%08x %ux%u native_format=%u depth=%08x",s->backbuffer,desc.Width,desc.Height,(unsigned)desc.Format,s->ds);return 1;
}
int vk009_scene(int begin){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);if(!dev)return fail("scene without device");if(!good(begin?dev->BeginScene():dev->EndScene(),begin?"BeginScene":"EndScene"))return 0;scene=begin!=0;return 1;}
int vk009_rs(uint32_t i,uint32_t v){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);return dev&&good(dev->SetRenderState((D3DRENDERSTATETYPE)i,v),"SetRenderState");}
int vk009_ss(uint32_t i,uint32_t j,uint32_t v){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);
 if(!dev||!good(dev->SetSamplerState(i,(D3DSAMPLERSTATETYPE)j,v),"SetSamplerState"))return 0;
 static unsigned count=0;static uint32_t last[32][14]{};static bool seen[32][14]{};unsigned n=i>=257?i-257+16:i;
 if(count<96&&n<32&&j<14&&(j==5||j==6||j==7||j==8||j==9||j==10)&&(!seen[n][j]||last[n][j]!=v)){
  seen[n][j]=true;last[n][j]=v;++count;LOG("QUALITY023 sampler=%u state=%u accepted=%u",i,j,v);
 }return 1;
}
int vk009_tss(uint32_t i,uint32_t j,uint32_t v){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);return dev&&good(dev->SetTextureStageState(i,(D3DTEXTURESTAGESTATETYPE)j,v),"SetTextureStageState");}
int vk009_transform(uint32_t i,const void* p){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);return dev&&good(dev->SetTransform((D3DTRANSFORMSTATETYPE)i,static_cast<const D3DMATRIX*>(p)),"SetTransform");}
int vk009_clip(uint32_t i,const void* p){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);return dev&&good(dev->SetClipPlane(i,static_cast<const float*>(p)),"SetClipPlane");}
int vk009_scissor(const void* p){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);return dev&&good(dev->SetScissorRect(static_cast<const RECT*>(p)),"SetScissorRect");}
int vk009_constant(uint32_t type,uint32_t start,const void* p,uint32_t n){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);if(!dev)return 0;switch(type){case 0:return good(dev->SetVertexShaderConstantB(start,static_cast<const BOOL*>(p),n),"VSConstantB");case 1:return good(dev->SetPixelShaderConstantB(start,static_cast<const BOOL*>(p),n),"PSConstantB");case 2:return good(dev->SetVertexShaderConstantI(start,static_cast<const int*>(p),n),"VSConstantI");case 3:return good(dev->SetPixelShaderConstantI(start,static_cast<const int*>(p),n),"PSConstantI");case 4:return good(dev->SetVertexShaderConstantF(start,static_cast<const float*>(p),n),"VSConstantF");case 5:return good(dev->SetPixelShaderConstantF(start,static_cast<const float*>(p),n),"PSConstantF");default:return 0;}}
int vk009_clear(D3DState* s,uint32_t n,uint32_t rect,uint32_t flags,uint32_t color,float z,uint32_t stencil){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);if(!sync_targets(s))return 0;return good(dev->Clear(n,rect?reinterpret_cast<const D3DRECT*>(mem+rect):nullptr,flags,color,z,stencil),"Clear");}
int vk009_draw(D3DState* s,uint32_t prim,uint32_t start,uint32_t n,int indexed,int32_t base,uint32_t min,uint32_t vertices){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);if(!prepare_draw(s,false,indexed))return 0;auto hr=indexed?dev->DrawIndexedPrimitive((D3DPRIMITIVETYPE)prim,base,min,vertices,start,n):dev->DrawPrimitive((D3DPRIMITIVETYPE)prim,start,n);if(!good(hr,"DrawPrimitive/Indexed"))return 0;s->draws++;if(s->draws==1)LOG("FIRST ORIGINAL DRAW PASS primitive=%u count=%u",prim,n);return 1;}
int vk009_draw_up(D3DState* s,uint32_t prim,uint32_t n,uint32_t data,uint32_t stride,uint32_t idata,uint32_t ifmt,uint32_t min,uint32_t vertices){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);if(!prepare_draw(s,true,idata!=0))return 0;auto hr=idata?dev->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)prim,min,vertices,n,mem+idata,fmt(ifmt),mem+data,stride):dev->DrawPrimitiveUP((D3DPRIMITIVETYPE)prim,n,mem+data,stride);bindvalid=false;if(!good(hr,"DrawPrimitiveUP/IndexedUP"))return 0;s->draws++;if(s->draws==1)LOG("FIRST ORIGINAL DRAW UP PASS primitive=%u count=%u",prim,n);return 1;}
int vk009_stretch(D3DState*,uint32_t src,uint32_t sr,uint32_t dst,uint32_t dr,uint32_t filter){
 std::lock_guard<std::recursive_mutex> lock(adapter_mutex);
 auto a=surface(src),b=surface(dst);if(!a||!b)return 0;if(!upload(src))return 0;
 D3DSURFACE_DESC ad{},bd{};
 if(!good(a->GetDesc(&ad),"StretchRect source GetDesc")||!good(b->GetDesc(&bd),"StretchRect destination GetDesc"))return 0;
 RECT ar{0,0,(LONG)ad.Width,(LONG)ad.Height},br{0,0,(LONG)bd.Width,(LONG)bd.Height};
 if(sr)memcpy(&ar,mem+sr,sizeof ar);if(dr)memcpy(&br,mem+dr,sizeof br);
 const RECT* ap=sr?&ar:nullptr;const RECT* bp=dr?&br:nullptr;
 const auto ft=(D3DTEXTUREFILTERTYPE)filter;
 const uint32_t sp=f(src,7),dp=f(dst,7);
 // Native pointer equality catches the same image even with distinct guest handles.
 // Stage same-parent surfaces conservatively, as in the verified Blit353 design.
 const bool alias=a==b||src==dst||(sp&&sp==dp);
 auto describe=[&](HRESULT hr){LOG("STRETCH015 hr=%08x alias=%d scene=%d filter=%u src=%08x native=%ux%u fmt=%08x usage=%x pool=%u ms=%u parent=%08x level=%x rect=%d,%d,%d,%d dst=%08x native=%ux%u fmt=%08x usage=%x pool=%u ms=%u parent=%08x level=%x rect=%d,%d,%d,%d",(unsigned)hr,(int)alias,(int)scene,filter,src,ad.Width,ad.Height,(unsigned)ad.Format,(unsigned)ad.Usage,(unsigned)ad.Pool,(unsigned)ad.MultiSampleType,sp,f(src,9),(int)ar.left,(int)ar.top,(int)ar.right,(int)ar.bottom,dst,bd.Width,bd.Height,(unsigned)bd.Format,(unsigned)bd.Usage,(unsigned)bd.Pool,(unsigned)bd.MultiSampleType,dp,f(dst,9),(int)br.left,(int)br.top,(int)br.right,(int)br.bottom);};
 // Do not silently change a rectangle, scale, filter, or unsupported resource format.
 if(filter>2||!rect015_valid(ar,ad)||!rect015_valid(br,bd)){describe(D3DERR_INVALIDCALL);return fail("STRETCH015 invalid rectangle/filter");}
 bool staged=alias;
 auto copy=[&]()->HRESULT{
  if(staged)return stretch015_stage(a,b,ad,bd,ap,bp,ft);
  return dev->StretchRect(a,ap,b,bp,ft);
 };
 HRESULT hr=copy();
 if(hr==D3DERR_INVALIDCALL){
  describe(hr);
  // Some D3D9 implementations reject StretchRect during a scene. Temporarily
  // end and restore the native scene without changing the guest scene state.
  const bool reopen=scene;
  if(reopen){HRESULT e=dev->EndScene();if(!good(e,"STRETCH015 EndScene"))return 0;scene=false;hr=copy();}
  // Retry with a real intermediate only for a rejected direct copy. Staging
  // must succeed on both GPU copies before returning success.
  if(hr==D3DERR_INVALIDCALL&&!staged){staged=true;hr=copy();}
  if(reopen){HRESULT e=dev->BeginScene();if(!good(e,"STRETCH015 restore BeginScene"))return 0;scene=true;}
 }
 if(FAILED(hr)){describe(hr);return good(hr,"STRETCH015 final copy");}
 objs[dst].dirty=false;
 static unsigned calls=0,stage_calls=0;
 if(staged){if(++stage_calls<=8||stage_calls%120==0)LOG("STRETCH015 STAGED PASS alias=%d count=%u src=%08x dst=%08x",(int)alias,stage_calls,src,dst);}
 else if(++calls<=4)LOG("STRETCH015 DIRECT PASS src=%08x dst=%08x",src,dst);
 return 1;
}
int vk009_fill(D3DState*,uint32_t a,uint32_t r,uint32_t c){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);auto p=surface(a);if(!p)return 0;bool ok=good(dev->ColorFill(p,r?reinterpret_cast<const RECT*>(mem+r):nullptr,c),"ColorFill");if(ok)objs[a].dirty=false;return ok;}
int vk009_readback(D3DState*,uint32_t src,uint32_t dst){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);if(bc(f(dst,2)))return fail("compressed render-target readback unsupported");auto a=surface(src),b=surface(dst);if(!a||!b)return 0;if(!good(dev->GetRenderTargetData(a,b),"GetRenderTargetData"))return 0;D3DLOCKED_RECT lr{};if(!good(b->LockRect(&lr,nullptr,D3DLOCK_READONLY),"readback LockRect"))return 0;uint32_t pitch=0;uint8_t* out=d3d_surf_lock_native(dst,&pitch);bool valid=out&&lr.pBits&&lr.Pitch>0&&(uint32_t)lr.Pitch>=pitch;if(valid)for(unsigned y=0;y<f(dst,1);++y)memcpy(out+size_t(y)*pitch,static_cast<const uint8_t*>(lr.pBits)+size_t(y)*lr.Pitch,pitch);d3d_surf_unlock_native(dst);auto hr=b->UnlockRect();objs[dst].dirty=false;return valid&&good(hr,"readback UnlockRect");}
int vk009_present(D3DState* s){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);if(!dev)return 0;auto start=ns(CLOCK_MONOTONIC);if(!good(dev->Present(nullptr,nullptr,nullptr,nullptr),"Present"))return 0;auto now=ns(CLOCK_MONOTONIC),cpu=ns(CLOCK_THREAD_CPUTIME_ID);++s->frames;++submitted;if(submitted<=3||submitted%30==0)LOG("PRESENT PASS frame=%llu draws=%llu frame_ms=%.2f present_ms=%.2f render_thread_cpu_ms=%.2f",submitted,(unsigned long long)s->draws,lastframe?(now-lastframe)/1e6:0.,(now-start)/1e6,lastcpu&&cpu>=lastcpu?(cpu-lastcpu)/1e6:0.);lastframe=now;lastcpu=cpu;return 1;}
uint32_t vk009_issue(uint32_t a,uint32_t flags){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);if(!dev)return D3DERR_INVALIDCALL;auto p=query(a);return p?(uint32_t)p->Issue(flags):D3DERR_NOTAVAILABLE;}
uint32_t vk009_poll(uint32_t a,int flush,uint32_t* value){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);if(!dev)return D3DERR_INVALIDCALL;auto p=query(a);if(!p)return D3DERR_NOTAVAILABLE;return (uint32_t)p->GetData(value,4,flush?D3DGETDATA_FLUSH:0);}
void vk009_query_free(uint32_t a){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);erase(a);}
unsigned vk009_query_count(){std::lock_guard<std::recursive_mutex> lock(adapter_mutex);unsigned n=0;for(auto &v:objs)if(v.second.kind==10)n++;return n;}
}
