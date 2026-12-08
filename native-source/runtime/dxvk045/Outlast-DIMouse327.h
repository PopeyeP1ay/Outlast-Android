/* Buffered relative mouse for the original 16-byte c_dfDIMouse format. */
typedef struct { uint32_t offset,data,time,sequence; } MouseRecord327;
typedef struct MouseDevice327 {
    struct MouseDevice327 *next;
    uint32_t object,head,count,capacity,overflow;
    uint32_t delta[3];
    MouseRecord327 *ring;
} MouseDevice327;
static MouseDevice327 *mouse327_devices;
static uint32_t mouse327_sequence,mouse327_button;

static MouseDevice327 *mouse327_find(uint32_t o) {
    for(MouseDevice327 *m=mouse327_devices;m;m=m->next)if(m->object==o)return m;
    return NULL;
}
static void mouse327_drop(uint32_t o) {
    MouseDevice327 **link=&mouse327_devices;
    while(*link){
        MouseDevice327 *m=*link;
        if(m->object==o){*link=m->next;free(m->ring);free(m);return;}
        link=&m->next;
    }
}
static uint32_t mouse327_format(uint32_t o,uint32_t size,uint32_t count,uint32_t arr) {
    if(size!=16 || count!=7)return DI274_NOTIMPL;
    for(unsigned j=0;j<count;j++){
        uint32_t guid=DI274_G(arr+16*j,0),off=DI274_G(arr+16*j,1),type=DI274_G(arr+16*j,2);
        if(j<3){
            static const uint8_t axis[16]={0xe0,2,0x6d,0xa3,0xf3,0xc9,0xcf,0x11,0xbf,0xc7,0x44,0x45,0x53,0x54,0,0};
            if(off!=4*j || (type&3)==0 || !di274_ptr(guid,16) ||
               MEM[guid]!=axis[0]+j || memcmp(MEM+guid+1,axis+1,15))return DI274_NOTIMPL;
        }else if(off!=9+j || !(type&12) || guid)return DI274_NOTIMPL;
    }
    if(!mouse327_find(o)){
        MouseDevice327 *m=calloc(1,sizeof(*m));
        if(!m)return DI274_NOMEM;
        m->object=o;m->next=mouse327_devices;mouse327_devices=m;
    }
    return 0;
}
static uint32_t mouse327_acquire(uint32_t o){
    MouseDevice327 *m=mouse327_find(o);
    if(!m)return DI274_INVALID;
    uint32_t cap=DI274_G(o,7);
    if(cap!=m->capacity){
        MouseRecord327 *r=cap?calloc(cap,sizeof(*r)):NULL;
        if(cap&&!r)return DI274_NOMEM;
        free(m->ring);m->ring=r;m->capacity=cap;
    }
    m->head=m->count=m->overflow=m->delta[0]=m->delta[1]=m->delta[2]=0;
    return 0;
}
static void mouse327_push(MouseDevice327 *m,uint32_t offset,uint32_t value,uint32_t ms){
    if(!m->capacity)return;
    if(m->count==m->capacity){m->head=(m->head+1)%m->capacity;m->count--;m->overflow=1;}
    m->ring[(m->head+m->count++)%m->capacity]=(MouseRecord327){offset,value,ms,++mouse327_sequence};
}
static void mouse327_touch(unsigned phase,int dx,int dy,uint32_t ms){
    pthread_mutex_lock(&di274_lock);
    if(phase!=1)mouse327_button=phase==0?128:0;
    for(MouseDevice327 *m=mouse327_devices;m;m=m->next){
        if(!DI274_G(m->object,5))continue;
        if(dx){m->delta[0]+=(uint32_t)dx;mouse327_push(m,0,(uint32_t)dx,ms);}
        if(dy){m->delta[1]+=(uint32_t)dy;mouse327_push(m,4,(uint32_t)dy,ms);}
        if(phase!=1)mouse327_push(m,12,mouse327_button,ms);
        uint32_t evt=DI274_G(m->object,8);
        if(evt && (dx||dy||phase!=1)){
            pthread_mutex_lock(&ol61_mu);
            unsigned j=evt-OL61_BASE;
            if(j<OL61_MAX && ol61_handle[j].slot && (ol61_handle[j].access&OL61_MODIFY)){
                unsigned k=ol61_handle[j].slot-1;
                if(!ol61_obj[k].mutex){ol61_obj[k].signal=1;pthread_cond_broadcast(&ol61_cv);}
            }
            pthread_mutex_unlock(&ol61_mu);
        }
    }
    pthread_mutex_unlock(&di274_lock);
}
/* Use the acquired DirectInput device, preserving signed relative wheel data. */
static unsigned mouse042_wheel(int delta,uint32_t ms){
    unsigned delivered=0;
    pthread_mutex_lock(&di274_lock);
    for(MouseDevice327 *m=mouse327_devices;m;m=m->next){
        if(!DI274_G(m->object,5))continue;
        m->delta[2]+=(uint32_t)delta;
        mouse327_push(m,8,(uint32_t)delta,ms);
        delivered++;
        uint32_t evt=DI274_G(m->object,8);
        if(evt){
            pthread_mutex_lock(&ol61_mu);
            unsigned j=evt-OL61_BASE;
            if(j<OL61_MAX && ol61_handle[j].slot && (ol61_handle[j].access&OL61_MODIFY)){
                unsigned k=ol61_handle[j].slot-1;
                if(!ol61_obj[k].mutex){ol61_obj[k].signal=1;pthread_cond_broadcast(&ol61_cv);}
            }
            pthread_mutex_unlock(&ol61_mu);
        }
    }
    pthread_mutex_unlock(&di274_lock);
    return delivered;
}
static uint32_t mouse327_state(uint32_t o,uint32_t p){
    MouseDevice327 *m=mouse327_find(o);
    if(!m)return DI274_INVALID;
    ST(MEM+p,m->delta[0],4);ST(MEM+p+4,m->delta[1],4);ST(MEM+p+8,m->delta[2],4);ST(MEM+p+12,mouse327_button,1);
    m->delta[0]=m->delta[1]=m->delta[2]=0;return 0;
}
static uint32_t mouse327_read(uint32_t o,uint32_t stride,uint32_t out,uint32_t count_ptr,uint32_t peek){
    MouseDevice327 *m=mouse327_find(o);
    if(!m)return DI274_INVALID;
    uint32_t want=(uint32_t)LD(MEM+count_ptr,4),n=want<m->count?want:m->count;
    if(out && (n>UINT32_MAX/stride || (n && !di274_ptr(out,n*stride))))return DI274_POINTER;
    uint32_t hr=m->overflow?1:0;
    for(unsigned j=0;out && j<n;j++){
        MouseRecord327 r=m->ring[(m->head+j)%m->capacity];
        uint32_t p=out+j*stride;
        ST(MEM+p,r.offset,4);ST(MEM+p+4,r.data,4);ST(MEM+p+8,r.time,4);ST(MEM+p+12,r.sequence,4);
        if(stride==20)ST(MEM+p+16,UINT32_MAX,4);
    }
    ST(MEM+count_ptr,n,4);
    if(!peek){if(m->capacity)m->head=(m->head+n)%m->capacity;m->count-=n;m->overflow=0;}
    return hr;
}
