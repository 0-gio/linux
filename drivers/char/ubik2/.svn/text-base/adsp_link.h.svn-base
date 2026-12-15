#ifndef __adps_link_h__
#define __adps_link_h__
#if defined(CONFIG_MIPS_FUSIV)
/*--------------------------------------------------------------------------------*\
 * adsp218x_load.c
\*--------------------------------------------------------------------------------*/
void adsp218x_maininit(void);
void adsp218x_mainexit(void);
int  adsp218x_init(char *file, int dsp, unsigned int *SvnVersion); /*--- Fw laden  ---*/
int  adsp218x_activate(int dsp, int mode);         /*--- Irqs an ---*/
int  adsp218x_reactivate(char *file, int dsp);
void adsp218x_powerdown(int dsp);
void adsp218x_resume(int dsp);
void adsp218x_exit(int dsp);
void adsp218x_registercompletetrigger(unsigned int (*adsp_completed)(void));
void adsp218x_unregistercompletetrigger(void);

/*--------------------------------------------------------------------------------*\
 * Export-Fkt. aus adsp_link.c
\*--------------------------------------------------------------------------------*/
int ADSPLink_PreInit(unsigned int flag);
void ADSPLink_Init(void);
void ADSPLink_Activate(unsigned int (*rxtxcomplete)(void));
/*---  * muss regelmaessig z.B. per Timerrequest getriggert werden! (context = 0) ---*/
void ADSPLink_Poll(unsigned context);
void ADSPLink_Deactivate(void);
void ADSPLink_Exit(void);
void ADSPLink_PostExit(void);
int  ADSPLink_SuspendResume(unsigned int resume);
void ADSPLink_WriteReg(unsigned short addr, unsigned int value);
unsigned int ADSPLink_ReadReg(unsigned int addr);
struct _pcmlink_dsp_mips *ADSPLink_SharedMemory(void);

void ADSPLink_ReinitPCMBus(void);

#define ADSP_MAX_TECHAN(a)    ((((a)->supportflag1) >> 11) & 0x0F)
#define ADSP_MAX_NTCHAN(a)    ((((a)->supportflag1) >>  7) & 0x0F)
#define ADSP_MAX_DECTCHAN(a)  ((((a)->supportflag1) >>  4) & 0x07)
#define ADSP_MAX_SLICCHAN(a)  ((((a)->supportflag1) >>  2) & 0x03)
#define ADSP_MAX_POTSCHAN(a)  ((((a)->supportflag1) >>  0) & 0x03)
/*--------------------------------------------------------------------------------*\
 * der echte shared-Memory-Zugriff auf ADSP
 * Definition: liegt auf Datenaddresse 0 im ADSP
\*--------------------------------------------------------------------------------*/
struct _adsp_sharedmem {
    unsigned short lifecounter;      /*---- zaehlt mit getriggertem Irq hoch ---*/
    unsigned short supportflag1;     /*---- CodecChannel ---*/
    unsigned short supportflag2;     /*---- reserved ---*/   
    unsigned short fifosize;         /*---- in Elementen (16 Bit) ----*/
    unsigned short regsize;          /*--- maximale Registeranzahl ---*/
    unsigned short prxreg;           /*--- Adresse auf Registerset (high:low) ---*/
    unsigned short feature[4];       /*--- jedes Bit steht fuer CodecChan 0: hwross, 1: DC-Offline ---*/
    unsigned short prxfifo;
    unsigned short ptxfifo;
    unsigned short fifoready_idx;
    unsigned short txopen;
    unsigned short ptxregqueue;     /*--- Tx-Queue fuer Register ---*/
    unsigned short pcodectoulchan;  /*--- MaxCodecChan-Entries auf logicchan-Mapping ---*/    
    unsigned short padsp_register;  /*--- 0: unsupported ---*/
    unsigned short addressfail_counter;  /*--- bei illegalen Adress-Zugriffen ---*/
};
/*--------------------------------------------------------------------------------*\
 * internal Registerset of ADSP
\*--------------------------------------------------------------------------------*/
struct _adsp_register {
    unsigned short IDMA_CONTROL;          /*--- 0x3fe0 ---*/
    unsigned short BDMA_BIAD;             /*--- 0x3fe1 ---*/ /* BDMA Internal Address */
    unsigned short BDMA_BEAD;             /*--- 0x3fe2 ---*/ /* BDMA External Address */
    unsigned short BDMA_CONTROL;          /*--- 0x3fe3 ---*/
    unsigned short BDMA_BWCOUNT;          /*--- 0x3fe4 ---*/
    unsigned short PFDATA;                /*--- 0x3fe5 ---*/ /* Programmable Flag data */
    unsigned short PFCS_CONTROL;          /*--- 0x3fe6 ---*/ /* Programmable Flag and Composite Select Control */
    unsigned short Reserved[8];            
    unsigned short SPORT1_AUTO;           /*--- 0x3fef ---*/
    unsigned short SPORT1_RFSDIV;         /*--- 0x3ff0 ---*/
    unsigned short SPORT1_SCLKDIV;        /*--- 0x3ff1   ---*//* SPORT1 Serial Clock Divide Modulus */
    unsigned short SPORT1_CTRL;           /*--- 0x3ff2 ---*/
    unsigned short SPORT0_AUTO;           /*--- 0x3ff3 ---*/
    unsigned short SPORT0_RFSDIV;         /*--- 0x3ff4 ---*/
    unsigned short SPORT0_SCLKDIV;        /*--- 0x3ff5 ---*/
    unsigned short SPORT0_CTRL;           /*--- 0x3ff6 ---*/
    unsigned short SPORT0_TX_CHANS_LO;    /*--- 0x3ff7 ---*/
    unsigned short SPORT0_TX_CHANS_HI;    /*--- 0x3ff8 ---*/
    unsigned short SPORT0_RX_CHANS_LO;    /*--- 0x3ff9 ---*/
    unsigned short SPORT0_RX_CHANS_HI;    /*--- 0x3ffa ---*/
    unsigned short TSCALE;                /*--- 0x3ffb  ---*//* TSCALE Scaling Register */
    unsigned short TCOUNT;                /*--- 0x3ffc  ---*//* TCOUNT Count Register */
    unsigned short TPERIOD;               /*--- 0x3ffd  ---*//* TPERIOD Period Register */
    unsigned short WAITSTATE;             /*--- 0x3ffe ---*/
    unsigned short SYS_CTRL;              /*--- 0x3fff ---*/
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _adspqueue {
    unsigned short wr_idx;
    unsigned short rd_idx;
    unsigned short size;
    /*--- data follows every element has a size of 3 words ---*/
};
#endif/*--- #if defined(CONFIG_MIPS_FUSIV) ---*/
#endif/*--- #ifndef __adps_link_h__ ---*/
