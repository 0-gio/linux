/*--------------------------------------------------------------------------------*\
 * Asynchrone Bearbeitung der Codecdaten
 * momentan nur Encoder implementiert
\*--------------------------------------------------------------------------------*/
#include <linux/autoconf.h>
#include <linux/version.h>
#include <linux/delay.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <linux/capi_codec.h>

/*--- #define THREAD_PROCESS_USE ---*/
/*--- #define CODEC_STATISTIK ---*/
/*--- #define CODEC_STATISTIK_SUM ---*/

#include "CodecWrapper.h"
#define DEB_ERR(args...)     printk(KERN_ERR args)
/*--- #define DEB_ERR(args...) ---*/
/*--- #define DEB_TRC(args...)     printk(KERN_ERR args) ---*/
#define DEB_TRC(args...)
/*--- #define ASSERT(exp) (void)( (exp) || (__printk("\nASSERT: %s %s %d\n", #exp, __FILE__, __LINE__), 0) ) ---*/
#define ASSERT(exp)

#define MAX_PIPESIZE         4
#define MAX_THREADLIST       16 

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _datachunk {
    unsigned char *data;
    size_t datalen;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _datapipe  {
    volatile short read_idx;
    volatile short write_idx;
    struct _datachunk datachunk[MAX_PIPESIZE];
};

#if defined(CODEC_STATISTIK) || defined(CODEC_STATISTIK_SUM)
/*--- nur UR8 ---*/
#define CLK_TO_USEC(a)    ((a) / 360 / 2)
#define TIME_DIFF(act, old) ((act) - (old))

struct _cyclestat {
    unsigned long cycles_sum;    
    unsigned long cycles_cnt;
    unsigned long cycles_max;
    unsigned long cycles_min;
};
#endif/*--- #if defined(CODEC_STATISTIK) ---*/

#if defined(THREAD_PROCESS_USE)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _threadentry {
    volatile void *context;
    struct task_struct *thread_pid;
    struct  completion on_exit;
    volatile short reset;
    volatile short init;
    unsigned int index;
};
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/

/*--------------------------------------------------------------------------------*\
 * da das Thread-starten/beenden nicht im Irq/Tasklet-Kontext erlaubt ist, wird hier ein
 * globaler Thread benoetigt, um diese zu starten/beenden
\*--------------------------------------------------------------------------------*/
struct _AsyncCoder_gpriv {
#if defined(THREAD_PROCESS_USE)
    struct task_struct *gthread_pid;
    struct  completion on_exit;
    wait_queue_head_t wait_queue;
    int Changes;
    struct _threadentry threadlist[MAX_THREADLIST];    
#else/*--- #if defined(THREAD_PROCESS_USE) ---*/
    unsigned int roundrobin;
    void *pCoder[MAX_THREADLIST];
#if defined(CODEC_STATISTIK_SUM)
    struct _cyclestat consumption;
    unsigned int display;
#endif/*--- #if defined(CODEC_STATISTIK_SUM) ---*/
#endif/*--- #else ---*//*--- #if defined(THREAD_PROCESS_USE) ---*/
} gAsyncCoder_priv;

/*--------------------------------------------------------------------------------*\
 * eine Instanz
\*--------------------------------------------------------------------------------*/
struct _AsyncCoder {
    struct SAudioEncoder *Encoder;
    struct _datapipe IncomingEncoder;
    struct _datapipe OutgoingEncoder;
    struct SAudioDecoder *Decoder;
    struct _datapipe IncomingDecoder;
    struct _datapipe OutgoingDecoder;
#if defined(THREAD_PROCESS_USE)
    wait_queue_head_t wait_queue;
    struct  _threadentry *threadentry;
    unsigned int Changes;
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
    unsigned int I_OVR;
    unsigned int Count;
#if defined(CODEC_STATISTIK)
    struct _cyclestat consumption;
    unsigned int display;
#endif/*--- #if defined(CODEC_STATISTIK) ---*/
};

#if defined(THREAD_PROCESS_USE)
static struct  _threadentry *async_startthread(void *context);
static void async_killthread(struct  _threadentry *threadtokill);
#endif

#if defined(CODEC_STATISTIK) || defined(CODEC_STATISTIK_SUM)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void stat_touch(unsigned long cycles, struct _cyclestat *pstat) {
    if(cycles > pstat->cycles_max) {
        pstat->cycles_max = cycles;
    }
    if(cycles < pstat->cycles_min) {
        pstat->cycles_min = cycles;
    }
    pstat->cycles_sum += cycles;
    pstat->cycles_cnt++;
    if(pstat->cycles_sum > (1 << 28)) {
        pstat->cycles_sum >>= 8;
        pstat->cycles_cnt >>= 8;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void stat_display(char *prefix, struct _cyclestat *pstat) {
    printk("%s:[%lu] avg: %lu us max %lu us min %lu us\n", prefix, pstat->cycles_cnt, CLK_TO_USEC(pstat->cycles_sum / (pstat->cycles_cnt|1)), CLK_TO_USEC(pstat->cycles_max), CLK_TO_USEC(pstat->cycles_min));
    pstat->cycles_sum = 0, pstat->cycles_cnt = 0, pstat->cycles_min = (unsigned long)-1, pstat->cycles_max = 0;
}
#endif/*--- #if defined(CODEC_STATISTIK) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned char pipe_inc_idx(unsigned char idx, unsigned char max_idx) {
    idx++;
    if(idx >= max_idx) {
        return 0;
    }
    return idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short pipe_free(struct _datapipe *pipe){
    register unsigned short read_idx, write_idx;
    read_idx  = pipe->read_idx;
    write_idx = pipe->write_idx;
    if(write_idx >= read_idx ){
        return MAX_PIPESIZE  - write_idx + read_idx - 1;
    }
    return read_idx - write_idx - 1;
}
/*--------------------------------------------------------------------------------*\
 * Codec-Data-Pipes
\*--------------------------------------------------------------------------------*/
static inline int pipe_full(struct _datapipe *pipe) {
    return pipe_inc_idx(pipe->write_idx, MAX_PIPESIZE) == pipe->read_idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int pipe_enqueue(struct _datapipe *pipe, char *data, unsigned int len, char *context __attribute__((unused))) {
    unsigned short write_idx, postwrite_idx;

    write_idx = pipe->write_idx;
    postwrite_idx = pipe_inc_idx(write_idx, MAX_PIPESIZE);
    if(postwrite_idx == pipe->read_idx) {
        /*--- DEB_ERR("pipe_enqueue (%s) %p error - queue overflow\n", context, pipe); ---*/
        return 1;
    }
    if(data) {
        ASSERT(write_idx < MAX_PIPESIZE);
        ASSERT(pipe->datachunk[write_idx].data);
        memcpy(pipe->datachunk[write_idx].data, data, len);
    }
    pipe->datachunk[write_idx].datalen = len;
    pipe->write_idx = postwrite_idx;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline struct _datachunk *pipe_peekwrite(struct _datapipe *pipe) {
    if(pipe_full(pipe)) {
        /*--- DEB_ERR("pipe_peekwrite %p error - queue overflow\n", pipe); ---*/
        return NULL;
    }
    return &pipe->datachunk[pipe->write_idx];
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline struct _datachunk *pipe_dequeue(struct _datapipe *pipe) {
    struct _datachunk *pdatachunk;
    unsigned short read_idx = pipe->read_idx;
    if(read_idx != pipe->write_idx) {
        pdatachunk = &pipe->datachunk[read_idx];
        pipe->read_idx = pipe_inc_idx(read_idx, MAX_PIPESIZE);
    } else {
        pdatachunk = NULL;
    }
    return pdatachunk;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline struct _datachunk *pipe_peek(struct _datapipe *pipe) {
    struct _datachunk *pdatachunk = NULL;
    unsigned short read_idx = pipe->read_idx;
    if(read_idx != pipe->write_idx) {
        pdatachunk = &pipe->datachunk[read_idx];
    }
    return pdatachunk;
}
/*--------------------------------------------------------------------------------*\
 * der eigentliche Encoder: liest aus der IncomingEncoder-Pipe die Daten und
 * reserviert sich Datenpointer aus dem OutgoingEncoder, dann kann der
 * Encoder aufgerufen werden
\*--------------------------------------------------------------------------------*/
static int do_encoder(struct _AsyncCoder *pcoder) {
    struct _datachunk *pdatachunkin, *pdatachunkout;
#if !defined(THREAD_PROCESS_USE)
    unsigned int sum = 0;
#endif/*--- #if !defined(THREAD_PROCESS_USE) ---*/
#if defined(CODEC_STATISTIK)
    unsigned long t;
#endif/*--- #if defined(CODEC_STATISTIK) ---*/

#if defined(THREAD_PROCESS_USE)
    if(wait_event_interruptible(pcoder->wait_queue, pcoder->Changes)){
        return 1;
    }
    pcoder->Changes = 0;
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
#if defined(CODEC_STATISTIK)
    t = get_cycles();
#endif/*--- #if defined(CODEC_STATISTIK) ---*/
    for(;;) {
        pdatachunkout = pipe_peekwrite(&pcoder->OutgoingEncoder);
        if(pdatachunkout == NULL) {
            /*--- OutgoingPipe full: wait ---*/
            break;
        }
#if defined(THREAD_PROCESS_USE)
        if(pipe_full(&pcoder->IncomingEncoder)) {
            /*--- ein x-msec-Block wegschmeissen (sind zu langsam im encoden !!) ---*/
            pcoder->I_OVR++;
            pipe_dequeue(&pcoder->IncomingEncoder);
        }
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
        pdatachunkin = pipe_peek(&pcoder->IncomingEncoder);
        if(pdatachunkin == NULL) {
            break;
        }
#if !defined(THREAD_PROCESS_USE)
        sum += pdatachunkin->datalen;
#endif/*--- #if !defined(THREAD_PROCESS_USE) ---*/
        pcoder->Count++;
        pcoder->Encoder->EncodeFrames(pcoder->Encoder, (__int16 *)pdatachunkin->data, pdatachunkin->datalen / sizeof(__int16),
                                                                  pdatachunkout->data, &pdatachunkout->datalen);
        ASSERT(pdatachunkout->datalen <= pcoder->Encoder->MaxOutputBytes);    
        /*--- DEB_ERR("<e(%p): %d %d>", pcoder, pdatachunkin->datalen, pdatachunkout->datalen); ---*/
        pipe_dequeue(&pcoder->IncomingEncoder); /*--- incoming-Daten verarbeitet ---*/
        pipe_enqueue(&pcoder->OutgoingEncoder, NULL, pdatachunkout->datalen, "et"); /*--- outgoing Daten zur Abholung bereit ---*/
#if !defined(THREAD_PROCESS_USE)
        if(sum >= pcoder->Encoder->MaxInputSample) {
#endif
#if defined(CODEC_STATISTIK)
            stat_touch(TIME_DIFF(get_cycles(), t), &pcoder->consumption);
            if(pcoder->display++ >= 1250) {
                stat_display((char *)pcoder->Encoder->name, &pcoder->consumption);
                pcoder->display = 0;
            }
#endif/*--- #if defined(CODEC_STATISTIK) ---*/
#if defined(THREAD_PROCESS_USE)
        if((pcoder->Count >= 1250) && pcoder->I_OVR) {
            DEB_ERR("[codecs]%s: cpu to slow i_ovr=%d sum=%d\n", __func__, pcoder->I_OVR, pcoder->Count);
            pcoder->Count = pcoder->I_OVR = 0;
        }
        schedule();
#else
            break;
        }
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * der eigentliche Decoder: liest aus der IncomingDecoder-Pipe die Daten und
 * reserviert sich Datenpointer aus dem OutgoingDecoder, dann kann der
 * Decoder aufgerufen werden
\*--------------------------------------------------------------------------------*/
static int do_decoder(struct _AsyncCoder *pcoder) {
    struct _datachunk *pdatachunkin, *pdatachunkout;
    size_t BytesIn, SamplesOut = 0;
#if !defined(THREAD_PROCESS_USE)
    unsigned int sum = 0;
#endif/*--- #if !defined(THREAD_PROCESS_USE) ---*/
#if defined(CODEC_STATISTIK)
    unsigned long t;
#endif/*--- #if defined(CODEC_STATISTIK) ---*/

#if defined(THREAD_PROCESS_USE)
    if(wait_event_interruptible(pcoder->wait_queue, pcoder->Changes)){
        return 0;
    }
    pcoder->Changes = 0;
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
#if defined(CODEC_STATISTIK)
        t = get_cycles();
#endif/*--- #if defined(CODEC_STATISTIK) ---*/
    for(;;) {
        pdatachunkout = pipe_peekwrite(&pcoder->OutgoingDecoder);
        if(pdatachunkout == NULL) {
            /*--- OutgoingPipe full: wait ---*/
            break;
        }
#if defined(THREAD_PROCESS_USE)
        if(pipe_full(&pcoder->IncomingDecoder)) {
            /*--- ein x-msec-Block wegschmeissen (sind zu langsam im decoden !!) ---*/
            pcoder->I_OVR++;
            pipe_dequeue(&pcoder->IncomingDecoder);
        }
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
        /*--- DEB_ERR("<%d>", pipe_free(&pcoder->IncomingDecoder)); ---*/
        pdatachunkin = pipe_peek(&pcoder->IncomingDecoder);
        if(pdatachunkin == NULL) {
            break;
        }
        pcoder->Count++;
        BytesIn    = pdatachunkin->datalen;
        SamplesOut = pcoder->Decoder->MaxOutputSample;
        /*--- DEB_ERR("!%d!", BytesIn); ---*/
        pcoder->Decoder->Decode(pcoder->Decoder, BytesIn ? pdatachunkin->data : NULL, &BytesIn, 
                                                 (__int16 *)pdatachunkout->data, &SamplesOut);
        pipe_dequeue(&pcoder->IncomingDecoder); /*--- incoming-Daten verarbeitet ---*/
        pdatachunkout->datalen = SamplesOut * sizeof(__int16);
        ASSERT(pdatachunkout->datalen <= pcoder->Decoder->MaxOutputBytes);    
        pipe_enqueue(&pcoder->OutgoingDecoder, NULL, pdatachunkout->datalen, "dt"); /*--- outgoing Daten zur Abholung bereit ---*/
#if !defined(THREAD_PROCESS_USE)
        sum += SamplesOut;
        if(sum >= pcoder->Decoder->MaxOutputSample) {
#endif/*--- #if !defined(THREAD_PROCESS_USE) ---*/
#if defined(CODEC_STATISTIK)
            stat_touch(TIME_DIFF(get_cycles(), t), &pcoder->consumption);
            if(pcoder->display++ >= 1250) {
                stat_display((char *)pcoder->Decoder->name , &pcoder->consumption);
                pcoder->display = 0;
            }
#endif/*--- #if defined(CODEC_STATISTIK) ---*/
#if defined(THREAD_PROCESS_USE)
        if(pcoder->Count >= 1250 && pcoder->I_OVR) {
            DEB_ERR("[codecs]%s: cpu to slow i_ovr=%d sum=%d\n", __func__, pcoder->I_OVR, pcoder->Count);
            pcoder->Count = pcoder->I_OVR = 0;
        }
        schedule();
#else/*--- #if !defined(THREAD_PROCESS_USE) ---*/
            break;
        }
#endif/*--- #else ---*//*--- #if !defined(THREAD_PROCESS_USE) ---*/
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void codec_exit(struct _AsyncCoder *pcoder) {
    if(pcoder->Encoder) {
        CodecWrapper_DeleteEncoder(pcoder->Encoder);
    } else {
        CodecWrapper_DeleteDecoder(pcoder->Decoder);
    }
    free(pcoder);
}
#if defined(THREAD_PROCESS_USE)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int do_codec_thread( void *_pcoder) {
    struct _AsyncCoder *pcoder = (struct _AsyncCoder *)_pcoder;
    struct  completion *pon_exit = &pcoder->threadentry->on_exit;
    char name[64];
    const char *pname;

    if(pcoder->Encoder) {
        pname = pcoder->Encoder->name ? pcoder->Encoder->name : "async_enc";
    } else {
        pname = pcoder->Decoder->name ? pcoder->Decoder->name : "async_dec";
    }
    snprintf(name, sizeof(name), "%d_%s", pcoder->threadentry->index, pname);
    DEB_TRC("[codecs]%s: %p %s\n", __func__, pcoder, name);
    daemonize(name);
    set_user_nice(current, -20);
    pcoder->threadentry->thread_pid = current;
    allow_signal(SIGTERM );
    if(pcoder->Encoder) {
        while(do_encoder(pcoder));
    } else {
        while(do_decoder(pcoder));
    }
    DEB_TRC("[codecs]%s: %p %s done\n", __func__, pcoder, name);
    pcoder->threadentry->thread_pid = NULL;
    codec_exit(pcoder);
    complete_and_exit(pon_exit, 0);
    return 0;
}
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
/*--------------------------------------------------------------------------------*\
 * eine Codec als neuen Thread starten
\*--------------------------------------------------------------------------------*/
static void *CodecInitAsync(void *Endecoder, int is_encoder) {
    struct _AsyncCoder *pcoder;
    unsigned char *tmp;
    unsigned int i, coderlen = sizeof(struct _AsyncCoder);

    ASSERT(Endecoder);

    if(is_encoder) {
        coderlen +=  (((struct SAudioEncoder *)Endecoder)->MaxInputSample * MAX_PIPESIZE * sizeof(__int16)) +
                     (((struct SAudioEncoder *)Endecoder)->MaxOutputBytes * MAX_PIPESIZE);
    } else {
        coderlen +=  (((struct SAudioDecoder *)Endecoder)->MaxInputBytes   * MAX_PIPESIZE) +
                     (((struct SAudioDecoder *)Endecoder)->MaxOutputSample * MAX_PIPESIZE * sizeof(__int16));
    }
    pcoder = malloc(coderlen);
    if(pcoder == NULL) {
        return pcoder;
    }
    DEB_TRC("%s %p coderlen = %d %s\n", __func__, pcoder, coderlen, is_encoder ? "encoder" : "decoder");
    memset(pcoder, 0, sizeof(struct _AsyncCoder));
    tmp = (unsigned char *)pcoder + sizeof(struct _AsyncCoder);

    if(is_encoder) {
        pcoder->Encoder   = (struct SAudioEncoder *)Endecoder;
        pcoder->Decoder   = NULL;
        for(i = 0; i < MAX_PIPESIZE; i++) {
            /*--- Encoder-Pipes initialisieren ---*/
            pcoder->IncomingEncoder.datachunk[i].data = tmp;
            tmp += pcoder->Encoder->MaxInputSample * sizeof(__int16);
            pcoder->OutgoingEncoder.datachunk[i].data = tmp;
            tmp += pcoder->Encoder->MaxOutputBytes;
        }
    } else {
        pcoder->Encoder   = NULL;
        pcoder->Decoder   = (struct SAudioDecoder *)Endecoder;
        /*--- Decoder-Pipes initialisieren ---*/
        for(i = 0; i < MAX_PIPESIZE; i++) {
            pcoder->IncomingDecoder.datachunk[i].data = tmp;
            DEB_TRC("%s %p [%d]IncomingDecoder: %p(%d)\n", __func__, pcoder, i, pcoder->IncomingDecoder.datachunk[i].data, pcoder->Decoder->MaxInputBytes);
            tmp += pcoder->Decoder->MaxInputBytes;
            pcoder->OutgoingDecoder.datachunk[i].data = tmp;
            DEB_TRC("%s %p [%d]OutgoingDecoder: %p(%d)\n", __func__, pcoder, i, pcoder->OutgoingDecoder.datachunk[i].data, pcoder->Decoder->MaxOutputSample * sizeof(__int16));
            tmp += pcoder->Decoder->MaxOutputSample * sizeof(__int16);
        }
    }
#if defined(THREAD_PROCESS_USE)
    init_waitqueue_head(&pcoder->wait_queue);
    /*--- Codec-Thread-Start triggern ---*/
    pcoder->threadentry = async_startthread(pcoder);
    DEB_TRC("%s %p done\n", __func__, pcoder);
    return pcoder;
#else/*--- #if defined(THREAD_PROCESS_USE) ---*/
    {
    struct _AsyncCoder_gpriv *gp = (struct _AsyncCoder_gpriv *)&gAsyncCoder_priv;
    for(i = 0; i < MAX_THREADLIST; i++) { 
        if(gp->pCoder[i] == NULL) {
            gp->pCoder[i] = pcoder;
            DEB_TRC("%s %p done\n", __func__, pcoder);
            return pcoder;
        }
    }
    DEB_ERR("%s no ressource avail %p\n", __func__, pcoder);
    codec_exit(pcoder);
    return NULL;
    }
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
}
/*--------------------------------------------------------------------------------*\
   MaxOutputBytes und MaxInputSample muessen gesetzt sein! 
\*--------------------------------------------------------------------------------*/
void *CodecInitAsyncEncoder(struct SAudioEncoder *Encoder) {
    return CodecInitAsync(Encoder, 1);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void CodecExitAsync(void *handle){
    struct _AsyncCoder *pcoder = (struct _AsyncCoder *)handle;
#if defined(THREAD_PROCESS_USE)
    async_killthread(pcoder->threadentry);  /*--- Codec-Thread-Kill triggern ---*/
#else/*--- #if defined(THREAD_PROCESS_USE) ---*/
    struct _AsyncCoder_gpriv *gp = (struct _AsyncCoder_gpriv *)&gAsyncCoder_priv;
    unsigned int i;
    for(i = 0; i < MAX_THREADLIST; i++) { 
        if(gp->pCoder[i] == pcoder) {
            gp->pCoder[i] = NULL;
            codec_exit(pcoder);
            DEB_TRC("%s %p done\n", __func__, pcoder);
            return;
        }
    }
    DEB_ERR("%s invalid %p\n", __func__, pcoder);
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void CodecExitAsyncEncoder(void *handle){
    CodecExitAsync(handle);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void CodecExitAsyncDecoder(void *handle){
    CodecExitAsync(handle);
}
/*--------------------------------------------------------------------------------*\
   MaxInputBytes und MaxOutputSample muessen gesetzt sein! 
\*--------------------------------------------------------------------------------*/
void *CodecInitAsyncDecoder(struct SAudioDecoder *Decoder) {
    return CodecInitAsync(Decoder, 0);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void CodecEncodeFramesAsync(void *AsyncHandle, __int16 *pData, size_t nSamplesIn, void *pDataOut, size_t *rBytesOut){
    struct _AsyncCoder *pcoder = (struct _AsyncCoder *)AsyncHandle;
    struct _datachunk *pdatachunkout;

    ASSERT(nSamplesIn <= pcoder->Encoder->MaxInputSample);    
    pipe_enqueue(&pcoder->IncomingEncoder, (unsigned char *)pData, nSamplesIn * sizeof(__int16), "es");
    pdatachunkout = pipe_dequeue(&pcoder->OutgoingEncoder);
    if(pdatachunkout) {
        memcpy(pDataOut, pdatachunkout->data, pdatachunkout->datalen);
        *rBytesOut = pdatachunkout->datalen;
    } else {
        *rBytesOut = 0;
    }
#if defined(THREAD_PROCESS_USE)
    pcoder->Changes = 1;
    wake_up_interruptible(&pcoder->wait_queue);
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void CodecDecodeAsync(void *AsyncHandle, const unsigned char *pData, size_t *rBytesIn, __int16 *pDataOut, size_t *rSamplesOut){
    struct _AsyncCoder *pcoder = (struct _AsyncCoder *)AsyncHandle;
    struct _datachunk *pdatachunkout;
    unsigned int maxlen;
    if(rBytesIn) {
        maxlen     = *rBytesIn > pcoder->Decoder->MaxInputBytes ? pcoder->Decoder->MaxInputBytes : *rBytesIn;
        *rBytesIn  = maxlen;
    } else {
        maxlen = 0;
    }
    pipe_enqueue(&pcoder->IncomingDecoder, (unsigned char *)pData, maxlen, "ds");
    pdatachunkout = pipe_dequeue(&pcoder->OutgoingDecoder);
    if(pdatachunkout) {
        memcpy(pDataOut, pdatachunkout->data, pdatachunkout->datalen);
        *rSamplesOut = pdatachunkout->datalen / sizeof(__int16);
    } else {
        *rSamplesOut = 0;
    }
    /*--- printk("[%s] In=%d Out=%d\n", __func__, rBytesIn ? *rBytesIn : 0, *rSamplesOut); ---*/
#if defined(THREAD_PROCESS_USE)
    pcoder->Changes = 1;
    wake_up_interruptible(&pcoder->wait_queue);
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
}
#if defined(THREAD_PROCESS_USE)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct  _threadentry *async_startthread(void *context) {
    struct _AsyncCoder_gpriv *gp = (struct _AsyncCoder_gpriv *)&gAsyncCoder_priv;
    unsigned long flags;
    int i;
    ASSERT(context);
    for(i = 0; i < MAX_THREADLIST; i++) {
        LOCAL_LOCK();
        if(gp->threadlist[i].context == NULL) {
            ASSERT(gp->threadlist[i].reset == 0);
            gp->threadlist[i].context = context;
            gp->threadlist[i].index   = i;
            gp->threadlist[i].init    = 1;
            LOCAL_UNLOCK();
            gp->Changes         = 1;
            wake_up_interruptible(&gp->wait_queue);
            return &gp->threadlist[i];
        }
        LOCAL_UNLOCK();
        ASSERT(i != MAX_THREADLIST);
    }
    return NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void async_killthread(struct  _threadentry *threadtokill) {
    struct _AsyncCoder_gpriv *gp = (struct _AsyncCoder_gpriv *)&gAsyncCoder_priv;
    if(threadtokill) {
        ASSERT(threadtokill->context);
        threadtokill->reset = 1;
        gp->Changes         = 1;
        wake_up_interruptible(&gp->wait_queue);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void manage_killthread(struct _AsyncCoder_gpriv *gp, unsigned int sync) {
    int i;
    for(i = 0; i < MAX_THREADLIST; i++) {
        if(gp->threadlist[i].reset && gp->threadlist[i].thread_pid) {
                gp->threadlist[i].reset = 0;
                DEB_TRC("[codecs]Kill Thread: %p(%p)\n", gp->threadlist[i].thread_pid, gp->threadlist[i].context);
                send_sig(SIGTERM, gp->threadlist[i].thread_pid, 1);
                gp->threadlist[i].thread_pid = NULL;
                if(sync) {
                    /*--- komplette Synchronsiation nur beim Treiberentladen notwendig ---*/
                    DEB_TRC("[codecs]Kill: wait for sync\n");
                    wait_for_completion(&gp->threadlist[i].on_exit);
                }
                gp->threadlist[i].context   = NULL;
        }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void manage_startthread(struct _AsyncCoder_gpriv *gp) {
    int i;
    for(i = 0; i < MAX_THREADLIST; i++) {
        if(gp->threadlist[i].context && (gp->threadlist[i].init)) {
            gp->threadlist[i].init    = 0;
            init_completion(&gp->threadlist[i].on_exit);
            kernel_thread(do_codec_thread, (void *)gp->threadlist[i].context, CLONE_SIGHAND);
        }
    }
}
/*--------------------------------------------------------------------------------*\
 * Manager fuer Codec-Threads
\*--------------------------------------------------------------------------------*/
static int do_global_thread(void *data) {
    struct _AsyncCoder_gpriv *gp = (struct _AsyncCoder_gpriv *)data;
    DEB_TRC("[codecs]%s\n", __func__);
    daemonize("glob_codecs");
    gp->gthread_pid = current;
    allow_signal(SIGTERM); 
    for(;;) {
        if(wait_event_interruptible(gp->wait_queue, gp->Changes)){
            break;
        }
        gp->Changes = 0;
        manage_killthread(gp, 0);
        manage_startthread(gp);
    }
    /*--- alle ausstehenden Coder-Threads synchron abraeumen ---*/
    manage_killthread(gp, 1);
    /*--- Strukturen jetzt entgueltig freigeben: ---*/
    DEB_TRC("[codecs]%s: done\n", __func__);
    gp->gthread_pid = NULL;
    complete_and_exit(&gp->on_exit, 0);
    return 0;
}
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
/*--------------------------------------------------------------------------------*\
 * setzt Thread auf, von dem die Codec-Threads gestartet werden 
\*--------------------------------------------------------------------------------*/
void AsyncCodecGlobalInit(void) {
    struct _AsyncCoder_gpriv *gp = &gAsyncCoder_priv;
    memset(gp, 0, sizeof(*gp));
#if defined(THREAD_PROCESS_USE)
    init_waitqueue_head(&gp->wait_queue);
    init_completion(&gp->on_exit);
    kernel_thread(do_global_thread, (void *) gp, CLONE_SIGHAND);
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void AsyncCodecGlobalExit(void) {
    struct _AsyncCoder_gpriv *gp = &gAsyncCoder_priv;
#if defined(THREAD_PROCESS_USE)
    if(gp->gthread_pid) {
        send_sig(SIGTERM, gp->gthread_pid, 1);
        gp->gthread_pid = NULL;
    }
    wait_for_completion(&gp->on_exit); /*--- warte globalThreads und alle Coder-Threads abgeraeumt ---*/
#else/*--- #if defined(THREAD_PROCESS_USE) ---*/
    unsigned int i;
    for(i = 0; i < MAX_THREADLIST; i++) { 
        if(gp->pCoder[i]) {
            codec_exit(gp->pCoder[i]);
            gp->pCoder[i] = NULL;
        }
    }
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void Codecs_PostProcess(enum _capicodec_id codec_id __attribute__((unused)), unsigned int param __attribute__((unused))){
#if !defined(THREAD_PROCESS_USE)
    struct _AsyncCoder_gpriv *gp = &gAsyncCoder_priv;
    unsigned int i;
#if defined(CODEC_STATISTIK_SUM)
     unsigned int t = get_cycles();
#endif/*--- #if defined(CODEC_STATISTIK_SUM) ---*/
    for(i = 0; i < MAX_THREADLIST; i++) {
        if(gp->pCoder[i]) {
            struct _AsyncCoder *pcoder = (struct _AsyncCoder *)gp->pCoder[i];
            if(pcoder->Encoder) {
                do_encoder(pcoder);
            } else {
                do_decoder(pcoder);
            }
        }
    }
#if defined(CODEC_STATISTIK_SUM)
    stat_touch(TIME_DIFF(get_cycles(), t), &gp->consumption);
    if(gp->display++ >= 1250) {
        stat_display("CODEC" , &gp->consumption);
        gp->display = 0;
    }
#endif/*--- #if defined(CODEC_STATISTIK_SUM) ---*/
#endif/*--- #if defined(THREAD_PROCESS_USE) ---*/
}
