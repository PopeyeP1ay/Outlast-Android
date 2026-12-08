/* Audio callbacks are synchronous. Each producer owns its request until the
 * guest returns, so the mixer cannot consume another buffer ahead of its end
 * notification. No lock is held across guest code or a native audio call. */

/* Measure complete worker wait + guest execution, separately for refill and DSP.
 * Keep synchronous notification ordering, stack checks, guards and error paths. */
static uint64_t xa039_now(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))return UINT64_MAX;return (uint64_t)t.tv_sec*1000000u+t.tv_nsec/1000u;}
static void xa039_timing(uint32_t fn,uint64_t wait,uint64_t run){
 static struct {uint64_t wait_max,run_max,total_max,sum;unsigned n,late;} s[2];
 int k=fn==0x10d8600?0:fn==0xf4e420?1:-1;if(k<0)return;
 uint64_t total=wait+run;
 if(wait>s[k].wait_max)s[k].wait_max=wait;
 if(run>s[k].run_max)s[k].run_max=run;
 if(total>s[k].total_max)s[k].total_max=total;
 s[k].sum+=total;s[k].late+=total>10000;
 if(++s[k].n==256){fprintf(stderr,"AUDIO039 timing fn=%08x n=256 avg_us=%llu max_us=%llu wait_max_us=%llu run_max_us=%llu over10ms=%u\n",fn,(unsigned long long)(s[k].sum/256),(unsigned long long)s[k].total_max,(unsigned long long)s[k].wait_max,(unsigned long long)s[k].run_max,s[k].late);memset(&s[k],0,sizeof s[k]);}
}

struct xa038_call {
    uint64_t queued_us;
    struct xa038_call *next;
    uint32_t fn, words[6], result;
    unsigned argc;
    int done, rc;
};
static struct xa038_call *xa038_first, **xa038_tail = &xa038_first;
static pthread_cond_t xa045_work_cv=PTHREAD_COND_INITIALIZER;
static pthread_cond_t xa045_done_cv=PTHREAD_COND_INITIALIZER;
static _Thread_local CPU *xa038_active;
static _Atomic unsigned xa038_completed, xa038_ends;

static void xa038_frame(CPU *c, uint32_t p, const struct xa038_call *job) {
    ST(MEM+p,0xfedf0000u,4);
    for (unsigned i=0;i<job->argc;i++) ST(MEM+p+4+i*4,job->words[i],4);
    ST(c->r+16,p,4);
}

static int xa038_call(uint32_t fn, const uint32_t *args, unsigned argc, uint32_t *result) {
    struct xa038_call job={.fn=fn,.argc=argc};
    if (argc>6) return TRAP_UNSUPPORTED;
    memcpy(job.words,args,argc*4);
    CPU *c=xa038_active;
    if (c) {
        uint32_t old=sp(c);
        if (old<0x10080) rt_trap(c,TRAP_UNSUPPORTED,fn);
        uint32_t p=((old-64)&~15u)+12;
        need(c,fn,p,4+argc*4);
        uint8_t saved[sizeof c->r];
        memcpy(saved,c->r,sizeof saved);
        xa038_frame(c,p,&job);
        rt_call(c,fn);
        if (sp(c)!=p+4+4*argc) rt_trap(c,TRAP_UNSUPPORTED,fn);
        job.result=LD(c->r,4);
        memcpy(c->r,saved,sizeof saved);
    } else {
        pthread_mutex_lock(&xa036_mu);
        if (!xa036_started || xa036_fault || rt_workers_stopping()) {
            pthread_mutex_unlock(&xa036_mu);
            return TRAP_CANCELLED;
        }
        job.queued_us=xa039_now();
        *xa038_tail=&job;
        xa038_tail=&job.next;
        pthread_cond_signal(&xa045_work_cv);
        while (!job.done) pthread_cond_wait(&xa045_done_cv,&xa036_mu);
        pthread_mutex_unlock(&xa036_mu);
    }
    if (result) *result=job.result;
    return job.rc;
}

static void xa036_enqueue(struct xa036_cb *b,unsigned slot,unsigned argc,uint32_t x,uint32_t y) {
    pthread_mutex_lock(&xa036_mu);
    if (!b->live || xa036_fault || rt_workers_stopping()) {
        pthread_mutex_unlock(&xa036_mu);
        return;
    }
    uint32_t fn=b->fn[slot], words[]={b->guest,x,y};
    /* These two original GOG methods consist solely of the indicated RET. */
    if ((fn==0x1144680 && argc==0) || (fn==0x642c30 && argc==1)) {
        pthread_mutex_unlock(&xa036_mu);
        return;
    }
    b->inflight++;
    pthread_mutex_unlock(&xa036_mu);
    int rc=xa038_call(fn,words,argc+1,NULL);
    if (!rc && fn==0x10d86d0) {
        unsigned n=1+atomic_fetch_add(&xa038_ends,1);
        if (n==1 || !(n%512)) fprintf(stderr,"AUDIO038 buffer_end count=%u context=%08x\n",n,x);
    }
    pthread_mutex_lock(&xa036_mu);
    b->inflight--;
    pthread_cond_broadcast(&xa036_cv);
    pthread_mutex_unlock(&xa036_mu);
}

static void *xa036_worker(void *unused) {
    (void)unused;
    rt_worker_begin();
    ol62_self=&xa036_thread;
    uint32_t tid=syscall(SYS_gettid);
    xa036_thread.id=tid;
    ST(MEM+xa036_thread.teb+0x24,tid,4);
    /* Best effort only. Never claim success if Android denies the priority. */
    errno=0;int pr=setpriority(PRIO_PROCESS,0,-4),pe=errno;
    errno=0;int nice_now=getpriority(PRIO_PROCESS,0);int ne=errno;
    fprintf(stderr,"AUDIO039 worker_priority tid=%u set_rc=%d errno=%d actual_nice=%d get_errno=%d\n",tid,pr,pe,nice_now,ne);
    pthread_mutex_lock(&xa036_mu);
    while (!xa036_fault && !rt_workers_stopping()) {
        struct xa038_call *job=xa038_first;
        if (!job) {
            struct timespec until;
            clock_gettime(CLOCK_REALTIME,&until);
            until.tv_nsec+=50000000;
            if (until.tv_nsec>=1000000000) { until.tv_sec++; until.tv_nsec-=1000000000; }
            pthread_cond_timedwait(&xa045_work_cv,&xa036_mu,&until);
            continue;
        }
        xa038_first=job->next;
        if (!xa038_first) xa038_tail=&xa038_first;
        pthread_mutex_unlock(&xa036_mu);
        CPU c={0};
        uint32_t p=((xa036_thread.stack+xa036_thread.size-64)&~15u)+12;
        ST(c.r+272,xa036_thread.teb,4);
        xa038_frame(&c,p,job);
        xa038_active=&c;
        /* Fresh, finite fuel per mixer request. Only DSP work scales with
         * frames; neither rendering nor later callbacks renew this guard. */
        int64_t budget=1000000;
        if (job->fn==0xf4e420 && job->argc==6)
            budget+=512LL*(uint32_t)LD(MEM+job->words[2]+8,4);
        uint64_t begin039=xa039_now();
        int rc=rt_run_entry(&c,job->fn,budget);
        uint64_t end039=xa039_now();
        if(job->queued_us==UINT64_MAX || begin039==UINT64_MAX || end039==UINT64_MAX ||
           begin039<job->queued_us || end039<begin039){
            static unsigned invalid044;
            unsigned n=++invalid044;
            if(n==1 || !(n%256))fprintf(stderr,"AUDIO044 invalid_clock count=%u fn=%08x queued=%llu begin=%llu end=%llu\n",n,job->fn,(unsigned long long)job->queued_us,(unsigned long long)begin039,(unsigned long long)end039);
        }else xa039_timing(job->fn,begin039-job->queued_us,end039-begin039);
        xa038_active=NULL;
        uint32_t trap=rc?rt_trap_addr():job->fn;
        if (!rc && sp(&c)!=p+4+4*job->argc) rc=TRAP_UNSUPPORTED;
        if (rc && rc!=TRAP_CANCELLED) {
            fprintf(stderr,"AUDIO038 callback_trap fn=%08x rc=%d pc=%08x esp=%08x\n",job->fn,rc,trap,sp(&c));
            rt_worker_failure(rc,trap);
        }
        if (!rc) atomic_fetch_add(&xa038_completed,1);
        pthread_mutex_lock(&xa036_mu);
        job->rc=rc;
        job->result=LD(c.r,4);
        job->done=1;
        if (rc) xa036_fault=1;
        pthread_cond_broadcast(&xa045_done_cv);
    }
    for (struct xa038_call *j=xa038_first;j;j=j->next) { j->rc=TRAP_CANCELLED; j->done=1; }
    xa038_first=NULL;
    xa038_tail=&xa038_first;
    xa036_fault=1;
    pthread_cond_broadcast(&xa045_done_cv);
    pthread_cond_broadcast(&xa036_cv);
    pthread_mutex_unlock(&xa036_mu);
    mutex287_abandon(xa036_thread.teb);
    mq278_forget(xa036_thread.teb,tid);
    ol62_tls_remove(xa036_thread.teb);
    ol62_dispose(&xa036_thread);
    pthread_mutex_lock(&ol61_mu);
    ol62_active--;
    pthread_cond_broadcast(&ol61_cv);
    pthread_mutex_unlock(&ol61_mu);
    return NULL;
}
