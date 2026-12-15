/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "urlader_config.h"
#include "hw.h"
#include "ar7.h"
#include "hw_vlynq.h"
#include "vlynq.h"
#include "main.h"
#include "memory.h"

#define CONFIG_VLYNQ_SUPPORT_CLK    62500000    /*--- 62.5 MHz ---*/

#define RESET       1
#define UNRESET     0

#ifndef NDEBUG
#define DEBUG_VLYNQ
#define DBG_BOOT(args...)       DebugPrintf(args)
#define DBG_VLYNQ(args...)    DebugPrintf(args)
#else
#define DBG_BOOT(args...)       
#define DBG_VLYNQ(args...) 
#endif

/*------------------------------------------------------------------------------------------*\
        V->local.Control.Bits.reset        = 0;
        V->local.Control.Bits.iloop        = 0;
        V->local.Control.Bits.aopt_disable = 0;
        V->local.Control.Bits.int2cfg      = 1: 
        V->local.Control.Bits.intvec       = 0; / * 5-Bit Vector * /
        V->local.Control.Bits.intenable    = 0; / * 1 enable, 0 disable * /
        V->local.Control.Bits.intlocal     = 1; / * 1 local, 0 remote * /
        V->local.Control.Bits.clkdir       = 1; / * 1 clk from divisor * /
        V->local.Control.Bits.clkdiv       = divisor;
        V->local.Control.Bits.txfastpath   = 0; / * buffered or not * /
        V->local.Control.Bits.rtmenable    = 0;
        V->local.Control.Bits.rtmvalidwr   = 0;
        V->local.Control.Bits.rxsampleval  = 0;
        V->local.Control.Bits.sclkpudis    = 
        V->local.Control.Bits.pmen         = 
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
 * Definition der Memorymap (wir verwenden eine feste MAP... spart Code)
 *
 * folgendes Memorymapping:     auf der Profi-VoIP
 *
 *  CPU1            CPU2            size        Bemerkung
 *  0xa4000000      0xa0000000      4k          interner RAM
 *  0xa4001000      0xa8610000      12k         Register Map
 *  0xa4004000      0xb4000000      32M         SDRAM
 *  0xa6004000      0xb6000000                  Endadresse
 *
\*------------------------------------------------------------------------------------------*/
struct _vlynq_context vlynq_config = {
        0,      /*--- is_active ---*/
        0,      /*--- vlynq Registeraddress, wird später gesetzt ---*/
        0,      /*--- data_base ---*/
        {       /*--- Local2Remote ---*/
            {   /*--- Windows ---*/
                {     0x1000,          0 },     /*--- Size=4k,  Offset=0 ---*/
                {     0x3000, 0x08610000 },     /*--- Size=8k,  Offset=0x08610000 Register ---*/
                { 0x02000000, 0x14000000 },     /*--- Size=32M, Offset=0x14000000 SDRAM ---*/
                {          0,          0 },
            }, 
                3,          /*--- WindowCount ---*/
                0x4000000   /*--- Tx_Address ---*/
        },
        {       /*--- Remote2Local ---*/ 
            {   /*--- Windows ---*/
                { 0, 0 },       /*--- Size, Offset ---*/
                { 0, 0 },
                { 0, 0 },
                { 0, 0 },
            }, 
                0,          /*--- WindowCount ---*/
                0           /*--- Tx_Address ---*/
        },        
        {           /*--- irq local ---*/
            VLYNQ_INT_OFF,      /*--- LocalEnable ---*/
            VLYNQ_INT_OFF,      /*--- RemoteEnable ---*/
            5,                  /*--- vector ---*/
            0                   /*--- irq ---*/
        },
        {           /*--- irq remote ---*/
            VLYNQ_INT_OFF,      /*--- LocalEnable ---*/
            VLYNQ_INT_OFF,      /*--- RemoteEnable ---*/
            5,                  /*--- vector ---*/
            0                   /*--- irq ---*/
        }
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int vlynq_startup_link(volatile struct _vlynq_registers *V, unsigned int vlynq_clock, unsigned int reset_bit) {
    unsigned int count, clk, divisor;

    /*----------------------------------------------------------------------------------*\
     * device aus den reset holen
    \*----------------------------------------------------------------------------------*/
    if(reset_bit != (unsigned int)-1)
        reset_device(reset_bit, UNRESET);
    V->local.Control.Bits.reset        = 1;
    delay(100);
    V->local.Control.Register          = 0;

    /*----------------------------------------------------------------------------------*\
     * clock divider einstellen
    \*----------------------------------------------------------------------------------*/
    clk = GetSystem_Clock(); 
    divisor = clk / vlynq_clock;
#if defined(DEBUG_VLYNQ)
    if(clk / divisor != vlynq_clock) {
        DBG_VLYNQ("Warning: configurated vlynq clock not reached (config %uHz) set %uHz\n", vlynq_clock, clk / divisor);
    }
#endif
    
    V->local.Control.Bits.clkdir       = 1; /* 1 clk from divisor */
    V->local.Control.Bits.clkdiv       = divisor-1; /* clkdiv + 1 = divisor*/

    /*----------------------------------------------------------------------------------*\
     * pruefen ob der Link vorhanden ist
    \*----------------------------------------------------------------------------------*/
    for(count = 0 ; count < OHIO_VLYNQ_INIT_RETRY ; count++) {
        delay(64); /*--- 64 uSekunden warten ----*/
        if(V->local.Status.Bits.link)
            break;
    }
    if(V->local.Status.Bits.link == 0) {
        V->local.Control.Bits.reset = 1;
        reset_device(reset_bit, RESET);
        DebugPrintf("\n<ERROR: vlynq link could not be established>\n");
        return 1;
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int vlynq_init(void) {

    unsigned int reset_bit;
#if defined(VLYNQ_USE_INTERRUPTS)
    unsigned int int_nr, ret;
#endif
    DBG_VLYNQ("[vlynq_init]\n");

    /* Wurde die Vlynqinstanz bereits initialisiert? */
    if( vlynq_config.vlynq == NULL) {
        vlynq_config.vlynq = (volatile struct _vlynq_registers *)VLYNQ0_BASE;
        reset_bit = VLYNQ0_RESET_BIT;

        if(vlynq_startup_link(vlynq_config.vlynq, CONFIG_VLYNQ_SUPPORT_CLK, reset_bit)) {
            vlynq_config.vlynq = NULL;
            return 2;
        } else
            DBG_VLYNQ("[vlynq_init] link active\n");
    }

    return 0; /* success */
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int vlynq_config_memory_windows(volatile struct _vlynq_registers_half *VL, 
        volatile struct _vlynq_registers_half *VR, struct ___vlynq_Rx_Address LocalWindows[], 
        unsigned int LocalWindowCount, unsigned int RemoteTxAddr) {

    unsigned int i;

    VR->Tx_Address = RemoteTxAddr;
    DBG_VLYNQ("Tx_Address=0x%.8x\n", RemoteTxAddr);

    for(i = 0 ; i < LocalWindowCount ; i++) {
        VL->Rx_Address[i] = LocalWindows[i];
        DBG_VLYNQ("Rx_Address=0x%.8x\n", LocalWindows[i].Offset);
        DBG_VLYNQ("Rx_Size=0x%.8x\n\n", LocalWindows[i].Size);
    }
    for( ; i < 4 ; i++) {
        VL->Rx_Address[i].Size   = 0;
        VL->Rx_Address[i].Offset = 0;
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int vlynq_init_link(void) {
    volatile struct _vlynq_registers *V = NULL;
    struct _vlynq_context* context=NULL;

  	context=&vlynq_config;
  	
    if (!context->vlynq)
        return 1;           /*--- wurde nicht erfolgreich initialisiert ---*/

    V = context->vlynq;
          
    DBG_VLYNQ("Remote => Local\n");
    vlynq_config_memory_windows(&(V->local), &(V->remote), 
                                             context->Remote2Local.Windows, 
                                             context->Remote2Local.WindowCount, 
                                             context->Remote2Local.Tx_Address);
        
    DBG_VLYNQ("Local => Remote\n");
    vlynq_config_memory_windows(&(V->remote), &(V->local), 
                                             context->Local2Remote.Windows, 
                                             context->Local2Remote.WindowCount, 
                                             context->Local2Remote.Tx_Address);
    context->is_active = TRUE;

    /*--------------------------------------------------------------------------------------*\
     * ggf. noch diverse Parameter setzen
    \*--------------------------------------------------------------------------------------*/

    DBG_VLYNQ("Startup Vlynq Link\n");

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern unsigned int DATA_SIZE;
extern unsigned int RAM_START;                  /*--- wird vom Linker gesetzt ---*/
extern unsigned int s_vlynq_basic_init;
extern unsigned int e_vlynq_basic_init;
extern unsigned int s_sys_init_cache;
extern unsigned int e_sys_init_cache;
extern unsigned int s_stack_init;
extern unsigned int e_stack_init;

void vlynq_boot_cpu2(void) {

    unsigned int dest, size, src;

    reset_CPU2(0);              /*--- CPU2 aus dem Reset holen ---*/
    delay(2000);                /*--- kurz warten ---*/
    if (!vlynq_init()) {
        vlynq_init_link();    
        if (*((volatile unsigned int *)0xa4000FF8) == 0x24681357) {

            DBG_BOOT("CPU2 is booting from VLYNQ\n");
            /*--- platform_init ist eine Assemblerfunktion in boot_ar7.S, beim Aufruf wird ---*/
            /*--- ein Offset übergeben, dadurch werden die EMIF-Register der CPU2 konfiguriert ---*/
            platform_init_vlynq();      

            src = (unsigned int)&RAM_START;
            src = UNCACHED(src);
            dest = 0xa4000000 + 0x604700;
#if !defined(NDEBUG)
            size = (1<<17);
#else
            size = (unsigned int)&DATA_SIZE;
#endif
            DBG_BOOT("Copy Urlader from 0x%x to 0x%x len %d...\n", src, dest, size);
            memcpy((unsigned char *)dest,(unsigned char *)src, size);       /*--- wir kopieren den Urlader ---*/

            /*--- wir müssen den Cache initialisieren ---*/
            dest = 0xa4000000;
            src  = (unsigned int)&s_vlynq_basic_init;
            size = (unsigned int)&e_vlynq_basic_init-(unsigned int)&s_vlynq_basic_init;
                
            DBG_BOOT("Copy init from 0x%x to 0x%x len %d...\n", src, dest, size);
            memcpy((unsigned char *)dest, (unsigned char *)src, size);

            dest+= size;
            src  = (unsigned int)&s_sys_init_cache;
            size = (unsigned int)&e_sys_init_cache - (unsigned int)&s_sys_init_cache;

            /*--- nun noch sys_init_cache ---*/
            DBG_BOOT("Copy init from 0x%x to 0x%x len %d...\n", src, dest, size);
            memcpy((unsigned char *)dest, (unsigned char *)src, size);

            /*--- nun noch stack_init ---*/
            dest+= size;
            src  = (unsigned int)&s_stack_init;
            size = (unsigned int)&e_stack_init - (unsigned int)&s_stack_init;

            DBG_BOOT("Copy init from 0x%x to 0x%x len %d...\n", src, dest, size);
            memcpy((unsigned char *)dest, (unsigned char *)src, size);

            /*--- copy Startadresse und Magic-key ---*/ 
            *((volatile unsigned int *)0xa4000ffc) = 0xa0000000;    /*--- wir starten im internen RAM ---*/
            *((volatile unsigned int *)0xa4000ff8) = 0xfdb0eca9;    /*--- Magic-Key ---*/
        } else
            DebugPrintf("\nNO CPU detected\n");
    }
}

