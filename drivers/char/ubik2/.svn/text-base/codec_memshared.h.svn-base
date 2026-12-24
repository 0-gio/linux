/*--------------------------------------------------------------------------------*\
 * Shared-Memory DSP <-> MIPS fuer die Codecs
\*--------------------------------------------------------------------------------*/
#ifndef __codec_memshared__
#define __codec_memshared__

#define CODEC_VERSION        1
#define CODEC_CODEC_10MSEC       (10)
#define CODEC_SAMPLE_10MSEC      (80)
#define CODEC_CODECBUFSIZE       (CODEC_CODEC_10MSEC * 3 + 1)
#define CODEC_SAMPLEBUFSIZE      (CODEC_SAMPLE_10MSEC * 3 + 1)

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _codecpipe {
    volatile unsigned short read_idx;
    volatile unsigned short write_idx;
    unsigned char buf[CODEC_CODECBUFSIZE];
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _samplepipe {
    volatile unsigned short read_idx;
    volatile unsigned short write_idx;
    short smp[CODEC_SAMPLEBUFSIZE];
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _encoderpipe {
    struct _samplepipe in;
    struct _codecpipe  out;
    unsigned int AudioState;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _decoderpipe {
    struct _codecpipe in;
    struct _samplepipe out;
    unsigned int AudioState;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _codec_memshared {
    unsigned int signature;
    unsigned int supported_encodermask;
    unsigned int supported_decodermask;
#if MAX_ENCODER > 0 
    struct _encoderpipe encpipe[MAX_ENCODER]; 
#endif/*--- #if MAX_ENCODER > 0  ---*/
#if MAX_DECODER > 0 
    struct _decoderpipe decpipe[MAX_DECODER]; 
#endif/*--- #if MAX_DECODER > 0  ---*/
};

#ifndef min
#define min(a,b) ((a) > (b) ? (b) : (a))
#endif/*--- #ifndef min ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short pipe_inc_idx(unsigned short idx, unsigned short max_idx) {
    if(++idx >= max_idx) {
        return 0;
    }
    return idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void pipe_codecflush(struct _codecpipe *pipe) {
    pipe->read_idx = pipe->write_idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void pipe_sampleflush(struct _samplepipe *pipe) {
    pipe->read_idx = pipe->write_idx;
}
/*--------------------------------------------------------------------------------*\
 * ret: kopierte Anzahl Bytes
\*--------------------------------------------------------------------------------*/
static inline unsigned short pipe_codecenqueue(struct _codecpipe *pipe, unsigned char *buf, unsigned short len) {
    register unsigned short write_idx, postwrite_idx, i, read_idx;

    write_idx = pipe->write_idx;
    read_idx  = pipe->read_idx;
    for(i = 0; i < len; i++) {
        postwrite_idx = pipe_inc_idx(write_idx, CODEC_CODECBUFSIZE);
        if(postwrite_idx == read_idx) {
            /*--- DEB_ERR("pipe_enqueue (%s) %p error - queue overflow\n", context, pipe); ---*/
            pipe->write_idx = write_idx;
            return i;
        }
        pipe->buf[write_idx] = *buf++;
        write_idx            = postwrite_idx;
    }
    pipe->write_idx = write_idx;
    return i;
}
/*--------------------------------------------------------------------------------*\
 * ret: kopierte Anzahl Samples
\*--------------------------------------------------------------------------------*/
static inline unsigned short pipe_sampleenqueue(struct _samplepipe *pipe, short *smp, unsigned short smp_cnt) {
    register unsigned short write_idx, postwrite_idx, i, read_idx;

    write_idx = pipe->write_idx;
    read_idx  = pipe->read_idx;
    for(i = 0; i < smp_cnt; i++) {
        postwrite_idx = pipe_inc_idx(write_idx, CODEC_SAMPLEBUFSIZE);
        if(postwrite_idx == read_idx) {
            pipe->write_idx = write_idx;
            return i;
        }
        pipe->smp[write_idx] = *smp++;
        write_idx            = postwrite_idx;
    }
    pipe->write_idx = write_idx;
    return i;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short pipe_codecfill(struct _codecpipe *pipe){
    register unsigned short read_idx, write_idx;
    read_idx  = pipe->read_idx;
    write_idx = pipe->write_idx;
    if(write_idx >= read_idx ){
        return write_idx - read_idx;
    }
    return CODEC_CODECBUFSIZE - read_idx + write_idx;
}
/*--------------------------------------------------------------------------------*\
 * nur wenn soviel Byte wie angegeben
 * 0: kein Byte kopiert
\*--------------------------------------------------------------------------------*/
static inline unsigned short pipe_codecdequeue(struct _codecpipe *pipe, unsigned char *buf, unsigned short demand_len) {
    register unsigned short actlen, i;
    register unsigned short read_idx;
    read_idx  = pipe->read_idx;

    actlen = pipe_codecfill(pipe);
    if(actlen < demand_len) {
        return 0;
    }
    for(i = 0; i < demand_len; i++) {
        *buf++ = pipe->buf[read_idx];
        read_idx = pipe_inc_idx(read_idx, CODEC_CODECBUFSIZE);
    }
    pipe->read_idx = read_idx;
    return demand_len;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short pipe_samplefree(struct _samplepipe *pipe){
    register unsigned short read_idx, write_idx;
    read_idx  = pipe->read_idx;
    write_idx = pipe->write_idx;
    if(write_idx >= read_idx ){
        return CODEC_SAMPLEBUFSIZE  - write_idx + read_idx - 1;
    }
    return read_idx - write_idx - 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short pipe_samplefill(struct _samplepipe *pipe){
    register unsigned short read_idx, write_idx;
    read_idx  = pipe->read_idx;
    write_idx = pipe->write_idx;
    if(write_idx >= read_idx ){
        return write_idx - read_idx;
    }
    return CODEC_SAMPLEBUFSIZE - read_idx + write_idx;
}
/*--------------------------------------------------------------------------------*\
 * nur wenn soviel Samples wie wie angegeben enthalten
 * demand: nur wenn soviel Sample auch vorhanden sind
 * 0: keine Sample kopiert
\*--------------------------------------------------------------------------------*/
static inline unsigned short pipe_sampledequeue(struct _samplepipe *pipe, short *smp, unsigned short smpcnt, unsigned int demand) {
    register unsigned short actsmp, i;
    register unsigned short read_idx;
    read_idx  = pipe->read_idx;

    actsmp = pipe_samplefill(pipe);
    if(demand && (actsmp < smpcnt)) {
        return 0;
    }
    smpcnt = min(smpcnt, actsmp);
    for(i = 0; i < smpcnt; i++) {
        *smp++ = pipe->smp[read_idx];
        read_idx = pipe_inc_idx(read_idx, CODEC_SAMPLEBUFSIZE);
    }
    pipe->read_idx = read_idx;
    return smpcnt;
}
#define CODEC_SIGNATURE()  ((MAX_ENCODER << 24) | (MAX_DECODER << 19) | ((CODEC_SAMPLEBUFSIZE + CODEC_CODECBUFSIZE) << 8)| CODEC_VERSION) 
#endif/*--- #ifndef __codec_memshared__ ---*/
