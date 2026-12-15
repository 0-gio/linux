#if defined(__KERNEL__) || defined(__DSP__) || defined(MAINTEST)
#include "pcmroute.h"
#include "pcmroute_intern.h"
#endif/*--- #if defined(__KERNEL__) || defined(__DSP__) ---*/
#if defined(PCMLINK)
#include "pcmlink_main.h"
#endif/*--- #if defined(PCMLINK) ---*/

#if defined NUM_EC_INSTANCES || defined WIN32

#include "config.h"
#include "ecdebug.h"
#include "echok.h"
#if defined(PCMROUTE_SUPPORT_EC)
	unsigned int 	gEcTimerCount;
#	define EC_PCMROUTEDBG(argv)
#endif	//defined(PCMROUTE_SUPPORT_EC)

#if !defined(PCM_LINK)
int ec_dbg;
int ec_mipsawk;
#endif/*--- #if (CONFIG_FBOX_UBIK2 != 4) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_ecinit(struct _pcmroute_eccancel *eccanceltab) {
    unsigned int ec_inst, i;
    //ec_inst = Get_NUM_EC_INSTANCES();
    ec_inst = EC_Init();
  //  for(i = 0; i < ec_inst; i++) {
		////EC_DBG(("EC_Init\n"));
  //      EC_Init( i );
  //  }
    for(i = 0; i < PCMROUTE_SUPPORT_EC; i++) {
        memset(eccanceltab, 0, sizeof(struct _pcmroute_eccancel));
        eccanceltab->slot      = 0xFF;
        eccanceltab->oldparam  = 0xFF;
    }
    gEcTimerCount = 0;
}
/*--------------------------------------------------------------------------------*\
 * EC-Canceler allozieren und reseten
 * Returnwert: Handle (!= 0)
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_ecalloc(struct _pcmroute_eccancel *eccanceltab, unsigned char slot, unsigned int rxtxCodecParam, unsigned short force_retrain) {
    struct _pcmroute_eccancel *saveeccanceltab = NULL;
    unsigned int i, Timer = 0, param;
    int idx = -1, Retrain = 0;
    param = (rxtxCodecParam & SLOT_QUANT) ? 1 : (rxtxCodecParam & SLOT_POTS) ? 3 :
#if defined(PCMROUTE_SUPPORT_16KHZ)
         ((rxtxCodecParam & SLOT_PARAM_CODEC_MASK) ==  SLOT_LIN16) ? 4 :
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
        5;
    EC_PCMROUTEDBG(("pcmroute_ecalloc: slot=%d:%d\n", slot, param));
    for(i = 0; i < PCMROUTE_SUPPORT_EC; i++) {
        if(eccanceltab->used == 0) {
            if(param == eccanceltab->oldparam) {
                idx = i;
                saveeccanceltab = eccanceltab;
                if((param >= 4) && (eccanceltab->slot != slot)) {
                    EC_PCMROUTEDBG(("pcmroute_ecalloc: slics %x(%d)\n", slot, idx));
                    /*--- wenn analog und anderer Slot: Retrain  ---*/
                    Retrain = 1;
                }  else {
                    EC_PCMROUTEDBG(("pcmroute_ecalloc: no retrain %x(%d)\n", slot, idx));
                    Retrain = 0;
                    break;
                }
            } else if((idx == -1) || (Timer > eccanceltab->TimerCount)) {
                Timer = eccanceltab->TimerCount;
                Retrain = 1;
                idx     = i;
                saveeccanceltab = eccanceltab;
                EC_PCMROUTEDBG(("pcmroute_ecalloc: take first %x(%d)\n", slot, idx));
            }
        } else if(eccanceltab->slot == slot) {
            Retrain = 0;
            idx = i;
            saveeccanceltab = eccanceltab;
            EC_PCMROUTEDBG(("pcmroute_ecalloc: re-use slot %x(%d)\n", slot, idx));
            break;
        }
        eccanceltab++;
    }
    if(saveeccanceltab == (void *)0) {
        EC_DBG(("pcmroute_ecalloc: slot %d failed\n", slot));
        return 0;
    }
    saveeccanceltab->used         = 1;
    saveeccanceltab->slot         = slot;
    saveeccanceltab->bkanal       = idx;
    saveeccanceltab->CodecParam   = -1;
    saveeccanceltab->oldparam     = param;
    saveeccanceltab->retrain     |= Retrain | force_retrain; /*--- verodert - da evtl. nie in den Reset-Context gekommen ---*/
    saveeccanceltab->TimerCount   = gEcTimerCount++;
    EC_PCMROUTEDBG(("pcmroute_ecalloc: slot:%d(%d) param=%d retrain=%d done\n", slot, idx, param, Retrain));
    return idx + 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_ecfree(struct _pcmroute_eccancel *eccancel) {
    assert(eccancel);
    eccancel->used = 0;
    EC_PCMROUTEDBG(("pcmroute_ecfree: slot:%d(%d)\n", eccancel->slot, eccancel->bkanal));
}


/*--------------------------------------------------------------------------------*\
 * Daten zum Telefon werden nur gesammelt
\*--------------------------------------------------------------------------------*/
void pcmroute_ectx(struct _pcmroute_eccancel *peccancel, uint32 rxtxCodecParam, unsigned char *txbuf, unsigned short txlen){

	unsigned short	bKanal	= 0;
	unsigned short	slot	= 0;

    if(rxtxCodecParam != peccancel->CodecParam) {
        unsigned int param, delay;
        param  = (rxtxCodecParam & SLOT_QUANT) ? 0x2 : 0;
        param |= (rxtxCodecParam & SLOT_POTS)  ? 0x1 : 0;
        if((rxtxCodecParam & SLOT_PARAM_CODEC_MASK) ==  SLOT_LIN) {
            delay = (param & 0x2) ? ISDN_DELAY : ANALOG_DELAY;
#if defined(PCMROUTE_SUPPORT_16KHZ)
        } else if((rxtxCodecParam & SLOT_PARAM_CODEC_MASK) ==  SLOT_LIN16) {
            delay = ANALOG_DELAY_16KHZ;
            param = 0;
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
        } else {
            EC_DBG(("pcmroute_ectx: no support for pcm\n"));
            return;
        }
        //EC_PCMROUTEDBG(("pcmroute_ectx: slot=%d(%d) reset %d delay=%d, param=%d\n", peccancel->slot, peccancel->bKanal, peccancel->retrain, delay, param));
        EC_PCMROUTEDBG(("pcmroute_ectx: slot=%d(%d) reset %d delay=%d, param=%d\n", slot, peccancel->bKanal, peccancel->retrain, delay, param));
		slot 	= (unsigned short)peccancel->slot;
        EC_AsyncReset(peccancel->bkanal, slot, peccancel->retrain, delay, param);
        peccancel->CodecParam = rxtxCodecParam;
        peccancel->retrain    = 0;
#if !defined(NDEBUG)
        peccancel->EcTxCount = 0, peccancel->EcRxCount = 0;
#endif/*--- #if !defined(NDEBUG) ---*/
    }
#if !defined(NDEBUG)
    peccancel->EcTxCount++;
#endif/*--- #endif ---*//*--- #if !defined(NDEBUG) ---*/
	bKanal 	= (unsigned short)peccancel->bkanal;
	slot 	= (unsigned short)peccancel->slot;

    EC_TxToAnalogEx(bKanal,
					//slot,
                    (tSample *)txbuf,
#if defined(PCMROUTE_SUPPORT_16KHZ)
                    ((rxtxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN16) ? (tSample *) txbuf + 1 : (tSample *)0,
                    ((rxtxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN16) ? 2 : 1,
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                    (tSample *)0, 1,
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                    txlen / sizeof(short));
}
/*--------------------------------------------------------------------------------*\
 * rxbuf kann auch NULL sein -> dann EC reseten (mit naechsten pcmroute_ectx()) !
\*--------------------------------------------------------------------------------*/
void pcmroute_ecrx(struct _pcmroute_eccancel *peccancel, uint32 rxtxCodecParam, unsigned char **rxbuf, unsigned short rxlen){
	//const unsigned char slot	= peccancel->slot;
    unsigned char *dstbuf =  (unsigned char *)peccancel->dstbuf;
	//EC_DBG(("pcmroute_ecrx\n"));
    if(*rxbuf == NULL) {
        peccancel->CodecParam = (uint32)-1;   /*--- resete EC (mit naechsten pcmroute_ectx) ---*/
    }
    if(peccancel->CodecParam == (uint32)-1) {
        /*--- keine Adaption ohne vorheriges EC-Tx ---*/
        return;
    }
#if !defined(NDEBUG)
    {
    int test = peccancel->EcTxCount - ++peccancel->EcRxCount;
    if(test > 1 || test < -1) EC_DBG(("ERROR: <rx:%d tx:%d>", peccancel->EcRxCount, peccancel->EcTxCount));
    peccancel->EcRxCount = peccancel->EcTxCount = 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
#if defined(PCMLINK)
    if(peccancel->CodecParam & SLOT_POTS) {pcmlink_socket_writedoublebuffer(0, (short *)*rxbuf, rxlen / sizeof(short), 0);}
#endif/*--- #if defined(PCMLINK) ---*/
    EC_RxFromAnalogEx(peccancel->bkanal,
					  //slot,
                      (tSample *)*rxbuf,
#if defined(PCMROUTE_SUPPORT_16KHZ)
                      ((rxtxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN16) ? (tSample *)*rxbuf + 1 : (tSample *)0,
                      ((rxtxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN16) ? 2 : 1,
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                      (tSample *)0, 1,
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                      (tSample *)dstbuf,
#if defined(PCMROUTE_SUPPORT_16KHZ)
                      ((rxtxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN16) ? (tSample *)dstbuf + 1 : (tSample *)0,
                      ((rxtxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN16) ? 2 : 1,
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                      (tSample *)0, 1,
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                       rxlen / sizeof(short));
    *rxbuf = dstbuf;
#if defined(PCMLINK)
    if(peccancel->CodecParam & SLOT_POTS) {pcmlink_socket_writedoublebuffer(0, (short *)*rxbuf, rxlen / sizeof(short), 1);}
#endif/*--- #if defined(PCMLINK) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_ecviolation(struct _pcmroute_eccancel *peccancel, unsigned int violation){
    EC_Violation(peccancel->bkanal, violation); 
    /*--- printk("%s: bkanal=%d %d\n", __func__, peccancel->bkanal, violation); ---*/
}
#include "ecdebug.h"
#endif /* #ifdef NUM_EC_INSTANCES */
#if defined(ECHO_TEST)
#include <stdlib.h>

#define FIFO_SMPSIZE 64
FILE *fo, *fa;
short srcbuf[FIFO_SMPSIZE * 2 + 1];
int loop = 0;            /*--- in sample ---*/
int delay = 64;          /*--- in sample ---*/
int attenuation = 50;    /*--- in percent ---*/
int noise  = 0;          /*--- in percent ---*/
struct _mpipe delaypipe;
struct _mpipe txpipe;

extern int pcmlink_sampleload(void *ref, char *file, unsigned int smp_blksize, unsigned int *fp_startpos, unsigned int type, int (*sample_parsed)(void *ref, short *buf, unsigned smp_cnt));

struct _mpipe {
    signed short *buf;
    unsigned short read_idx;
    unsigned short write_idx;
    unsigned short size;       /*--- size in short! ---*/
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void mpipe_init(struct _mpipe *pipe, unsigned short pipelen, signed short *pipeaddr) {
    pipe->read_idx  = 0;
    pipe->write_idx = 0;
    pipe->buf       = pipeaddr;
    pipe->size      = pipelen;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short mpipe_inc_idx(unsigned short idx, unsigned short max_idx) {
    if(++idx >= max_idx) {
        return 0;
    }
    return idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short mpipe_enqueue(struct _mpipe *pipe, signed short *buf, unsigned short len) {
    register unsigned short write_idx, postwrite_idx, i;

    write_idx = pipe->write_idx;
    for(i = 0; i < len; i++) {
        postwrite_idx = mpipe_inc_idx(write_idx, pipe->size);
        pipe->buf[write_idx] = *buf++;
        write_idx            = postwrite_idx;
    }
    pipe->write_idx = write_idx;
    return i;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short mpipe_enqueue_el(struct _mpipe *pipe, unsigned short val) {
    register unsigned short write_idx, postwrite_idx;

    write_idx = pipe->write_idx;
    postwrite_idx = mpipe_inc_idx(write_idx, pipe->size);
    if(postwrite_idx == pipe->read_idx) {
        return 1;
    }
    pipe->buf[write_idx] = val;
    pipe->write_idx = postwrite_idx;
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Fuellstand der Pipe
\*--------------------------------------------------------------------------------*/
static inline unsigned short mpipe_fill(struct _mpipe *pipe){
    register unsigned short read_idx, write_idx;
    read_idx  = pipe->read_idx;
    write_idx = pipe->write_idx;
    if(write_idx >= read_idx ){
        return write_idx - read_idx;
    }
    return pipe->size - read_idx + write_idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short mpipe_dequeue(struct _mpipe *pipe, signed short *buf, unsigned short demand_len) {
    register unsigned short actlen, i;
    register unsigned short read_idx;
    read_idx  = pipe->read_idx;

    actlen = mpipe_fill(pipe);
    if(actlen < demand_len) {
        return 0;
    }
    for(i = 0; i < demand_len; i++) {
        if(buf) *buf++ = pipe->buf[read_idx];
        read_idx = mpipe_inc_idx(read_idx, pipe->size);
    }
    pipe->read_idx = read_idx;
    return demand_len;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int sample_parsed(void *ref, short *buf, unsigned smp_cnt){
    int i, pp;
    short destbuf[FIFO_SMPSIZE];
    short tmpbuf[FIFO_SMPSIZE];

	EC_DBG(( "sample_parsed\n" ));

    for(i = 0; i < smp_cnt; i++) {
        short val;
        if(mpipe_enqueue_el(&txpipe, buf[i])) {
            printf("error: txpipe full r=%d w=%d size %d smp_cnt %d\n", txpipe.read_idx, txpipe.write_idx, txpipe.size, smp_cnt);
        }
        if(noise) {
            pp = rand();
            pp -= RAND_MAX / 2;
            pp  = (int)((double)pp / (double)RAND_MAX * 32367.0 * (double) noise / 100.0);
        } else {
            pp = 0;
        }
        val = (short)(((long)buf[i] * attenuation) / 100) + pp;
        if(mpipe_enqueue_el(&delaypipe, val)) {
            printf("error: delaypipe full r=%d w=%d size %d smp_cnt %d\n", delaypipe.read_idx, delaypipe.write_idx, delaypipe.size, smp_cnt);
        }
    }
    if(mpipe_dequeue(&txpipe, tmpbuf, FIFO_SMPSIZE)) {
        EC_TxToAnalogEx(0, /*-1,*/ tmpbuf, NULL, 1, FIFO_SMPSIZE);
        if(mpipe_dequeue(&delaypipe, tmpbuf, FIFO_SMPSIZE)) {
            EC_RxFromAnalogEx( 0, tmpbuf, NULL, 1, destbuf, NULL, 1, FIFO_SMPSIZE);
            if(fa) fwrite(tmpbuf, sizeof(short), FIFO_SMPSIZE, fa);
            if(fo) fwrite(destbuf, sizeof(short), FIFO_SMPSIZE, fo);
        }
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
gcc -Wall -DECHOC=1 -DNUM_EC_INSTANCES -ggdb -DECHO_TEST -DPCMLINK_DUMP -Dprintk=printf echok.c intecho.c fft.c pcmlink_file.c -o echok
\*--------------------------------------------------------------------------------*/
int main(int argc, char **argv) {
    char *infile  = "sample.pcm";
    char *outfile = "outsample.pcm";
    short * delaybuf;
    int type = 0;           /*--- infile-type 0 : ---*/
    int i = 1, cnt = 0, delaycnt;
    argc--;
    while(argc--) {
        if(argv[i][0] == '-' && argv[i][1] && argv[i][2] == 0 && argc) {
            switch(argv[i][1]) {
                case 'i': infile  = argv[i+1]; break;
                case 'o': outfile = argv[i+1]; break;
                case 'd': sscanf(argv[i+1], "%d", &delay); break;
                case 'a': sscanf(argv[i+1], "%d", &attenuation); break;
                case 't': sscanf(argv[i+1], "%d", &type); break;
                case 'l': sscanf(argv[i+1], "%d", &loop); break;
                case 'n': sscanf(argv[i+1], "%d", &noise); break;
                default:
                    printf("unknown option on cmdline '%s'\n use %s -i infile -o outfile -d <delay> -a <attenuation> (%%) -t <type> (0: bin, 1 txt) -l <loop> -n <noise-amp>", argv[i], argv[0]);
                    return -1;
            }
        } else {
            printf("unknown option on cmdline '%s'\n use %s -i infile -o outfile -d <delay> -a <attenuation> (%%) -t <type> (0: bin, 1 txt)", argv[i], argv[0]);
            return -1;
        }
        i    += 2;
        argc--;
    }
    fo = fopen(outfile, "wb");
    fa = fopen("sample_reflect.pcm", "wb");
    delaycnt =  (delay + FIFO_SMPSIZE * 2 + 1);
    /*--- if(delay >= (0x10000 - FIFO_SMPSIZE - 1)) delay = 0; ---*/
    delaybuf = malloc(delaycnt * sizeof(short));
    if(delaybuf == NULL) exit(-1);

    memset(delaybuf, 0, delaycnt * sizeof(short));
    mpipe_init(&delaypipe, delaycnt, delaybuf);
    mpipe_init(&txpipe, sizeof(srcbuf) / sizeof(short), srcbuf);
    delaypipe.write_idx = delay;

    EC_AsyncReset( 0, codecChannelSim, 1, 0+20, 0);
    do{
        cnt += pcmlink_sampleload(NULL, infile, FIFO_SMPSIZE, NULL, type, sample_parsed);
    }while(--loop > 0);
    if(fo)fclose(fo);
    if(fa)fclose(fa);
    printf("sample readed %d (delay=%d)\n", cnt, delay);
    return 0;
}
#endif/*--- #if defined(ECHO_TEST) ---*/
