/*--------------------------------------------------------------------------------*\
 * TDM-Bus-Nutzung fuer WLAN-Repeater (nlrmode=1)
 *
 *       +------------+       +--------------+
 *  TDM  |tdm_link.c  |       | ledctrl.c    |  -> /var/led_write
 *       |   ODER     |  <->  | ..common.c   |  <- /var/led_read
 *  McSP |mcsp_link.c |       |pcmlink_spi.c |  -> pcmlink_audio-Callbacks
 *       +------------+       +--------------+  <-> pcmlink_spi Read/Write
 *                            | pcmlink_ll.c |
 *                            +--------------+
 *
 *  McSP obsolet
\*--------------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/proc_fs.h>
#include <linux/mm.h> 
#include <linux/avm_debug.h>
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
#include <linux/avm_event.h>
#endif/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/

#include "pcmroute.h"
#include "pcmroute_intern.h"
#include <linux/pcmlink_audio.h>

#include "pcmlink_main.h"
#include "pcmlink_ll.h"
#include "mcsptdm_link.h"
#include "ledctrl.h"
#include "ledctrl_intern.h"
#include "audio.h"

#define DBG_LEDTOUCH
/*--- #define DBG_TRC_LEDTOUCH(args...) avm_DebugPrintf(args) ---*/
#define DBG_TRC_LEDTOUCH(args...)
#define DBG_TRC(args...) avm_DebugPrintf(args)
/*--- #define DBG_TRC(args...) ---*/

#define ADDRESS_SLOT            0
#define DATA_SLOT0              1
#define DATA_SLOT1              2

#define LED_SLOT                3
#define AUDIO_START_SLOT        4

static spinlock_t gLock;

#undef LEDCTRL_FIFO_SIZE
#undef LEDCTRL_TIMESLOTS

#define LEDCTRL_TIMESLOTS       (4 + AUDIO_SLOTS)
#define LEDCTRL_FIFO_SIZE       (LEDCTRL_XTIME * 64 * sizeof(short))        /*--- nur alle x * 8 msec ---*/
/*--------------------------------------------------------------------------------*\
 * Registerset
\*--------------------------------------------------------------------------------*/
#define  REG_AUDIO_CFG_UKWSET   (0x1 << 2)

#define REG_REVISION            0x0000
#define REG_AUDIO_CFG           0x0004
#define REG_TOUCH1_MW_TON       0x0010
#define REG_TOUCH2_MW_TON       0x0014
#define REG_TOUCH3_MW_TON       0x0018
#define REG_TOUCH4_MW_TON       0x001C
#define REG_TOUCH1_MW_TOFF      0x0020
#define REG_TOUCH2_MW_TOFF      0x0024
#define REG_TOUCH3_MW_TOFF      0x0028
#define REG_TOUCH4_MW_TOFF      0x002C
#define REG_TOUCH1_TH_HI        0x0030
#define REG_TOUCH2_TH_HI        0x0034
#define REG_TOUCH3_TH_HI        0x0038
#define REG_TOUCH4_TH_HI        0x003C
#define REG_TOUCH1_TH_LO        0x0040
#define REG_TOUCH2_TH_LO        0x0044
#define REG_TOUCH3_TH_LO        0x0048
#define REG_TOUCH4_TH_LO        0x004C

#define MAX_TDMREGISTER_LEDCTRLADDR    REG_TOUCH4_TH_LO

#define REG_IDX(a)              ((a) /  sizeof(unsigned int))
#define REG_LEDCTRLTDM_MAX      (REG_IDX(MAX_TDMREGISTER_LEDCTRLADDR))
#if  MAX_TDMREGISTER_LEDCTRLADDR > MAX_TDMREGISTER_ADDR
#error to much register for shared struct _fpga_register
#endif/*--- #if REG_LEDCTRLTDM_MAX > REG_IDX(MAX_TDMREGISTER_ADDR)  + 1 ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _ledctrldma_bufferconfig {
    unsigned char *pDMASlots[2];   /*--- Load und Reload-Buffer ---*/
    unsigned int ActReloadIndex;   /*--- zu behandelnder Buffer ---*/
};
#endif/*--- #if defined(__KERNEL__) ---*/

/*--- ca. alle 2.5 msec ein Sample ---*/

#define SHORT_FILTER_OVER_VALUE   20  // Long averaging 2,5ms x 20  50ms Zeitkonstante  
#define LONG_FILTER_OVER_VALUE   100  // Long averaging 2,5ms x 100 250ms  Zeitkonstante
#define PRECISION_SCALAR         100  // muss >= grösste Filter Zeitkonstante sonst konvergiert die differenz nicht gegen 0

#define MIN_PULSE_LENGTH          50  // 50 x 2,5ms = 125ms Minimum Pulslänge für eine detektierung positiv oder negativ
#define DIFF_TRESHHOLD_POS       (10 * PRECISION_SCALAR)    //(10 * PRECISION_SCALAR)
#define DIFF_TRESHHOLD_NEG      (-10 * PRECISION_SCALAR)    //(-13 * PRECISION_SCALAR)
#define WINDOWSIZE               300    /*300 innerhalb WINDOWSIZE x 2,5ms muss der negative Puls auftreten sonst ist es kein Touch */
#define WAIT_TIME_AFTER_TOUCH    200    

#define DELTA_TOFF_AVGTOFF        10
/*--- Parameter should be accessible outside !!! ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _ledtouch {
    unsigned int waitcountdown;
    unsigned int DeltaToffTon;
    unsigned int avgdiff_x;
    unsigned int long_avgdiff_x;
    				 int ac_diff_x;
    unsigned int AvgToff;
    unsigned int AvgTon;
    unsigned int  NegPulsWindow;  // Wartefenster nach detektion des positiven Pulses
    // unsigned int toff_activated;
    unsigned int touch_on_detected_DTs;
    unsigned int touch_on_events_DTs;
    unsigned int touch_off_events_DTs;
    // unsigned int WaitAfterTouch;
#if defined(DBG_LEDTOUCH)
    unsigned int dbg;
#endif/*--- #if defined(DBG_LEDTOUCH) ---*/
};

unsigned int WaitAfterTouch; // global für alle Tasten, schliesst gleichzeitiges erkennen aus.

/*--------------------------------------------------------------------------------*\
 * Returnwert: touch
\*--------------------------------------------------------------------------------*/
static int touch_calculate(struct _ledtouch * pLedtouch, unsigned int RequestedTouch, unsigned int toff_x, unsigned int ton_x) {
	
    struct _ledtouch * ledtouch;			
    int DeltaToffTon, avg_newdiff_x, long_avg_newdiff_x, ac_diff_x, i;
    
    
    ledtouch = &pLedtouch[RequestedTouch];
    if(ledtouch->waitcountdown < 100) {
        /*--- erst nach ca. 250 msec Werte uebernehmen (nach Reset) ---*/
        ledtouch->waitcountdown++;
        return 0;
    }
/*--- DATENKONDITIONIERUNG  ---*/

    /*--- Differenzbildung vor Mittelwertbildung:  ---*/
    if (toff_x < ton_x) {
        return 0;
    }
    
    toff_x = toff_x  * PRECISION_SCALAR;  // => Hochskalierung des Wertebereichs 
    ton_x = ton_x  * PRECISION_SCALAR;   
    
    
    // RB macht einen Test
    ledtouch->AvgToff = ledtouch->AvgToff - ((int)(ledtouch->AvgToff - toff_x)/SHORT_FILTER_OVER_VALUE); 
    ledtouch->AvgTon =  ledtouch->AvgTon -  ((int)(ledtouch->AvgTon - ton_x)/SHORT_FILTER_OVER_VALUE);     
        
    DeltaToffTon          = toff_x - ton_x; 
    ledtouch->DeltaToffTon = DeltaToffTon;
    
    
    /*--- allerletzen Wert abziehen/neuen dazu - Werte nicht normiert ! ---*/ /*changed by sfs*/
    /*avg_newdiff_x = (ledtouch->avgdiff_x[ledtouch->idx] - ledtouch->diff_x[latest_idx]) + DeltaToffTon;*/ /*changed by sfs*/
    /*--- MW bilden über MAX_SAMPLE ---*//*changed by sfs*/
    avg_newdiff_x = ledtouch->avgdiff_x - ((int)(ledtouch->avgdiff_x - DeltaToffTon)/SHORT_FILTER_OVER_VALUE); /*changed by sfs*/
    ledtouch->avgdiff_x = avg_newdiff_x;


    /*--- Differenzbildung mit dem Vorgaenger (Ableitung) ---*/ /*changed by sfs*/
    /*ledtouch->dt_x[latest_idx] = avg_newdiff_x - ledtouch->avgdiff_x[ledtouch->idx];*/ /*changed by sfs*/
    /*--- lange Mittelwertbildung ---*/
    long_avg_newdiff_x = ledtouch->long_avgdiff_x - ((int)(ledtouch->long_avgdiff_x - avg_newdiff_x) / LONG_FILTER_OVER_VALUE); /*changed by sfs*/
    ledtouch->long_avgdiff_x = long_avg_newdiff_x; /*changed by sfs*/

    /*--- AC Anteil ---*/ /*changed by sfs*/
    ac_diff_x = avg_newdiff_x - long_avg_newdiff_x; /*changed by sfs*/
    ledtouch->ac_diff_x = ac_diff_x; /*changed by sfs*/


#if defined(DBG_LEDTOUCH)
    /*if(ledtouch->dbg && ((ledtouch->dt_x[latest_idx] > DIFF_TRESHHOLD_POS(0) / 2) || (ledtouch->dt_x[latest_idx] < -DIFF_TRESHHOLD_NEG(0) /2))) {*/
    /*changed by sfs*/
    if(ledtouch->dbg && ((ledtouch->ac_diff_x > DIFF_TRESHHOLD_POS) || (ledtouch->ac_diff_x < DIFF_TRESHHOLD_NEG))) {
        DBG_TRC("<[%d]toff %d ton %d diff %d avgdiff %d longavgdiff %d>\n", ledtouch->dbg - 1, toff_x, ton_x, DeltaToffTon, avg_newdiff_x,  ledtouch->long_avgdiff_x);
    }
#endif/*--- #if defined(DBG_LEDTOUCH) ---*/

/*--- DETEKTION  ---*/

		if (WaitAfterTouch) { // Wartephase nach einem Touch wir tun nichts mehr
    
        WaitAfterTouch++;
        if (WaitAfterTouch > WAIT_TIME_AFTER_TOUCH) {
            WaitAfterTouch = 0;
            ledtouch->touch_on_detected_DTs       = 0;
        }
        return 0;
    }


    if(ledtouch->touch_on_detected_DTs == 0 ) { 
    
            /*--------------------------------------------------------------------------------*\
            Windowing:
                Wenn der AC-Anteil groesser als der Threshold ist und noch keine
                positive Aenderung detektiert wurde, dann wird ein Touch_ON_event
                inkrementiert, wird eine bestimmt Anzahl (MIN_PULSE_LENGTH) von
                Touch_ON_events direkt nacheinander erreicht, so wird ein Touch_ON
                erkannt
            \*--------------------------------------------------------------------------------*/
            //if (ac_diff_x) {
            //    printk ("Diff1=%d,%d,%d,%d,%d\n", ac_diff_x, avg_newdiff_x, long_avg_newdiff_x, DeltaToffTon, ledtouch->NegPulsWindow);
            //}
            
            if (ac_diff_x > DIFF_TRESHHOLD_POS)   { /* Puls grösser als Threshold, wir zählen weiter oder wir starten */
            
                ledtouch->touch_on_events_DTs++;
                //printk("[ON:%d,%d,%d]\n", ac_diff_x, avg_newdiff_x, long_avg_newdiff_x);
								ledtouch->NegPulsWindow = 0; // Fenster erst öffnen wenn wir aus der Positive Phase sind

            } else {
            
            		if(ledtouch->touch_on_events_DTs < MIN_PULSE_LENGTH) { /* Positive Phase war zu kurz, restart */
                       
                		ledtouch->touch_on_events_DTs = 0; /*--- wenn nicht nacheinander dann clear ---*/
               
 			        	} else {  // Pos Puls war gros genug, Wartefenster für Neg Puls starten und inkrementieren                  
 			        	
 			        			ledtouch->NegPulsWindow++; 
 			        	}	
            }                  
            	
            if(ac_diff_x < DIFF_TRESHHOLD_NEG){ /* Puls kleiner als neg Threshold, wir starten die zweite Phase */
            
               			if(ledtouch->touch_on_events_DTs > MIN_PULSE_LENGTH) { //  und Touch on war lang genug
               				
            						if (ledtouch->NegPulsWindow < WINDOWSIZE ) { // Wartefenster ist nicht überschritten
                
                						ledtouch->touch_on_events_DTs   = 0;      // positiv Counter reseten
                						ledtouch->touch_on_detected_DTs = 1;      /*--- Touch ON erkannt ---*/
                  
        								} 
        								
        						} else { // pos Puls war nicht lang genug, wurde von Neg Puls unterbrochen
        							
      									ledtouch->touch_on_events_DTs = 0; 
        					      ledtouch->NegPulsWindow = 0;  
        						}		
            }	
       						         		
        		if (ledtouch->NegPulsWindow > WINDOWSIZE )  { // Wartefenster ist überschritten
                
                				ledtouch->touch_on_events_DTs   = 0;      // positiv Counter reseten
                				ledtouch->touch_on_detected_DTs = 0;      
        					      ledtouch->NegPulsWindow = 0;  // in allen Fällen brauchen wir jetzt keine Wartefenster mehr
        			  	        								
        		}
    							
    	
    	
    }  else { // touch on haben wir erfolgreich detektiert, wir schauen jetzt ob die negative Phase lang genug wird
    
    
        			/*--------------------------------------------------------------------------------*\
            		Wenn ein Touch_ON erkannt wurde, dann muss der AC-Anteil ueber eine
            		bestimmte Anzahl (MIN_PULSE_LENGTH) nacheinander kleiner sein
		            als der negative Threshold, ist die Anzahl groesser als MIN_PULSE_LENGTH
            		dann wurde ein Touch_OFF erkannt
        			\*--------------------------------------------------------------------------------*/
        if(ac_diff_x < DIFF_TRESHHOLD_NEG){ // solange negativer Puls ansteht, weiterzählen
        
            ledtouch->touch_off_events_DTs++;
            
            //DBG_TRC_LEDTOUCH("[OFF:%d,%d,%d]\n", ac_diff_x, avg_newdiff_x, long_avg_newdiff_x);

            if(ledtouch->touch_off_events_DTs > MIN_PULSE_LENGTH) { // neg Puls ist lang genug 
            
                    WaitAfterTouch = 1; 														// Wartephase starten 
                    
                    // ledtouch->touch_off_events_DTs        = 0;			
                    // ledtouch->NegPulsWindow = 0;  
                    
                    for (i=0; i< 4; i++)  { 												// reset all counters 
                    		pLedtouch[i].touch_on_detected_DTs = 0; 
                    		pLedtouch[i].NegPulsWindow = 0;
                    		pLedtouch[i].touch_off_events_DTs = 0;
                    		pLedtouch[i].touch_on_events_DTs = 0;
                    		pLedtouch[i].touch_on_detected_DTs = 0;
                    		
                    }                    
                    return 1;
            }
            
        } else { // neg Puls nicht lang genug, restart
        
             ledtouch->touch_off_events_DTs = 0;    
             ledtouch->touch_on_detected_DTs = 0;
        }
        
      
    }
    
  
  return 0;
}

#if defined(__KERNEL__)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _ledctrl_priv {
    enum { ledctrlstate_reset,
           ledctrlstate_initialized,
           ledctrlstate_init_dma,
           ledctrlstate_reinit_dma,
           ledctrlstate_stop_dma,
           ledctrlstate_deactivate,
           ledctrlstate_exit,
           ledctrlstate_ready
    } State;
    struct _ledctrldma_bufferconfig RxDMABuffer;
    struct _ledctrldma_bufferconfig TxDMABuffer;
    unsigned char LedRxData[LEDCTRL_FIFO_SIZE];
    unsigned char LedTxData[LEDCTRL_FIFO_SIZE];
    struct _ledtouch LedTouch[4];
    int     LedTouchVal[4];
    unsigned int Ukw_ResetState;        /*--- mit jedem Change Reseten von LEDTouch ---*/
    unsigned int SlotFailure;
    struct _fpga_register PCMRegister;
    void *ll_handle;
    void *DbgHandle;
    struct _pcmlink_audio audio;
    struct _ledctrl_mmap_if ledctrl_mmap;
    struct _audio_dbg_if audio_dbg;
    unsigned int dump;
    unsigned int (*rxtxcomplete)(void);
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
    void *ledtouchevent;
#endif/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/
}gLedCtrl;

#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ledtouch_notify(void *context, enum _avm_event_id id) {
    struct _ledctrl_priv *pledctrl = (struct _ledctrl_priv *)context;
    struct _avm_event_push_button *event;
    unsigned int idx;
    int handled;
    if(pledctrl->ledtouchevent == NULL) {
        return;
    }
    if(id != avm_event_id_push_button) {
        return;
    }
    for(idx = 0; idx < 4; idx++) {
        if(pledctrl->LedTouchVal[idx]) {
            break;
        }
    }
    if(idx == 4) {
        return;
    }
    event = (struct _avm_event_push_button *)kmalloc(sizeof(struct _avm_event_push_button), GFP_ATOMIC);
    if(event == NULL) {
        printk(KERN_WARNING "[ledctrl]can't alloc event: %d\n", id);
        return;
    }
    event->id  = id;
    event->key = idx == 0 ?  avm_event_push_button_key_13 :
                 idx == 1 ?  avm_event_push_button_key_15 :
                 idx == 2 ?  avm_event_push_button_key_17 : avm_event_push_button_key_19;
    event->pressed         = 300;
    handled = avm_event_source_trigger(pledctrl->ledtouchevent, id, sizeof(struct _avm_event_push_button), event);
    if(handled == 0) {
        printk(KERN_WARNING "[ledctrl]event: %d not handled\n", id);
    }
    pledctrl->LedTouchVal[idx] = 0;
}
#endif/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline short *LedDequeueAudioTxBuffer(struct _ledctrl_priv *pledctrl) {
    struct _audio_dbg_if *paudio_dbg = &pledctrl->audio_dbg;
    short *buf = NULL;

    if(paudio_dbg->dbg_bufsize && (paudio_dbg->freq_l || paudio_dbg->freq_r)) {
        pcmroute_sintone(paudio_dbg->freq_l, &paudio_dbg->startfreq_l, paudio_dbg->pdbgbuf, paudio_dbg->amp_l, 2, paudio_dbg->dbg_bufsize  / sizeof(short) / 2);
        pcmroute_sintone(paudio_dbg->freq_r, &paudio_dbg->startfreq_r, &paudio_dbg->pdbgbuf[1], paudio_dbg->amp_r, 2, paudio_dbg->dbg_bufsize / sizeof(short) / 2);
        /*--- DBG_TRC("audio:%x %x %x %x\n", paudio_dbg->dbgbuf[0], paudio_dbg->dbgbuf[1], paudio_dbg->dbgbuf[2], paudio_dbg->dbgbuf[3]); ---*/
        return paudio_dbg->pdbgbuf;
    }
    if(pledctrl->audio.pcmlink_audio_get) {
        pledctrl->audio.pcmlink_audio_get(&buf);
    }
    return buf;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void LedFreeAudioTxBuffer(struct _ledctrl_priv *pledctrl, short *p) {
    if(pledctrl->audio.pcmlink_audio_free) {
        (pledctrl->audio.pcmlink_audio_free)(p);
    }
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *LedCtrlGetTxDMA(void *_pledctrl);
void *LedCtrlAllocRxDMA(void *_pledctrl);
int LedCtrlPutRxDMA(void *_pledctrl, void *p);
int LedCtrlFreeTxDMA(void *_pledctrl, void *FreeBuffer);

/*--------------------------------------------------------------------------------*\
 * Struktur fuer mcsptdm_linkinit(...)
\*--------------------------------------------------------------------------------*/
static struct _mcsptdm_definitions mcspdma = {
    &gLedCtrl,
    LEDCTRL_ELEMENTNMB(LEDCTRL_TIMESLOTS),  /*--- Anzahl der Elemente pro DMA ---*/
    LEDCTRL_ELEMENTSIZE,                    /*--- DMA: 0: 32 Bit, 1: 16 Bit, 2: 8 Bit ---*/
    LEDCTRL_ELEMENTFRM(LEDCTRL_TIMESLOTS),  /*--- Elemente pro Framesync ---*/
    LedCtrlAllocRxDMA,      /*--- holt sich einen Buffer für Slots im Rx-DMA ---*/
    LedCtrlPutRxDMA,        /*--- Rx Buffer steht zur Verfügung ---*/
    LedCtrlGetTxDMA,        /*--- holt sich einen Buffer für Slots im Tx-DMA ---*/
    LedCtrlFreeTxDMA,       /*--- Tx Buffer steht wieder zur Verfügung ---*/
};
/*-------------------------------------------------------------------------------------*\
 * so leeren, das nach dem pcm-gen auch für bchan alles 0xFF
 * Füllt das Schreibregister
\*-------------------------------------------------------------------------------------*/
static void linear_memset(struct _ledctrl_priv *pledctrl, unsigned char *Buffer, unsigned int len){
    unsigned short *p   = (unsigned short *)Buffer;
    unsigned short *end = p + len /sizeof(short);
    unsigned short addr_idx;
    struct _fpga_register *pfpga_reg =  &pledctrl->PCMRegister;

    while(p < end) {
        if(fpgareg_queue_contents(pfpga_reg)) {
            unsigned int data = fpgareg_queue_read(pfpga_reg, &addr_idx);
            p[ADDRESS_SLOT] = addr_idx << 2, \
            p[DATA_SLOT0]   = data >> 16, \
            p[DATA_SLOT1]   = data;
        } else {
            p[ADDRESS_SLOT] = 0xFFFF, \
            p[DATA_SLOT0]   = 0xFFFF, \
            p[DATA_SLOT1]   = 0xFFFF;
        }
        /*--- Left/Right ---*/
        p[AUDIO_START_SLOT+0]   = 0x0, p[AUDIO_START_SLOT+1]   = 0x0,  \
        p[AUDIO_START_SLOT+2]   = 0x0, p[AUDIO_START_SLOT+3]   = 0x0,  \
        p[AUDIO_START_SLOT+4]   = 0x0, p[AUDIO_START_SLOT+5]   = 0x0;
#if AUDIO_SLOTS == 12
        p[AUDIO_START_SLOT+6]   = 0x0, p[AUDIO_START_SLOT+7]   = 0x0,  \
        p[AUDIO_START_SLOT+8]   = 0x0, p[AUDIO_START_SLOT+9]   = 0x0,  \
        p[AUDIO_START_SLOT+10]  = 0x0, p[AUDIO_START_SLOT+11]   = 0x0;
#endif/*--- #if AUDIO_SLOTS == 12 ---*/
        p   += LEDCTRL_TIMESLOTS;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void lfpgareadregister(struct _ledctrl_priv *pledctrl, unsigned short *p){
    unsigned short *end = p + (LEDCTRL_TIMESLOTS * LEDCTRL_FIFO_SIZE) / sizeof(short);
    unsigned short *start = p;
#if defined(DEBUG_READREGISTER)
    unsigned int offset = 0, old;
#endif/*--- #if 0 ---*/

    while(p < end) {
        /*--- Uebertrage die Registerinhalte ---*/
        register unsigned int addr_idx, data0, data1;
        addr_idx  = REG_IDX(p[ADDRESS_SLOT]),\
        data0 = p[DATA_SLOT0] << 16, \
        data1 = p[DATA_SLOT1];
        if(addr_idx <= REG_LEDCTRLTDM_MAX){
            pledctrl->PCMRegister.Value[addr_idx] = data0 | data1;
            if(addr_idx == REG_IDX(REG_TOUCH4_MW_TOFF)) {
                unsigned int idx;

                for(idx = 0; idx < 4; idx++) {
                    pledctrl->LedTouchVal[idx] = touch_calculate(&pledctrl->LedTouch[0], idx, pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH1_MW_TOFF) + idx], pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH1_MW_TON) + idx]);
                    if(pledctrl->LedTouchVal[idx]) {
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
                        ledtouch_notify(pledctrl, avm_event_id_push_button);
#else/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/
                        pledctrl->LedTouchVal[idx] = 0;
#endif/*--- #else ---*//*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/
                        DBG_TRC("\nTOUCH(%d)\n", idx);
                    }
                }
#if defined(PCMLINK_DUMP)
                if(pledctrl->dump) {
                    char txtbuf[256];
                    sprintf(txtbuf, "0x%08lx;0x%08x;0x%08x;0x%08x;0x%08x;0x%08x;0x%08x;0x%08x;0x%08x;%x;%x\n",
                            mcsptdm_linkrxirqcount(),
                            pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH1_MW_TON)],
                            pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH1_MW_TOFF)],
                            pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH2_MW_TON)],
                            pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH2_MW_TOFF)],
                            pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH3_MW_TON)],
                            pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH3_MW_TOFF)],
                            pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH4_MW_TON)],
                            pledctrl->PCMRegister.Value[REG_IDX(REG_TOUCH4_MW_TOFF)],
                            pledctrl->dump -1,
                            pledctrl->LedTouch[0].waitcountdown-1
                            );
                    pcmlinkfile_getdata(txtbuf, strlen(txtbuf), 1);
                }
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
            }
        } else {
            if(mcsptdm_linkrxirqcount() > 50) {
                if(pledctrl->SlotFailure == 0) {
                    DBG_TRC("<SLOT_FAILURE %d(%x):%x %x %x>", mcsptdm_linkrxirqcount(), p - start, p[ADDRESS_SLOT], p[DATA_SLOT0], p[DATA_SLOT1]);
                }
                pledctrl->SlotFailure++;
            }
        }
        p += LEDCTRL_TIMESLOTS;
    }
}
/*-------------------------------------------------------------------------------------*\
 * nur für Rx-DMA: empfangene Daten bearbeiten
\*-------------------------------------------------------------------------------------*/
int LedCtrlPutRxDMA(void *_pledctrl, void *p) {
    struct _ledctrl_priv *pledctrl = (struct _ledctrl_priv *)_pledctrl;
    unsigned short *End, *SrcSlot;
    unsigned short *LedDest   = (unsigned short *)pledctrl->LedRxData;
    dma_cache_inv((unsigned int)(p), LEDCTRL_TIMESLOTS * LEDCTRL_FIFO_SIZE);
#if 0
    {
    unsigned short *Buffer = p;
    DBG_TRC("rx_src %p(%d,%d): %04x %04x %04x %04x - %04x %04x %04x %04x\n", Buffer, LEDCTRL_TIMESLOTS, LEDCTRL_FIFO_SIZE, Buffer[0], Buffer[1], Buffer[2], Buffer[3],  Buffer[0 + LEDCTRL_TIMESLOTS], Buffer[1 + LEDCTRL_TIMESLOTS], Buffer[2+ LEDCTRL_TIMESLOTS], Buffer[3+ LEDCTRL_TIMESLOTS]);
    }
#endif
    lfpgareadregister(pledctrl, p);

    End     = LedDest + LEDCTRL_FIFO_SIZE / sizeof(short);
    SrcSlot = &((unsigned short *)p)[LED_SLOT];
    while(LedDest < End) {
        /*--- deinterleave LedChannel ---*/
        *LedDest++ = *SrcSlot;
        SrcSlot += LEDCTRL_TIMESLOTS;
    }
#if 0
    {
    unsigned short *LedDest = (unsigned short *)pledctrl->LedRxData;
    DBG_TRC("rx_get %p: %04x %04x %04x %04x %04x %04x %04x %04x\n", pledctrl->LedRxData, LedDest[0], LedDest[1], LedDest[2], LedDest[3], LedDest[4], LedDest[5], LedDest[6], LedDest[7]);
    }
#endif
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Nur für Tx-DMA relevant gebe Buffer frei
\*-------------------------------------------------------------------------------------*/
int LedCtrlFreeTxDMA(void *_pledctrl, void *FreeBuffer) {
    struct _ledctrl_priv *pledctrl = (struct _ledctrl_priv *)_pledctrl;

    /*--- Buffer leeren ---*/
    linear_memset(pledctrl, FreeBuffer, LEDCTRL_TIMESLOTS * LEDCTRL_FIFO_SIZE);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Nur für Tx-DMA relevant!
\*-------------------------------------------------------------------------------------*/
void *LedCtrlGetTxDMA(void *_pledctrl) {
    struct _ledctrl_priv *pledctrl = (struct _ledctrl_priv *)_pledctrl;
    unsigned short *End;
    unsigned short *Buffer, *DestSlot;
    unsigned short *LedSrc = (unsigned short *)pledctrl->LedTxData;
    unsigned short *AudioSrc;
    /*--- DBG_TRC("tx_put %p: %04x %04x %04x %04x %04x %04x %04x %04x\n", LedSrc, LedSrc[0], LedSrc[1], LedSrc[2], LedSrc[3], LedSrc[4], LedSrc[5],LedSrc[6], LedSrc[7]); ---*/

    pledctrl->TxDMABuffer.ActReloadIndex = !pledctrl->TxDMABuffer.ActReloadIndex;
    Buffer =  (unsigned short *)(pledctrl->TxDMABuffer.pDMASlots[pledctrl->TxDMABuffer.ActReloadIndex]); /*---- aktuell bearbeiteter Buffer als Reload ---*/
    DestSlot = &Buffer[LED_SLOT];

    End = LedSrc + LEDCTRL_FIFO_SIZE / sizeof(short);
    /*--- interleave LedChannel ---*/
    while(LedSrc < End) {
        *DestSlot = *LedSrc++;
        DestSlot += LEDCTRL_TIMESLOTS;
    }
    AudioSrc = LedDequeueAudioTxBuffer(pledctrl);
    if(AudioSrc) {
        short *AudioStart = AudioSrc;
        End = AudioSrc + (LEDCTRL_FIFO_SIZE * AUDIO_SLOTS) / sizeof(short);
        DestSlot = &Buffer[AUDIO_START_SLOT];
        while(AudioSrc < End) {
            /*--- interleave AudioChannel Left/Right ---*/
            *DestSlot++ = *AudioSrc++; *DestSlot++ = *AudioSrc++;
            *DestSlot++ = *AudioSrc++; *DestSlot++ = *AudioSrc++;
            *DestSlot++ = *AudioSrc++; *DestSlot++ = *AudioSrc++;
#if AUDIO_SLOTS == 12
            *DestSlot++ = *AudioSrc++; *DestSlot++ = *AudioSrc++;
            *DestSlot++ = *AudioSrc++; *DestSlot++ = *AudioSrc++;
            *DestSlot++ = *AudioSrc++; *DestSlot++ = *AudioSrc++;
#endif/*--- #else ---*//*--- #if AUDIO_SLOTS == 12 ---*/
            DestSlot += (LEDCTRL_TIMESLOTS - AUDIO_SLOTS);
        }
        LedFreeAudioTxBuffer(pledctrl, AudioStart);
    }
    /*--- DBG_TRC("tx_dst %p: %04x %04x %04x %04x %04x %04x %04x %04x\n", Buffer, Buffer[3], Buffer[4], Buffer[5], Buffer[6], Buffer[7], Buffer[8],Buffer[9], Buffer[10]); ---*/
    dma_cache_wback((unsigned int)Buffer, LEDCTRL_TIMESLOTS * LEDCTRL_FIFO_SIZE);
    return Buffer;
}
/*-------------------------------------------------------------------------------------*\
 * holt sich einen Buffer für Slots im Rx-DMA
 * nur verwendet in  Rx-DMA
\*-------------------------------------------------------------------------------------*/
void *LedCtrlAllocRxDMA(void *_pledctrl) {
    struct _ledctrl_priv *pledctrl = (struct _ledctrl_priv *)_pledctrl;
    void *Buffer;
    pledctrl->RxDMABuffer.ActReloadIndex = !pledctrl->RxDMABuffer.ActReloadIndex;
    Buffer = pledctrl->RxDMABuffer.pDMASlots[pledctrl->RxDMABuffer.ActReloadIndex]; /*--- einfach aktuellen Buffer als Reload aufsetzen ---*/
    return Buffer;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void LEDCtrlLink_Init(void) {
    struct _ledctrl_priv *pledctrl = (struct _ledctrl_priv *)&gLedCtrl;
    unsigned int i;
    unsigned char *buf = Os_Allocdmabuffer((LEDCTRL_TIMESLOTS * LEDCTRL_FIFO_SIZE) * 4);
    if(buf == NULL) {
        DBG_ERR(("Cant' alloc DMA-Buffer\n"));
        return;
    }
    for(i = 0; i < 2; i++) {
        pledctrl->TxDMABuffer.pDMASlots[i] = buf;
        buf += LEDCTRL_TIMESLOTS * LEDCTRL_FIFO_SIZE;
        pledctrl->RxDMABuffer.pDMASlots[i] = buf;
        buf += LEDCTRL_TIMESLOTS * LEDCTRL_FIFO_SIZE;
    }
    DBG_TRC("LEDCtrlLink_Init done\n");
    pledctrl->State = ledctrlstate_initialized;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void LEDCtrlLink_Activate(unsigned int (*rxtxcomplete)(void)){
    struct _ledctrl_priv *pledctrl = &gLedCtrl;

    if(pledctrl->State != ledctrlstate_initialized) {
        DBG_ERR(("LEDCtrlLink_Activate: false state\n"));
        return;
    }
    pledctrl->rxtxcomplete = rxtxcomplete;
    pledctrl->State        = ledctrlstate_init_dma;
    DBG_TRC("LEDCtrlLink_Activate done\n");
}
/*-------------------------------------------------------------------------------------*\
 * darf aus mehreren Kontexten getriggert werden
 * context == 0: Aufruf aus Timerkontext (nicht vom Irq getriggert!)
 * context == 1: aus tasklet
\*-------------------------------------------------------------------------------------*/
void LEDCtrlLink_Poll(unsigned context) {
    struct _ledctrl_priv *pledctrl = &gLedCtrl;
    LOCK();
    if(pledctrl->State < ledctrlstate_initialized) {
        UNLOCK();
        return;
    }
    switch(pledctrl->State) {
        case ledctrlstate_exit:
            mcsptdm_linkexit();
            Os_Freedmabuffer(pledctrl->TxDMABuffer.pDMASlots[0]);
            pledctrl->State = ledctrlstate_reset;
            break;
        case ledctrlstate_stop_dma:
            mcsptdm_linkdeactivate();
            pledctrl->rxtxcomplete = NULL;
            pledctrl->State        = ledctrlstate_deactivate;
            break;
        case ledctrlstate_reinit_dma:
            if(context == 0) {
                mcsptdm_linkdeactivate();
                pledctrl->SlotFailure = 0;
                pledctrl->State       = ledctrlstate_init_dma;
            }
            break;
        case ledctrlstate_init_dma:
            mcsptdm_linkinit(&mcspdma);
            mcsptdm_linkactivate(pledctrl->rxtxcomplete);
            pledctrl->State = ledctrlstate_ready;
            break;
        case ledctrlstate_ready:
            if(pledctrl->SlotFailure > 100) {
                pledctrl->State = ledctrlstate_reinit_dma;
                pledctrl->SlotFailure = 0;
            }
            break;
        case ledctrlstate_initialized:
        case ledctrlstate_deactivate:
        case ledctrlstate_reset:
            break;
    }
    UNLOCK();
    return;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void LEDCtrlLink_Deactivate(void) {
    struct _ledctrl_priv *pledctrl = &gLedCtrl;

    if(pledctrl->State < ledctrlstate_ready) {
        DBG_ERR(("LEDCtrlLink_Deactivate: false state\n"));
        return;
    }
    DBG_TRC("LEDCtrlLink_Deactivate done\n");
    pledctrl->State = ledctrlstate_stop_dma;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void LEDCtrlLink_Exit(void) {
    struct _ledctrl_priv *pledctrl = &gLedCtrl;

    DBG_TRC("LEDCtrlLink_Exit(State=%u)\n", pledctrl->State);
    if(pledctrl->State == ledctrlstate_reset) {
        DBG_ERR(("LEDCtrlLink_Exit never opened\n"));
        return;
    }
    pledctrl->State = ledctrlstate_exit;
}
/*--------------------------------------------------------------------------------*\
 * ret: 1 suspended
\*--------------------------------------------------------------------------------*/
int  LEDCtrlLink_SuspendResume(unsigned int resume __attribute__((unused))){
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int LEDCtrl_Handler(void *ll_handle __attribute__((unused))) {
    struct _ledctrl_priv *pledctrl = &gLedCtrl;
    unsigned int *ptx = (unsigned int *)(pledctrl->LedTxData);
    unsigned short *prx = (unsigned short *)(pledctrl->LedRxData);

    ledctrl_rwbufferfordma(&pledctrl->ledctrl_mmap, ptx, prx, LEDCTRL_FIFO_SIZE);
    return 0;
}
#if 0
#define MAX_LED_X    15
#define MAX_LED_Y     7
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pixmap {
    unsigned char idx, shift;
} pixmap[MAX_LED_Y][MAX_LED_X];

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void init_pixmap(void) {
    int x, y;
    for(y = 0; y < MAX_LED_Y; y++) {
        for(x = 0; x < 7; x++) {
            struct _pixmap *pp = &pixmap[y][x];
            pp->idx = y, pp->shift = (x+1) * 4;
        }
        for(; x < MAX_LED_X; x++) {
            struct _pixmap *pp = &pixmap[y][x];
            pp->idx = y+7, pp->shift = (x-7) * 4;
        }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void setpixel(unsigned int *framebuffer, unsigned char x, unsigned char y, unsigned char dim) {
    if((y < MAX_LED_Y) && (x < MAX_LED_X)) {
        struct _pixmap *pp = &pixmap[y][x];
        framebuffer += pp->idx;
        *framebuffer &= ~(0xF << pp->shift);
        *framebuffer |=  ((dim & 0xF) << pp->shift);
    }
}
#endif

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int ledctrl_dbgsetslotfailure(void *_pledctrl, int slotfailure __attribute__((unused))){
    struct _ledctrl_priv *pledctrl = _pledctrl;
    if(pledctrl == &gLedCtrl) {
        pledctrl->SlotFailure = 101;
        return 0;
    }
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int ledctrl_dbgsetdump(void *_pledctrl, int val){
    struct _ledctrl_priv *pledctrl = _pledctrl;
    if(pledctrl == &gLedCtrl) {
        pledctrl->dump = 1;
        avm_DebugPrintf("Revision 0x%x AUDIO_CFG 0x%x\n", pledctrl->PCMRegister.Value[REG_IDX(REG_REVISION)], pledctrl->PCMRegister.Value[REG_IDX(REG_AUDIO_CFG)]);
        avm_DebugPrintf("dump mode is %s\n", val == 0 ? "off" : "on - use /dev/c55xavm to read\n");
        return 0;
    }
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int ledctrl_dbgsetledtouch(void *_pledctrl, int chan, int val){
    struct _ledctrl_priv *pledctrl = _pledctrl;
    if(pledctrl == &gLedCtrl) {
        if(chan < 4) {
            pledctrl->LedTouch[chan].dbg = (val == 0) ? 0 : chan + 1;
            avm_DebugPrintf("chan: %d -> %d\n", chan, pledctrl->LedTouch[chan].dbg);
            return 0;
        }
    }
    return 1;
}
/*--------------------------------------------------------------------------------*\
 * Audio anmelden am pcmlink-Treiber
 * pcmlink_audio:  Callbacks
 * smp_fifo_count: liefert die Anzahl der Samples pro Aufruf (pro Channel) zurueck
 * channels: Anzahl Channel (momentan Fix auf 2)
 * ret: 0 ok
\*--------------------------------------------------------------------------------*/
static int ledctrl_audio_register(struct _pcmlink_audio *pcmlink_audio, int *smp_fifo_count, int *channels){
    struct _ledctrl_priv *pledctrl = &gLedCtrl;

    if(pledctrl->ll_handle == NULL) {
        DBG_ERR(("[pcmlink]audio_register: no ledctrl_init\n"));
        return -1;
    }
    if((pcmlink_audio == NULL) || (smp_fifo_count == NULL)) {
        DBG_ERR(("[pcmlink]audio_register: inval param\n"));
        return -2;
    }
    if(pledctrl->audio.pcmlink_audio_get) {
        DBG_ERR(("[pcmlink]audio_register: already registered\n"));
        return -3;
    }
    memcpy(&pledctrl->audio, pcmlink_audio, sizeof(pledctrl->audio));
    *smp_fifo_count = LEDCTRL_FIFO_SIZE * (AUDIO_SLOTS / 2) / sizeof(short);
    *channels       = 2;
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Audio abmelden am pcmlink-Treiber
\*--------------------------------------------------------------------------------*/
static void ledctrl_audio_unregister(void){
    struct _ledctrl_priv *pledctrl = &gLedCtrl;
    memset(&pledctrl->audio, 0, sizeof(pledctrl->audio));
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int ledctrl_audio_readconfig(unsigned int addr) {
    struct _ledctrl_priv *pledctrl = &gLedCtrl;
    unsigned int addr_idx  = REG_IDX(addr);

    if(addr_idx > REG_LEDCTRLTDM_MAX){
        return 0;
    }
    return pledctrl->PCMRegister.Value[addr_idx];
}

/*--------------------------------------------------------------------------------*\
 * Achtung! Asynchron - ein nachfolgendes (sofortiges) Lesen ergibt nicht diesen Wert
\*--------------------------------------------------------------------------------*/
static void ledctrl_audio_writeconfig(unsigned int addr, unsigned int val) {
    struct _ledctrl_priv *pledctrl = &gLedCtrl;
    struct _fpga_register *pfpga_reg = &pledctrl->PCMRegister;
    unsigned int addr_idx  = REG_IDX(addr);

    if(addr_idx > REG_LEDCTRLTDM_MAX){
        return;
    }
    {
    LOCK();
    if(addr_idx == REG_IDX(REG_AUDIO_CFG)) {
        if(pledctrl->Ukw_ResetState  != (val & REG_AUDIO_CFG_UKWSET)){
            /*--- beim Wechsel des UKW-States touch reseten ---*/
            pledctrl->Ukw_ResetState =  val & REG_AUDIO_CFG_UKWSET;
            memset(pledctrl->LedTouch, 0, sizeof(pledctrl->LedTouch));
            DBG_TRC("\nTOUCH_RESET\n");
        }
    }
    fpgareg_queue_write(pfpga_reg, val, addr_idx, 0);
    UNLOCK();
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int LEDCtrlLink_PreInit(unsigned int flag __attribute__((unused))) {
    struct _ledctrl_priv *pledctrl = &gLedCtrl;

    DBG_TRC("use LEDCTRL-Interface\n");
    LOCK_INIT();
    if(ledctrl_mmap_init(&pledctrl->ledctrl_mmap, LED_FRAMEBUFFER)){
        LEDCtrlLink_PostExit();
        return -1;
    }
    gpledctrlaudio_dbg = &pledctrl->audio_dbg;
    audio_dbg_init(&pledctrl->audio_dbg, LEDCTRL_FIFO_SIZE * AUDIO_SLOTS);

    pledctrl->ll_handle = pcmlink_ll_init(pcmlink_getlinktype());
    if(pledctrl->ll_handle == NULL) {
        LEDCtrlLink_PostExit();
        return -1;
    }
    audio_register_audio_and_reg( ledctrl_audio_register, ledctrl_audio_unregister, 
                                    ledctrl_audio_readconfig, ledctrl_audio_writeconfig);
    if(pcmlink_audio_spiinit() != 0) {
        LEDCtrlLink_PostExit();
        return -1;
    }
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
    pledctrl->ledtouchevent =  avm_event_source_register( "ledtouch", (
                               (((unsigned long long) 1) << avm_event_id_push_button)),
                                ledtouch_notify,
						        pledctrl);
#endif
    pledctrl->DbgHandle = avm_DebugCallRegister("pcmlink_", ledctrl_cmdlineparse, pledctrl);
    pcmlink_ll_activate(pledctrl->ll_handle); /*--- gleich starten ---*/
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void LEDCtrlLink_PostExit(void) {
    struct _ledctrl_priv *pledctrl = &gLedCtrl;

    if(pledctrl->ll_handle) {
        pcmlink_ll_exit(pledctrl->ll_handle);
    }
    gpledctrlaudio_dbg = NULL; 
    audio_dbg_exit(&pledctrl->audio_dbg);
    ledctrl_mmap_exit(&pledctrl->ledctrl_mmap);

    if(pledctrl->DbgHandle) {
        avm_DebugCallUnRegister(pledctrl->DbgHandle);
        pledctrl->DbgHandle = NULL;
    }
    pcmlink_audio_spiexit();
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
    if(pledctrl->ledtouchevent) {
        avm_event_source_release(pledctrl->ledtouchevent);
    }
#endif
    if(pledctrl->ll_handle) {
        DBG_TRC("[pcmlink]LEDCtrlLink_PostExit done\n");
    }
    memset(pledctrl, 0, sizeof(struct _ledctrl_priv));
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void LEDCtrlLink_StatusPCMBus(char *prefix, unsigned int checktdm){
    mcsptdm_debug(prefix);
    if(checktdm) {
        mcsptdm_checkhw();
    }
}
#endif/*--- #if defined(__KERNEL__) ---*/
#if defined(TEST)
#include <stdio.h>
#include <string.h>
/*--------------------------------------------------------------------------------*\
 gcc ledctrl.c -Wall -DTEST -ggdb -O0 -o ledtouch
 cl ledctrl.c -DTEST -o ledtouch.exe
\*--------------------------------------------------------------------------------*/
int main(int argc, char *argv[]){
    char LineBuffer[1024], *p;
    int i, first = 1, count = 0;
    FILE *fr;
    FILE *fw[4];
    struct _ledtouch touch[4];
    int timestamp, ton[4], toff[4], mantouch, waitcountdown;

    memset(touch, 0, sizeof(touch));
    if(argc < 2) {
        fprintf(stderr, "use: %s <infile>\n", argv[0]);
        return -1;
    }
    fr = fopen(argv[1], "r");
    if(fr == NULL) {
        fprintf(stderr, "%s: can't read %s\n", argv[0], argv[1]);
        return -1;
    }
    for(i = 0; i < 4; i++) {
        char buf[256];
        sprintf(buf, "out_touch-%d.csv", i);
        fw[i] = fopen(buf, "w");
        if(fw[i] == NULL){ 
            fprintf(stderr, "%s: can't open %s for write\n", argv[0], buf);
            return -1;
        }
    }
    printf("%s: progress '%s'\n", argv[0], argv[1]);
    while(fgets(LineBuffer, sizeof(LineBuffer), fr)) {
    /*--- printf("'%s'", LineBuffer); ---*/
        p = LineBuffer;
        while(*p == '\r' || *p == '\n') p++;
        if(*p == 0) {
            break;
        }
        sscanf(p, "%x;%x;%x;%x;%x;%x;%x;%x;%x;%x;%x", &timestamp, 
                                                &ton[0], &toff[0], &ton[1], &toff[1], 
                                                &ton[2], &toff[2], &ton[3], &toff[3], &mantouch, &waitcountdown);
        if(waitcountdown == 0) {
            memset(touch, 0, sizeof(touch));
        }            
        for(i = 0; i < 4; i++) {    
            if(first) {
                fprintf(fw[i], "ton_x;toff_x;ac_diff_x;touch_on_events_DTs;"
                               "WaitAfterTouch;touch_off_events_DTs;"
                               "avgdiff_x;long_avgdiff_x;AvgToff;AvgTon;NegPulsWindow\n"); 
            }
            
            
            touch_calculate(&touch[0], i, toff[i], ton[i]);
            
            
            fprintf(fw[i], "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d\n", 
            																						ton[i] * PRECISION_SCALAR,
            																						toff[i] * PRECISION_SCALAR,
                                                        touch[i].ac_diff_x, 
                                                        touch[i].touch_on_events_DTs, 
                                                        WaitAfterTouch, 
                                                        touch[i].touch_off_events_DTs,
                                                        
                                                        touch[i].avgdiff_x,
                                                        touch[i].long_avgdiff_x,
                                                        touch[i].AvgToff, 
                                                        touch[i].AvgTon,                                                         
                                                        touch[i].NegPulsWindow);
                                                                                                                ; 
        }
        first = 0;
        count++;
    }
    printf("%s: lines %d done\n", argv[0], count);
    return 0;
}
#endif/*--- #if defined(TEST) ---*/
