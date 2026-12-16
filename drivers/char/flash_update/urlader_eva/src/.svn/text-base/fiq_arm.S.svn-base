/*------------------------------------------------------------------------------------------*\
    Eine optimierte Version des Fast-Irqs
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
  Im SDRAM Fall muss aufgrund eines Fehlers im Memory-Controller 
  (Refresh in Kombination mit Bursts führen zu Datenfehlern) periodisch ein manueller Refresh 
  durchgeführt werden.
 
   SDRAM-Groesse   32 MByte    8 MByte
   Refreshcounter  8192        4096         
  **************************************************************************************  
  Werte wenn Refresh funktioniert, also wenn MPU aus  
  Reloadwert = (2049) - ((64 ms / Refreshcounter) * CPU_Taktdauer)
 
   
  Fall: Refreshcounter= 4096, Taktdauer = 21 ns (48 MHz)
        Reloadwert = 0x513   
  
                 *UBIK2_MC_REFRESH = ( UBIK2_MC_REFRESH_REFEN             |
                                      ( UBIK2_MC_REFRESH_TREFMD)          |
                                      48Mhz/68Mhz: ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
                                      Ansgar: ( 1 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
                                      ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
                                      48Mhz: ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
                                      68Mhz: ( 1 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
                                      Ansgar: ( 3 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
                                      ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
                                      ( 0 << UBIK2_MC_REFRESH_TCHR_SHIFT) |
                                      ( 0x174 << UBIK2_MC_REFRESH_REFCNTR_SHIFT)
                                     );
 
 
  **************************************************************************************  
  Werte wenn MPU an, Refresh wird aus FIRQ gemacht. der Reloadwert wird auf den max. 
  möglichen gesetzt (0x7F1). Höhere Werte würden den Bus komplett blockieren!!
  (Refresh wird immer nur im FIQ Handler an und ausgemacht)
 
                 *UBIK2_MC_REFRESH = (  UBIK2_MC_REFRESH_TREFMD           |
                                        UBIK2_MC_REFRESH_REFEN            | 
                                      48Mhz/68Mhz: ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
                                      Ansgar: ( 1 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
                                      ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
                                      48Mhz: ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
                                      68Mhz: ( 1 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
                                      Ansgar: ( 3 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
                                      ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
                                      ( 0 << UBIK2_MC_REFRESH_TCHR_SHIFT) |
                                      ( 0x7F1 << UBIK2_MC_REFRESH_REFCNTR_SHIFT)
                                     );
  Es gilt weiterhin, das alle 64 ms alle Refreshcounter durchlaufen werden
  PeriodTime: Zeit zwischen 2 periodischen des Aufrufen (in ms)
  RefreshCounter: s.o,
  CPU_Taktdauer: s.o. (21 ns bei 48 MHz)
  Code_Takt:  Taktanzahl für Loopdurchlauf - 4 bei ARM, 6 bei THUMB  
 
  Die daraus resultiernde Latenz beträgt dann in etwa:
  Latency = (LOOP_COUNT * Code_Takt + 8) * CPU_Taktdauer
 
  aktuelles Beispiel: (in Capiterm mit SmartCalc (float an!) direkt ausführbar! CPU-Takt in us bei 48 MHz)

    RefreshCounter=4096
    Code_Takt=4
    PeriodTime=.125
    CPU_Taktdauer=21e-3
    TaktLineRefresh = 11;
    LOOP_COUNT = ((TaktLineRefresh * RefreshCounter) / Code_Takt) / (64/ PeriodTime)
    Latency = (LOOP_COUNT * Code_Takt + 8) * CPU_Taktdauer

  LOOP_COUNT = 22.000000 (ARM)
  Latency    =  2.016000 us
\*------------------------------------------------------------------------------------------*/

#define REFRESH_LOOP_COUNT    22

/*------------------------------------------------------------------------------------------*\
    FastInterrupt verwendet vorinitialisierte banked Register 
    also hier initialisieren
\*------------------------------------------------------------------------------------------*/

        .globl FastInterrupt_Init
FastInterrupt_Init:
        MOV     a1, #0xd1       @Mode  = CPU_MODE_FIRQ | CPU_DISABLE_IRQ | CPU_DISABLE_FIRQ;
        MSR     CPSR_c,a1      @ -> ab jetzt banked Register v5,v6,v7,fp,ip initialisierbar

#if 0   /*--- wird im Urlader nicht benötigt ---*/
        LDR     v5, =FIXVAL_REG_SHADOW
        ADD     v5, v5, #4    @ Pointer auf FIXVAL_REG_SHADOW.r[1]
#ifdef USE_PCM_SYNTH
        LDR     v6, =g_revbyte
#else
        LDR     v6, =SinPCMtab320
#endif /*--- #ifdef USE_PCM_SYNTH ---*/
#endif /*--- #if 0 ---*/   /*--- wird im Urlader nicht benötigt ---*/
        MOV     v7, #0
        MOV     fp, #0

@ //         MOV       ip, #0

        MOV     r1,#0xd3       @Mode  = CPU_MODE_SVC | CPU_DISABLE_IRQ | CPU_DISABLE_FIRQ; 
        MSR     CPSR_c,r1      @wieder im SVC-Mode 
        BX      lr

/*------------------------------------------------------------------------------------------*\
    optimierte FastInterrupt Refresh + SDRAM
\*------------------------------------------------------------------------------------------*/
        .globl FastInterrupt_Function
FastInterrupt_Function:
        STMDB   sp!,{a1}        @ Save a1 on temporary Firq-stack

#if 0   /*--- wird im Urlader nicht benötigt ---*/
#ifndef USE_PCM_SYNTH

/*------------------------------------------------------------------------------------------*\
  PCM-Part des FIRQ's
\*------------------------------------------------------------------------------------------*/
FastIrq_Pcm:
        LDR     ip, =g_dtmf_clip
        LDR     a1, [ip,#0]             
        CMP     a1, #0              @  if(g_dtmf_clip[FIX_V23_IDX].ctr) {
        LDREQ   a1, [ip,#8]             
        CMPEQ   a1, #0              @ if(g_dtmf_clip[FIX_DTMF_IDX].ctr) {
        BEQ     FastIrq_Next
FastIrq_DTMF:
        STMDB   sp!,{a2-a4,lr}      @ Save a3-a4 on temporary Firq-stack
		LDR     a1, =pcm_write_dtmf @ pcm_write_dtmf()   
        MOV     lr, pc
        BX      a1	

        LDMIA   sp!,{a2-a4,lr}      @}
FastIrq_Next:
        LDR     a1, [v5]            @ a1=FIXVAL_REG_SHADOW.r[1] 

        LDRB    ip, [v7, v6]        @ ip = SinPCMtab[g_next_default_tone]; -> nur unteres Byte !!!
        ADD     v7, v7, #17         @ g_next_default_tone += 17 
        CMP     v7,#320             @ if(g_next_default_tone >= 320)
        SUBCS   v7,v7,#320          @ g_next_default_tone -=320

        BIC     a1,a1,#0xff
        ORR     a1,a1,ip            @ FIXVAL_REG_SHADOW.r[1] = (FIXVAL_REG_SHADOW.r[1] & ~0xFF) | FIXVAL_REG_SHADOW.b.DEFAULT_TONE 

        LDRB    ip, [fp,v6]         @ ip = SinPCMtab[g_special_default_tone];
        ADD     fp, fp, #18         @ g_next_special_tone += 18 
        CMP     fp,#320             @ if(g_next_special_tone >= 320)
        SUBCS   fp,fp,#320          @     g_next_special_tone -=320

        BIC     a1,a1,#0xff00
        ORR     a1,a1,ip,LSL #8     @ FIXVAL_REG_SHADOW.r[1] = (FIXVAL_REG_SHADOW.r[1] & ~0xFF00) | FIXVAL_REG_SHADOW.b.SPECIAL_TONE 


/*------------------------------------------------------------------------------------------*\
  FIXVAL_REG2 = 0x48006074 + 4
\*------------------------------------------------------------------------------------------*/
		MOV		ip, #0x48000000
		ORR		ip, ip, #0x6000 
        STR     a1, [ip,#0x78]      @ FIXVAL_REG[1] =FIXVAL_REG_SHADOW.r[1] /*--- loescht ISDNSOF ---*/

#else /*--- #ifndef USE_PCM_SYNTH ---*/
                                    @ version mit dig. Oszillator
        STMDB   sp!,{a2-v4,lr}
        LDR     ip, =pcm_write_dtmf
        MOV     lr, pc
        BX      ip

/*------------------------------------------------------------------------------------------*\
  PCM-Part des FIRQ's
\*------------------------------------------------------------------------------------------*/
FastIrq_Pcm:
        /*--- Inhalt des Shadow-Registers Byte noch nicht mit byteweiser Umkehrung der Bitreihenfolge ---*/ 
        LDR     v1,[v5]             
        @ Byte 0
        AND     v2,v1,#0xff
        LDRB    v3,[v6,v2]
        MOV     v4,v3
        @ Byte 1
        AND     v2,v1,#0xff00
        LDRB    v3,[v6,v2, LSR #8]
        ORR     v4,v4,v3,LSL #8
        @ Byte 2 
        AND     v2,v1,#0xff0000
        LDRB    v3,[v6,v2, LSR #16]
        ORR     v4,v4,v3,LSL #16
        @ Byte 3
        AND     v2,v1,#0xff000000
        LDRB    v3,[v6,v2, LSR #24]
        ORR     v4,v4,v3,LSL #24

WriteFixValues:
        MOV		ip, #0x48000000
		ORR		ip, ip, #0x6000 
        STR     v4, [ip,#0x78]              @ FIXVAL_REG[1] =FIXVAL_REG_SHADOW.r[1] /*--- loescht ISDNSOF ---*/

        LDMIA   sp!, {a2-v4,lr}

#endif /*--- #ifndef USE_PCM_SYNTH ---*/
#endif /*--- #if 0 ---*/   /*--- wird im Urlader nicht benötigt ---*/

/*------------------------------------------------------------------------------------------*\
  der Refresh-Part für SDRAM
\*------------------------------------------------------------------------------------------*/
        MOV     a1, #-1
        MOV     ip, #0x48000000             @
		ORR		ip, ip, #0x6000 
        STR     a1, [ip,#0x78]              @ FIXVAL_REG[1] =FIXVAL_REG_SHADOW.r[1] /*--- loescht ISDNSOF ---*/

        MOV     ip, #0x48000000             @
        LDR     a1, [ip,#0x24]              @
        CMP     a1, #0                      @ if ((*UBIK2_MC_REFRESH != 0) 
        BEQ     FastIrq_Exit
        TSTS    a1, #0x800000				@     && ((*UBIK2_MC_REFRESH & UBIK2_MC_REFRESH_REFEN) == 0)) {
        BNE     FastIrq_Exit

/*------------------------------------------------------------------------------------------*\
  RAM_REFRESHAGGRESSIV_VALUE = 
 	0x8007F6 == ((1 << 23) | (0 << 20) | (0 << 18) | (0 << 16) | (0x7F6 << 0))
\*------------------------------------------------------------------------------------------*/
		MOV		a1, #0x800000				@ UBIK2_MC_REFRESH_REFEN 
FastIrq_ForceCachingNext:
        STRNE   a1,[ip,#0x24]               @ *UBIK2_MC_REFRESH = RAM_REFRESHAGGRESSIV_VALUE  
        MOVNE   a1, #REFRESH_LOOP_COUNT     @ LOOP_COUNT 
FastIrq_LoopCount:
        SUBNES    a1,a1,#1                  @ 1 Takt
        BNE     FastIrq_LoopCount           @ 3 Takte
        CMP     a1, #0
		ORR		a1, a1, #0x0700				@ RAM_REFRESHAGGRESSIV_VALUE = 10(11?) Takte
		ORR		a1, a1, #0x00F6				@ 
        STREQ   a1,[ip,#0x24]               @ *UBIK2_MC_REFRESH = RAM_REFRESHAGGRESSIV_VALUE & ~UBIK2_MC_REFRESH_REFEN   
        BNE     FastIrq_ForceCachingNext    @ }
FastIrq_Exit:
        LDMIA   sp!, {a1}
        SUBS    pc,lr,#4

