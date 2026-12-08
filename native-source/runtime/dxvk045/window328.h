#pragma once
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <pthread.h>
/* Logical top-level Win32 window for the existing headless renderer.
 * No Android surface, native message pump, desktop drawing or fake rendering.
 * Owner-thread only for window mutation; callbacks use original guest code.
 * Tokens are private and never passed to host window APIs. */
#define W166_CLASSES 32u
#define W166_WINDOWS 32u
#define W166_NAME 128u
#define W166_BASE 0xe6000000u
static struct {uint32_t atom,instance,proc,style;unsigned wide;uint16_t name[W166_NAME];} w166_class[W166_CLASSES];
static struct {uint32_t token,atom,proc,owner,instance,style,exstyle;int32_t x,y,w,h;unsigned wide,shown;uint32_t id,userdata;} w166_win[W166_WINDOWS];
static uint32_t w166_serial=1,w166_active,w166_focus;
static pthread_mutex_t w166_lock=PTHREAD_MUTEX_INITIALIZER;
static int w166_str(CPU*c,uint32_t a,uint32_t p,unsigned width,uint16_t*out){
 if(p<=0xffffu)return 0;
 for(unsigned i=0;i<W166_NAME;i++){uint64_t q=(uint64_t)p+i*width;if(q+width>UINT64_C(0x100000000))return 0;need(c,a,(uint32_t)q,width);uint32_t v=LD(MEM+q,width);out[i]=(uint16_t)v;if(!v){memset(out+i+1,0,(W166_NAME-i-1)*2);return 1;}}
 return 0;
}
static uint32_t w166_findclass(uint32_t name,const uint16_t*text,uint32_t inst){
 for(unsigned i=0;i<W166_CLASSES;i++)if(w166_class[i].atom&&(!inst||w166_class[i].instance==inst)&&((name<=0xffffu&&name==w166_class[i].atom)||(name>0xffffu&&!memcmp(text,w166_class[i].name,sizeof w166_class[i].name))))return i+1;
 return 0;
}
static unsigned w166_slot(uint32_t h){for(unsigned i=0;i<W166_WINDOWS;i++)if(w166_win[i].token==h&&h)return i+1;return 0;}
static uint32_t w166_callback(CPU*c,uint32_t a,uint32_t proc,uint32_t h,uint32_t msg,uint32_t wp,uint32_t lp){uint32_t v[]={h,msg,wp,lp};return b133_call(c,a,proc,v,4);}
static void w166_rect(uint32_t p,int32_t l,int32_t t,int32_t r,int32_t b){ST(MEM+p,(uint32_t)l,4);ST(MEM+p+4,(uint32_t)t,4);ST(MEM+p+8,(uint32_t)r,4);ST(MEM+p+12,(uint32_t)b,4);}
static int w166_add(int32_t x,int32_t y,int32_t*out){int64_t v=(int64_t)x+y;if(v<INT32_MIN||v>INT32_MAX)return 0;*out=(int32_t)v;return 1;}
/* Stage276: logical window captions, UTF-16 storage. No native surface. */
#define W276_CAP 4096u
static uint16_t w276_titles[W166_WINDOWS][W276_CAP];
static uint32_t w276_tokens[W166_WINDOWS];
static unsigned w276_read(uint32_t p,unsigned width,uint16_t *out,unsigned *err){
 if(!p){out[0]=0;return 0;}
 for(unsigned i=0;i<W276_CAP;i++){
  uint64_t q=(uint64_t)p+(uint64_t)i*width;
  if(q+width>UINT64_C(0x100000000)||q<0x10000u){*err=87;return 0;}
  unsigned v=LD(MEM+q,width);
  if(width==1&&v>127){*err=120;return 0;} /* ANSI non-ASCII conversion not connected. */
  out[i]=(uint16_t)v;if(!v)return i;
 }
 *err=122;return 0;
}
static void w276_initial(uint32_t h,uint32_t p,unsigned width){
 uint16_t tmp[W276_CAP];unsigned e=0,len=w276_read(p,width,tmp,&e);
 pthread_mutex_lock(&w166_lock);unsigned j=w166_slot(h);
 if(j){w276_tokens[j-1]=h;w276_titles[j-1][0]=0;if(!e)memcpy(w276_titles[j-1],tmp,(len+1)*2u);}
 pthread_mutex_unlock(&w166_lock);
}
static uint32_t w276_default(uint32_t h,uint32_t msg,uint32_t wp,uint32_t lp,unsigned width,unsigned *e){
 uint16_t tmp[W276_CAP];unsigned len=0;
 if(msg==0x000c){len=w276_read(lp,width,tmp,e);if(*e)return 0;}
 pthread_mutex_lock(&w166_lock);unsigned j=w166_slot(h);
 if(!j){pthread_mutex_unlock(&w166_lock);*e=1400;return 0;}
 unsigned i=j-1;
 if(w276_tokens[i]!=h){w276_tokens[i]=h;w276_titles[i][0]=0;}
 if(msg==0x000c){memcpy(w276_titles[i],tmp,(len+1)*2u);pthread_mutex_unlock(&w166_lock);return 1;}
 while(len<W276_CAP-1&&w276_titles[i][len])len++;
 memcpy(tmp,w276_titles[i],(len+1)*2u);pthread_mutex_unlock(&w166_lock);
 if(msg==0x000e)return len;
 if(!wp)return 0;
 unsigned n=len<wp-1?len:wp-1;
 if(lp<0x10000u||(uint64_t)lp+(uint64_t)(n+1)*width>UINT64_C(0x100000000)){*e=87;return 0;}
 if(width==1)for(unsigned k=0;k<n;k++)if(tmp[k]>127){*e=120;return 0;}
 for(unsigned k=0;k<n;k++)ST(MEM+lp+k*width,tmp[k],width);
 ST(MEM+lp+n*width,0,width);return n;
}
static uint32_t w276_api(CPU*c,uint32_t a,uint32_t h,uint32_t msg,uint32_t wp,uint32_t lp,unsigned width,unsigned *e){
 uint32_t proc=0,owner=0;unsigned enc=0;
 pthread_mutex_lock(&w166_lock);unsigned j=w166_slot(h);
 if(j){proc=w166_win[j-1].proc;owner=w166_win[j-1].owner;enc=w166_win[j-1].wide;}
 pthread_mutex_unlock(&w166_lock);
 if(!j){*e=1400;return 0;}
 if(owner!=(uint32_t)LD(c->r+272,4)){
  if(msg==0x000c){*e=120;return 0;}
  return w276_default(h,msg,wp,lp,width,e);
 }
 if(enc!=width){*e=120;return 0;} /* No cross-encoding message thunk. */
 if(!proc){*e=1400;return 0;}
 return w166_callback(c,a,proc,h,msg,wp,lp);
}

static int win166_api(CPU*c,uint32_t a,const char*s){
 if(!strncmp(s,"gdi32.dll!",10)){
  if(strcmp(s+10,"GetStockObject"))return 0;need(c,a,sp(c),8);uint32_t k=arg(c,0),r=0;
  /* Standard stock brushes, pens, fonts, palettes. Opaque logical tokens only. */
  if(k<=19&&k!=9)r=0xe6200000u+k;ret(c,r,1);return 1;
 }
 if(strncmp(s,"user32.dll!",11))return 0;const char*n=s+11;unsigned op=0,argc=0,wide=n[strlen(n)-1]=='W'?2:1;
#define W166_PAIR(x) (!strcmp(n,x "W")||!strcmp(n,x "A"))
 if(W166_PAIR("LoadIcon")||W166_PAIR("LoadCursor")){op=1;argc=2;}
 else if(W166_PAIR("RegisterClass")){op=2;argc=1;}
 else if(W166_PAIR("RegisterClassEx")){op=3;argc=1;}
 else if(W166_PAIR("CreateWindowEx")){op=4;argc=12;}
 else if(W166_PAIR("DefWindowProc")){op=5;argc=4;}
 else if(!strcmp(n,"GetClientRect")||!strcmp(n,"GetWindowRect")){op=6;argc=2;}
 else if(!strcmp(n,"AdjustWindowRect")){op=7;argc=3;}
 else if(!strcmp(n,"AdjustWindowRectEx")){op=7;argc=4;}
 else if(!strcmp(n,"IsWindow")||!strcmp(n,"IsWindowVisible")||!strcmp(n,"UpdateWindow")||!strcmp(n,"GetDesktopWindow")||!strcmp(n,"GetForegroundWindow")||!strcmp(n,"GetActiveWindow")||!strcmp(n,"GetFocus")){op=8;argc=(!strncmp(n,"Get",3)?0:1);}
 else if(!strcmp(n,"ShowWindow")){op=9;argc=2;}
 else if(W166_PAIR("GetWindowLong")){op=11;argc=2;}
 else if(W166_PAIR("SetWindowLong")){op=12;argc=3;}
 else if(W166_PAIR("SendMessage")){op=13;argc=4;}
 else if(!strcmp(n,"ClientToScreen")||!strcmp(n,"ScreenToClient")){op=15;argc=2;}
 else if(W166_PAIR("SetWindowText")){op=16;argc=2;}
 else if(W166_PAIR("GetWindowText")){op=17;argc=3;}
 else if(W166_PAIR("GetWindowTextLength")){op=18;argc=1;}
 else if(W166_PAIR("CallWindowProc")){op=19;argc=5;}
#undef W166_PAIR
 if(!op)return 0;need(c,a,sp(c),4+4*argc);uint32_t x=argc?arg(c,0):0,y=argc>1?arg(c,1):0,z=argc>2?arg(c,2):0,r=0,e=0,teb=(uint32_t)LD(c->r+272,4);
 uint16_t name[W166_NAME]={0};
 if(op==1){
  unsigned icon=!strncmp(n,"LoadIcon",8);unsigned type=icon?14:12;
  if(!x&&((icon&&(y==32512||y==32513||y==32514||y==32515||y==32516||y==32517||y==32518))||(!icon&&(y==32512||y==32513||y==32514||y==32515||y==32516||y==32640||y==32641||y==32642||y==32643||y==32644||y==32645||y==32646||y==32648||y==32649||y==32650||y==32651))))r=0xe6100000u+(icon?0x10000u:0)+y;
  else if(x==0x400000u){for(unsigned i=0;i<OL72_COUNT;i++){const ol72_entry *q=&ol72_entries[i];if(ol72_name(c,a,type,wide,q->type,q->tn,q->tl)&&ol72_name(c,a,y,wide,q->name,q->nn,q->nl)){r=0xe6300000u+i;break;}}if(!r)e=1814;}
  else e=x?6:1814;
 }else if(op==2||op==3){
  unsigned off=op==3?4:0;need(c,a,x,op==3?48:40);
  if(op==3&&LD(MEM+x,4)!=48)e=87;
  else {uint32_t proc=LD(MEM+x+off+4,4),inst=LD(MEM+x+off+16,4),np=LD(MEM+x+off+36,4);
   if(!proc||!w166_str(c,a,np,wide,name))e=87;
   else if(LD(MEM+x+off+8,4)||LD(MEM+x+off+12,4)){fprintf(stderr,"WIN166 class extra bytes unsupported\n");rt_trap(c,TRAP_UNSUPPORTED,a);}
   else {pthread_mutex_lock(&w166_lock);if(w166_findclass(np,name,inst))e=1410;else{unsigned i=0;while(i<W166_CLASSES&&w166_class[i].atom)i++;if(i==W166_CLASSES)e=8;else{w166_class[i].atom=0xc000u+i;w166_class[i].instance=inst;w166_class[i].proc=proc;w166_class[i].style=LD(MEM+x+off,4);w166_class[i].wide=wide;memcpy(w166_class[i].name,name,sizeof name);r=w166_class[i].atom;}}pthread_mutex_unlock(&w166_lock);}
  }
 }else if(op==4){
  uint32_t inst=arg(c,10),parent=arg(c,8),menu=arg(c,9),param=arg(c,11);uint32_t proc=0;unsigned i=0;
  int32_t gx=(int32_t)arg(c,4),gy=(int32_t)arg(c,5),gw=(int32_t)arg(c,6),gh=(int32_t)arg(c,7);uint32_t style=arg(c,3);
  if((uint32_t)gx==0x80000000u)gx=0;if((uint32_t)gy==0x80000000u)gy=0;if((uint32_t)gw==0x80000000u)gw=1280;if((uint32_t)gh==0x80000000u)gh=720;
  if(y>0xffffu&&!w166_str(c,a,y,wide,name))e=87;
  else if(parent||menu||(style&0x40000000u)||gw<0||gh<0){fprintf(stderr,"WIN166 unsupported child/menu window\n");rt_trap(c,TRAP_UNSUPPORTED,a);}
  else{pthread_mutex_lock(&w166_lock);unsigned k=w166_findclass(y,name,inst);if(!k)e=1407;else {while(i<W166_WINDOWS&&w166_win[i].token)i++;if(i==W166_WINDOWS||w166_serial>=0x10000)e=8;else {proc=w166_class[k-1].proc;r=W166_BASE+w166_serial++;w166_win[i].token=r;w166_win[i].proc=proc;w166_win[i].atom=w166_class[k-1].atom;w166_win[i].owner=teb;w166_win[i].instance=inst;w166_win[i].style=style;w166_win[i].exstyle=x;w166_win[i].x=gx;w166_win[i].y=gy;w166_win[i].w=gw;w166_win[i].h=gh;w166_win[i].wide=wide;w166_win[i].shown=!!(style&0x10000000u);w166_win[i].id=0;w166_win[i].userdata=0;}}pthread_mutex_unlock(&w166_lock);}
  if(r){
   w276_initial(r,z,wide);
   /* Stack-backed CREATESTRUCT32 above the nested callback's stack area. */
   uint32_t old=sp(c);if(old<0x10000u+128u)rt_trap(c,TRAP_UNSUPPORTED,a);uint32_t cs=old-64;need(c,a,cs,64);uint32_t saved=LD(MEM+old,4);
   uint32_t fields[]={param,inst,menu,parent,(uint32_t)gh,(uint32_t)gw,(uint32_t)gy,(uint32_t)gx,style,z,y,x};for(unsigned j=0;j<12;j++)ST(MEM+cs+4*j,fields[j],4);
   uint32_t fp=cs-4;need(c,a,fp,4);ST(MEM+fp,saved,4);ST(c->r+16,fp,4);
   uint32_t ok=w166_callback(c,a,proc,r,0x81,0,cs),created=UINT32_MAX;if(ok)created=w166_callback(c,a,proc,r,1,0,cs);
   if(ok&&created==UINT32_MAX)w166_callback(c,a,proc,r,2,0,0);
   if(!ok||created==UINT32_MAX)w166_callback(c,a,proc,r,0x82,0,0);
   ST(c->r+16,old,4);
   if(!ok||created==UINT32_MAX){pthread_mutex_lock(&w166_lock);memset(&w166_win[i],0,sizeof w166_win[i]);pthread_mutex_unlock(&w166_lock);r=0;e=1400;}
   else fprintf(stderr,"WIN166 LOGICAL WINDOW created handle=%08x size=%dx%d proc=%08x (headless)\n",r,gw,gh,proc);
  }
 }else if(op==5){
  /* Explicitly handled nonclient creation and inert desktop notifications only. */
  if(y==0x000c||y==0x000d||y==0x000e)r=w276_default(x,y,z,arg(c,3),wide,&e);
  else if(y==0x24){uint32_t p=arg(c,3);need(c,a,p,40);memset(MEM+p,0,40);ST(MEM+p+8,1280,4);ST(MEM+p+12,720,4);ST(MEM+p+24,1,4);ST(MEM+p+28,1,4);ST(MEM+p+32,1280,4);ST(MEM+p+36,720,4);}
  else if(y==0x81)r=1;else if(y==0x84)r=1;else if(y==0x21)r=1;
  else if(y==1||y==2||y==3||y==5||y==6||y==7||y==8||y==0x0f||y==0x14||y==0x18||y==0x20||y==0x24||y==0x82||y==0x83||y==0x85||y==0x86||y==0x46||y==0x47){if(y==0x86)r=1;else if(y==0x0f){
   /* Logical windows have no GDI update region or nonclient surface. The
    * explicitly posted WM_PAINT has already been removed by PeekMessage.
    * Do not erase other queued messages or claim a GPU presentation. */
   pthread_mutex_lock(&w166_lock);unsigned j=w166_slot(x);
   if(!j)e=1400;else if(w166_win[j-1].owner!=teb)e=5;
   pthread_mutex_unlock(&w166_lock);
   static unsigned paint286_calls;
   unsigned k=__atomic_add_fetch(&paint286_calls,1,__ATOMIC_RELAXED);
   if(k<=16||k%4096==0)fprintf(stderr,"PAINT286 default WM_PAINT hwnd=%08x update_region=empty result=0 error=%u backend=headless\n",x,e);
  }}
  else if(y==0x0215u){
   /* WM_CAPTURECHANGED: guest WndProc has already received notification.
      DefWindowProc has no further capture action. Do not acquire capture here. */
   r=0;
  }
  else if(y==0x0200u || y==0x0201u || y==0x0202u ||
           y==0x0204u || y==0x0205u || y==0x020au){
   /* The game WndProc has already had its opportunity to process the
    * client-area mouse message. No further default action is needed for
    * move or left button messages on this logical top-level window.
    * Keep cursor state and event delivery in the existing Input324 bridge. */
   pthread_mutex_lock(&w166_lock);
   unsigned j=w166_slot(x);
   if(!j)e=1400;
   pthread_mutex_unlock(&w166_lock);
   r=0;
   static unsigned mouse325_calls;
   unsigned k=__atomic_add_fetch(&mouse325_calls,1,__ATOMIC_RELAXED);
   if(k<=16 || k%4096==0)fprintf(stderr,"WIN325 default client mouse hwnd=%08x msg=%04x result=0 error=%u\n",x,y,e);
  }
  else{fprintf(stderr,"WIN166 unimplemented default message=%x\n",y);rt_trap(c,TRAP_UNSUPPORTED,a);}
 }else if(op==19){
  /* Call the supplied previous WNDPROC, not the current subclass. */
  uint32_t wp=arg(c,3),lp=arg(c,4);unsigned enc=0;
  pthread_mutex_lock(&w166_lock);unsigned j=w166_slot(y);if(j)enc=w166_win[j-1].wide;pthread_mutex_unlock(&w166_lock);
  fprintf(stderr,"WIN277 ENTER %s proc=%08x hwnd=%08x msg=%04x wp=%08x lp=%08x caller=%08x\n",n,x,y,z,wp,lp,(uint32_t)LD(MEM+sp(c),4));
  if(!j)e=1400;
  else if(!x)e=87;
  else if(enc!=wide){fprintf(stderr,"WIN277 unsupported cross-encoding callback\n");rt_trap(c,TRAP_UNSUPPORTED,a);}
  else {
   const char* imported=riptide_import_name(x);
   if(!rt_has_fn(x)&&!(imported&&!strcmp(imported,wide==2?"user32.dll!DefWindowProcW":"user32.dll!DefWindowProcA"))){
    fprintf(stderr,"WIN277 unresolved previous procedure=%08x\n",x);rt_trap(c,TRAP_NOFN,x);
   }
   r=w166_callback(c,a,x,y,z,wp,lp);
  }
  fprintf(stderr,"WIN277 RETURN %s proc=%08x msg=%04x result=%08x error=%u\n",n,x,z,r,e);
 }else if(op>=16&&op<=18){
  uint32_t msg=op==16?0x000c:op==17?0x000d:0x000e;
  r=w276_api(c,a,x,msg,op==17?z:0,op==16||op==17?y:0,wide,&e);
  fprintf(stderr,"WIN276 TITLE %s hwnd=%08x result=%u error=%u caller=%08x\n",n,x,r,e,(uint32_t)LD(MEM+sp(c),4));
 }else if(op==7){
  /* Headless surface has no frame/menu decorations. Rect unchanged. */
  need(c,a,x,16);if(z)e=120;else r=1;
 }else {
  unsigned cb=0;uint32_t proc=0,msg=0,wp=0,lp=0;
  if(op==6||op==15)need(c,a,y,op==6?16:8);
  pthread_mutex_lock(&w166_lock);unsigned j=w166_slot(x);unsigned i=j?j-1:0;
  if(op==8&&!argc){if(!strcmp(n,"GetDesktopWindow"))r=0xe60fffffu;else if(!strcmp(n,"GetFocus"))r=w166_focus;else r=w166_active;}
  else if(op==8&&!strcmp(n,"IsWindow"))r=j||x==0xe60fffffu;
  else if(op==8&&!strcmp(n,"IsWindowVisible"))r=j&&w166_win[i].shown;
  else if(op==6&&x==0xe60fffffu){w166_rect(y,0,0,1280,720);r=1;}
  else if(!j)e=1400;
  else if((op==9||op==10||op==12||op==13|| (op==8&&!strcmp(n,"UpdateWindow")))&&w166_win[i].owner!=teb)e=5;
  else if(op==6){int32_t l=0,t=0,rr,bb;if(!strcmp(n,"GetWindowRect")){l=w166_win[i].x;t=w166_win[i].y;}if(w166_add(l,w166_win[i].w,&rr)&&w166_add(t,w166_win[i].h,&bb)){w166_rect(y,l,t,rr,bb);r=1;}else e=87;}
  else if(op==8){/* No pending invalidation until a real surface is attached. */r=1;}
  else if(op==9){r=w166_win[i].shown;unsigned show=y!=0;w166_win[i].shown=show;if(r!=show){cb=1;proc=w166_win[i].proc;msg=0x18;wp=show;}if(show)w166_win[i].style|=0x10000000u;else w166_win[i].style&=~0x10000000u;}
  else if(op==11||op==12){uint32_t *p=NULL;switch((int32_t)y){case -4:p=&w166_win[i].proc;break;case -6:p=&w166_win[i].instance;break;case -12:p=&w166_win[i].id;break;case -16:p=&w166_win[i].style;break;case -20:p=&w166_win[i].exstyle;break;case -21:p=&w166_win[i].userdata;break;}if(!p)e=87;else {r=*p;if(op==12){if((int32_t)y==-4&&!z)e=87;else *p=z;}}}
  else if(op==13){cb=2;proc=w166_win[i].proc;msg=y;wp=z;lp=arg(c,3);}
  else if(op==15){int32_t dx=w166_win[i].x,dy=w166_win[i].y,xx,yy;int64_t tx=(int32_t)LD(MEM+y,4),ty=(int32_t)LD(MEM+y+4,4);if(!strcmp(n,"ScreenToClient")){tx-=dx;ty-=dy;}else {tx+=dx;ty+=dy;}if(tx<INT32_MIN||tx>INT32_MAX||ty<INT32_MIN||ty>INT32_MAX)e=87;else{xx=tx;yy=ty;ST(MEM+y,(uint32_t)xx,4);ST(MEM+y+4,(uint32_t)yy,4);r=1;}}
  pthread_mutex_unlock(&w166_lock);
  if(cb){uint32_t v=w166_callback(c,a,proc,x,msg,wp,lp);if(cb==2)r=v;}
 }
 if(e)px130_error(c,a,e);else if(op==11||op==12)px130_error(c,a,0);
 if(op!=6)fprintf(stderr,"WIN166 %s arg0=%08x result=%08x error=%u caller=%08x\n",n,x,r,e,(uint32_t)LD(MEM+sp(c),4));ret(c,r,argc);return 1;
}
