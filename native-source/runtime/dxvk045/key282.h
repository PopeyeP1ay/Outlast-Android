#pragma once
/* Stage282: thread-local virtual keyboard state; no physical input producer.
 * Posted window messages are not hardware input. Async state remains neutral. */
static _Thread_local uint8_t key282_state[256];
static unsigned key282_calls;
static int key282_api(CPU*c,uint32_t a,const char*s){
 if(strncmp(s,"user32.dll!",11))return 0;
 const char*n=s+11;unsigned op;
 if(!strcmp(n,"GetKeyState"))op=1;
 else if(!strcmp(n,"GetAsyncKeyState"))op=2;
 else if(!strcmp(n,"GetKeyboardState"))op=3;
 else if(!strcmp(n,"SetKeyboardState"))op=4;
 else return 0;
 need(c,a,sp(c),8);uint32_t p=arg(c,0),r=0,e=0;
 if(op<=2){
  if(op==2 && p<256){unsigned k=atomic_fetch_and(&held350[p],128);r=((k&128)<<8)|(k&1);}
  if(op==2 && p==1){unsigned k=atomic_fetch_and(&held350[1],128);r=atomic_fetch_and(&touch327_async,0x8000u)|((k&128)<<8)|(k&1);}
  if(p<256&&op==1){uint8_t v=p==2?atomic_load(&held350[2]):(p==1||p==0x10||p==0xa0||p==0x11||p==0xa2)?(key282_state[p]|atomic_load(&held350[p])):key282_state[p];r=(v&0x80?0x8000u:0u)|(v&1u);}
  /* SHORT result: low 16 bits are significant. No async physical source. */
 }else if(!p)e=87;
 else{
  need(c,a,p,256);
  if(op==3)for(unsigned i=0;i<256;i++)ST(MEM+p+i,key282_state[i],1);
  else for(unsigned i=0;i<256;i++)key282_state[i]=(uint8_t)LD(MEM+p+i,1)&0x81u;
  r=1;
 }
 if(e)px130_error(c,a,e);
 unsigned k=__atomic_add_fetch(&key282_calls,1,__ATOMIC_RELAXED);
 if(e||k<=48||k%4096==0)fprintf(stderr,"KEY282 %s arg=%08x result=%08x error=%u backend=virtual caller=%08x\n",n,p,r,e,(uint32_t)LD(MEM+sp(c),4));
 ret(c,r,1);return 1;
}
