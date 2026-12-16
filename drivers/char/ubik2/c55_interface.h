/*--------------------------------------------------------------------------------*\
 * Achtung! Diese Datei muss ebenfalls im pcmlink-Treiber verwendet werden!
 * mittlerweile nicht nur fuer C55 sondern auch VPE-Loesung (Lantiq)
\*--------------------------------------------------------------------------------*/
#ifndef C55_INTERFACE_H
#define C55_INTERFACE_H

#ifndef __TMS320C55X__
#define ENDIAN_SWAP     0
#endif/*--- #ifdef __TMS320C55X__ ---*/

#include "fpga_memshared.h"
#ifndef NULL
#define NULL    (void*)0
#endif

#if !defined(__KERNEL__)
#define C55VPE_VOICE_SYSTEM
#endif/*--- #if defined(__KERNEL__) ---*/

/*--------------------------------------------------------------------------------*\
 * Definition of all MesssageIds from and to the C55.
\*--------------------------------------------------------------------------------*/
typedef enum messageID {
    C55_Uninit                  =   0x0,
    C55_Initialized             =   0x1,
    C55_DEBUGMESSAGE            =   0x2,
    C55_MCSPCOMPLETE_TRIGGER    =   0x3,
    C55_UK0SAMPLE               =   0x4,                
    C55_TESTSAMPLE              =   0x5,
    C55_MCSPRXTEST_TRIGGER      =   0x6,
    C55_MCSPTXTEST_TRIGGER      =   0x7,
    C55_MCSPECSTAT_TRIGGER      =   0x8,
    MIPS_MCSPTRIGGER            = 0x100,
    MIPS_UK0TEST                = 0x101,
    MIPS_TESTSAMPLE             = 0x102,
    MIPS_SUSPEND                = 0x103,
    MIPS_RESUME                 = 0x104,
    MIPS_ZERBERUS_ON            = 0x105,
    MIPS_ZERBERUS_OFF           = 0x106,
    MIPS_NO_MESSAGE             = 0x7FFF
} eMessageID;

/*--------------------------------------------------------------------------------*\
 * Headertype definition of a C55 message.
\*--------------------------------------------------------------------------------*/
typedef struct messageHeader {
    unsigned short id;
    unsigned short length;       //!< length of the message in shorts, including the header.
} sMessageHeader;

/*--------------------------------------------------------------------------------*\
 * Achtung! short-Werte im Bigendian-Mode!
\*--------------------------------------------------------------------------------*/
struct _c55pipe {
    unsigned short *c55_buf;
    unsigned short *mips_buf;
#if ENDIAN_SWAP == 1
    volatile unsigned short read_idx;
    volatile unsigned short write_idx;
#else /*--- #if ENDIAN_SWAP == 1 ---*/
    volatile unsigned short write_idx;
    volatile unsigned short read_idx;
#endif/*--- #else ---*/ /*--- #if ENDIAN_SWAP == 1 ---*/
#if ENDIAN_SWAP == 1
    unsigned short size;       /*--- size in short! ---*/
    unsigned short dummy;       /*--- size in short! ---*/
#else/*--- #if ENDIAN_SWAP == 1 ---*/
    unsigned short dummy;       /*--- size in short! ---*/
    unsigned short size;       /*--- size in short! ---*/
#endif/*--- #else ---*/ /*--- #if ENDIAN_SWAP == 1 ---*/
};
/* Interface between C55 and Mips. Hold the pointer of strutures, to comunicate.  */
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
typedef struct mipsInterface {
    unsigned long    magicword;
    struct _c55pipe *pDebugBox;           //!< Pointer to debug box in c55 memoryspace.
#ifdef C55VPE_VOICE_SYSTEM
    struct _c55pipe *ptoMipsMesgBox;     //!< Pointer to message box ( to MIPS ) in c55 memoryspace.
    struct _c55pipe *pfromMipsMesgBox;   //!< Pointer to message box ( to C55x ) in c55 memoryspace.
#else/*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
    struct _c55pipe *pRecvMesgBox; 
    struct _c55pipe *pSendMesgBox;   //!< Pointer to message box ( to C55x ) in c55 memoryspace.
#endif/*--- #else ---*//*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
    struct _pcmlink_dsp_mips *pFPGASharedMem;
} sMipsInterface;

#define C55_MAGICWORD       (0x12051972UL ^ (sizeof(sMipsInterface) / sizeof(short)))
#define C55_PIPEVALID(pipe) ((pipe)->dummy  == 0x1205)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned short c55pipe_inc_idx(unsigned short idx, unsigned short max_idx) {
    if(++idx >= max_idx) {
        return 0;
    }
    return idx;
}
/*--------------------------------------------------------------------------------*\
 * pipelen: in shorts !
 * pipeaddr: auf MIPS-Seite der Adressoffset! wenn NULL dann gleiche Adresse (VPE)
\*--------------------------------------------------------------------------------*/
static inline void c55pipe_init(struct _c55pipe *pipe, unsigned short pipelen, unsigned short *pipeaddr) {
#ifdef C55VPE_VOICE_SYSTEM
    pipe->read_idx  = 0;
    pipe->write_idx = 0;
    pipe->c55_buf   = pipeaddr;
    pipe->size      = pipelen;
    pipe->dummy     = 0x1205;
#else/*--- #ifdef  C55VPE_VOICE_SYSTEM ---*/
    if(pipeaddr == NULL) {
        pipe->mips_buf = pipe->c55_buf;
    } else {
        pipe->mips_buf = (unsigned short *)(((unsigned long)pipe->c55_buf << 1) + (unsigned long)pipeaddr);
    }
    pipelen  = pipelen;
#endif/*--- #else ---*//*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
}
/*--------------------------------------------------------------------------------*\
 * len: in shorts!
 * Achtung ! Overflowschutz muss vorher gemacht werden
 * Bigendian-Swap wird im C55 gemacht
\*--------------------------------------------------------------------------------*/
static inline unsigned short c55pipe_enqueue(struct _c55pipe *pipe, unsigned short *buf, unsigned short len) {
    register unsigned short write_idx, postwrite_idx, i;

    write_idx = pipe->write_idx;
    for(i = 0; i < len; i++) {
        postwrite_idx = c55pipe_inc_idx(write_idx, pipe->size);
#ifdef C55VPE_VOICE_SYSTEM
        pipe->c55_buf[ENDIAN_SWAP ^ write_idx] = *buf++;
#else/*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
        pipe->mips_buf[write_idx] = *buf++;
#endif/*--- #else ---*//*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
        write_idx            = postwrite_idx;
    }
    pipe->write_idx = write_idx;
    return i;
}
/*--------------------------------------------------------------------------------*\
 * Bigendian-Swap wird im C55 gemacht
 * return: 0 ok sonst kein Platz
\*--------------------------------------------------------------------------------*/
static inline unsigned short c55pipe_enqueue_el(struct _c55pipe *pipe, unsigned short val) {
    register unsigned short write_idx, postwrite_idx;

    write_idx = pipe->write_idx;
    postwrite_idx = c55pipe_inc_idx(write_idx, pipe->size);
    if(postwrite_idx == pipe->read_idx) {
        return 1;
    }
#ifdef C55VPE_VOICE_SYSTEM
    pipe->c55_buf[ENDIAN_SWAP ^ write_idx] = val;
#else/*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
    pipe->mips_buf[write_idx] = val;
#endif/*--- #else ---*//*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
    pipe->write_idx = postwrite_idx;
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Fuellstand der Pipe
\*--------------------------------------------------------------------------------*/
static inline unsigned short c55pipe_fill(struct _c55pipe *pipe){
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
static inline unsigned short c55pipe_free(struct _c55pipe *pipe){
    register unsigned short read_idx, write_idx;
    read_idx  = pipe->read_idx;
    write_idx = pipe->write_idx;
    if(write_idx >= read_idx ){
        return pipe->size  - write_idx + read_idx - 1;
    }
    return read_idx - write_idx - 1;
}
/*--------------------------------------------------------------------------------*\
 * nur wenn soviel Elemente wie angegeben
 * buf: NULL flush 
 * 0: kein Element kopiert
 * demand: in shorts !
 * Bigendian-Swap wird im C55 gemacht
\*--------------------------------------------------------------------------------*/
static inline unsigned short c55pipe_dequeue(struct _c55pipe *pipe, unsigned short *buf, unsigned short demand_len) {
    register unsigned short actlen, i;
    register unsigned short read_idx;
    read_idx  = pipe->read_idx;

    actlen = c55pipe_fill(pipe);
    if(actlen < demand_len) {
        return 0;
    }
    for(i = 0; i < demand_len; i++) {
#ifdef C55VPE_VOICE_SYSTEM
        if(buf) *buf++ = pipe->c55_buf[ENDIAN_SWAP ^ read_idx];
#else/*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
        if(buf) *buf++ = pipe->mips_buf[read_idx];
#endif/*--- #else ---*//*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
        read_idx = c55pipe_inc_idx(read_idx, pipe->size);
    }
    pipe->read_idx = read_idx;
    return demand_len;
}
/*--------------------------------------------------------------------------------*\
 * buf: NULL flush 
 * 0: kein Element kopiert
 * Bigendian-Swap wird im C55 gemacht
\*--------------------------------------------------------------------------------*/
static inline unsigned short c55pipe_dequeue_el(struct _c55pipe *pipe, unsigned short *el) {
    register unsigned short read_idx;
    read_idx = pipe->read_idx;

    if(read_idx != pipe->write_idx){
#ifdef C55VPE_VOICE_SYSTEM
        *el = pipe->c55_buf[ENDIAN_SWAP ^ read_idx];
#else/*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
        *el = pipe->mips_buf[read_idx];
#endif/*--- #else ---*//*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
        read_idx = c55pipe_inc_idx(read_idx, pipe->size);
        pipe->read_idx = read_idx;
        return 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Bigendian-Swap wird im C55 gemacht
\*--------------------------------------------------------------------------------*/
static inline unsigned short c55pipe_peek(struct _c55pipe *pipe, unsigned short *buf, unsigned short demand_len) {
    register unsigned short actlen, i;
    register unsigned short read_idx;
    read_idx  = pipe->read_idx;

    actlen = c55pipe_fill(pipe);
    if(actlen < demand_len) {
        return 0;
    }
    for(i = 0; i < demand_len; i++) {
#ifdef C55VPE_VOICE_SYSTEM
        *buf++ = pipe->c55_buf[ENDIAN_SWAP ^ read_idx];
#else/*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
        *buf++ = pipe->mips_buf[read_idx];
#endif/*--- #else ---*//*--- #ifdef C55VPE_VOICE_SYSTEM ---*/
        read_idx = c55pipe_inc_idx(read_idx, pipe->size);
    }
    return demand_len;
}

#define GETADDR(addr)         ((unsigned short *)((unsigned long)(addr) ^ ENDIAN_SWAP))
#define GETADDR_SIGNED(addr)  ((  signed short *)((unsigned long)(addr) ^ ENDIAN_SWAP))
#define C55HOST_CACHELINE_SIZE     (16 * sizeof(short))
#define C55HOST_CACHELINE_MASK     (C55HOST_CACHELINE_SIZE - 1)
/*--- Sendeseitig gibt es ein Word-Swap bei Atheros ?!? ---*/
#define GETADDR_ATH_TX(addr)  ((unsigned short *)((unsigned long)(addr) ^ 0))
/*--- Pointer auf 32 Byte-Adressen alignen (historisch UR8: 16 Byte Cachelines, aber ARM/Ar9: 32 Byte !!) ---*/
#define ALIGN_16(a) (((unsigned long)(a) + C55HOST_CACHELINE_MASK) & ~C55HOST_CACHELINE_MASK)
#endif/*--- #ifndef C55_INTERFACE_H ---*/
