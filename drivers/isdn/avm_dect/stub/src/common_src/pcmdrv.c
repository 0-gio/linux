/****************************************************************************
 * control of PCM channel via GenDSP
\****************************************************************************/

/*=============================================================================*/
/*  Include files                                                              */
/*=============================================================================*/
#if defined ( SC14488)
    #define STUB_DEBUG_PCMDRV
#endif

#include <rtxdef.h>
#include <iError.h>
#include <kernel.h>
#ifdef  RTX_EAI_SUPPORT
  #include <iRtxEai.h>
#endif

#include <projcfg.h>
#include <portdef.h>
#include <interrup.h>
#include <stdio.h>
#include <string.h>
#include <ipcm.h>
#include <ipcmdrv.h>
#include <dspcfg.h>
#include <serial.h>

#include <Dsp_dat.h>
#include <eedef.h>

#if (AVM_PCM_PORT != 1)
#error PCM1 implemented only
#endif
/* #if (DSP_HWREGCTRL_ENABLE != 1) */
/* #error usage of DSP_HWREGCTRL_ENABLE required */
/* #endif */
#if !defined(SC14434) && !defined(SC14480) && !defined(SC14488) && !defined(SC14441)
#error for SC14434/SC14480/SC14488 only
#endif
#if !defined(NDEBUG) && defined(RTX_EAI_SUPPORT)
#define DEBUG_PCMDRV
#endif
#ifdef USE_PCM_TRANSFER_COUNT
#define LENGTH_POSITION 2
#else
#define LENGTH_POSITION 1
#endif
extern uint16 FreeRunCounterHigh, FreeRunCounter;

/*=============================================================================*/
/*  Local declarations : macro's and descriptors                               */
/*=============================================================================*/
/*=============================================================================*/
/*  Local Function Prototypes                                                  */
/*=============================================================================*/

/*=============================================================================*/
/*  Local declarations : variables                                             */
/*=============================================================================*/
volatile static int lock_int = 0;
#ifdef USE_PCM_TRANSFER_COUNT
    uint16 rx_cnt = 0;
#endif


/*=============================================================================*/
/*  Function declarations                                                      */
/*=============================================================================*/

#if defined(SC14434)
/*-------------------------------------------------------------------------------------*\
 * The GenDSP must be switched on before PCM interface.
 * port: PCM 0/1
 * channel 0..3/0..1
 * up_down: 0 == power down
\*-------------------------------------------------------------------------------------*/
static pcm_power_up_down( uint16 port, uint16 channel, int up_down ) @ "LOWLEVELINIT"
{
    uint16 bit;

    ERROR_ASSERT( port < 2 );
    if ( port == 0 )
    {
        ERROR_ASSERT( channel < 4 );
        if ( channel == 0 )
            bit = CH10_PD;
        else if ( channel == 1 )   
            bit = CH11_PD;
        else if ( channel == 2 )   
            bit = CH12_PD;
        else 
            bit = CH13_PD;
    }
    else
    {
        ERROR_ASSERT( channel < 2 );
        if ( channel == 0 )
            bit = CH20_PD;
        else 
            bit = CH21_PD;
    }
    if ( up_down )
    {
        DSP_CTRL2_REG &= ~bit;
    }
    else
    {
        DSP_CTRL2_REG |= bit;          /* set power down bit */ 
    }
}
#endif

#if defined(SC14480) || defined(SC14488) || defined(SC14441)
uint8 ee_id_mode;
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcmdrv_hw_init( void ) @ "LOWLEVELINIT"
{
#if defined(SC14434)
    uint16 chn;

    P3_MODE_REG &= ~(( 0x03 << 3 ) | ( 0x03 << 5 ) | ( 0x03 << 7 ) | ( 0x3 << 9 ));
    P3_MODE_REG |= ( 0x03 << 3 ) | ( 0x02 << 5 ) | ( 0x01 << 7 ) | ( 0x2 << 9 );
    /* set port 3 for pcm usage */ 
    /* PORT 3          3            4                 5             6     */ 
    /*                 CLK          DOUT push pull    DIN           FSC   */ 
    /*                3/4==11        5/6==1x         7/8==01         9/10==1x   */ 
#if defined(AVM_PCM_MASTER)
    P3_DIR_REG |=  ( 1 << 3 ) |    ( 1 << 4 )                    | ( 1 << 6 );   /* outputs */ 
    P3_DIR_REG &=                                  ~( 1 << 5 );                  /* input */ 
    PCM10_CTRL_REG |= ( 1 << 1 ) | 1 ; /* 16 bit transparent | master */ 
    DSP_CTRL2_REG &= ~( 1 << 3 );  /* DSP_PCM_SYNC */ 
    PCM11_CTRL_REG = ( 1 << 13 ) | ( 1 << 15 );  
#else
    P3_DIR_REG |=                  ( 1 << 4 )                                ;   /* outputs */ 
    P3_DIR_REG &=~(( 1 << 3 ) |                    ( 1 << 5 )    | ( 1 << 6 ));  /* input */ 
    PCM10_CTRL_REG |= ( 1 << 1 ) | 0 ; /* 16 bit transparent | slave */ 
    DSP_CTRL2_REG |= ( 1 << 3 );  /* DSP_PCM_SYNC */ 
    PCM11_CTRL_REG = ( 1U << 15 );  /* FSC starts with bit 0 */ 
#endif
    for ( chn=0; chn<N_PCM_CTRL_CHNS; chn++ )
    {
        pcm_power_up_down( AVM_PCM_PORT-1, chn, 1 );
    }
    for ( ; chn<N_PCM_CHANNELS; chn++ )
    {
        pcm_power_up_down( AVM_PCM_PORT-1, chn, 1 );
    }
#if defined(USE_PCM_PORT_2)
    P5_MODE_REG &= ~(( 0x3 << 8 ) | ( 0x3 << 6 ) | ( 0x3 << 10 ));
    P5_MODE_REG |= (( 0x2 << 8 ) | ( 0x2 << 6 ) | ( 0x3 << 10 ));
    P5_DIR_REG |=  ( 1 << 3 ) | ( 1 << 4 ) | ( 1 << 5 );
    PCM20_CTRL_REG |= ( 1 << 1 ); 
    PCM21_CTRL_REG |= ( 1 << 15 ); 
    DSP_CTRL2_REG &= ~(( 1 << 12 )|( 1 << 13 ));  /* aus dem power down */ 
#endif

#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    if (( ee_id_mode = EepromReadByte( EE_ID_MODE )) & 0x04 )
    {  /* P[0] auf open drain, shared UART f�r WASP benutzbar machen */
        PAD_CTRL_REG |= 0x4; // P0[0-1] is forced to open drain
    }

    if ( ee_id_mode & 0x01 )
    {  /* master mode, 6 chn */ 

        /* PCM_CLK -> 1024 kHz, (at PLL_CLK_82944) */ 
        CLK_PCM_DIV_REG = 0;
#ifdef USE_SIGMA_DELTA
        CLK_PCM_DIV_REG |= 0x80;   /* PCM_CLK_SEL 0b01 -> DIV2_CLK */ 
#else
        CLK_PCM_DIV_REG |= 0x100;   /* PCM_CLK_SEL = 0b10 -> DIV1_CLK */ 
#endif
        CLK_PCM_DIV_REG |= 81;      /* PCM_DIV */ 

/* #if defined(SC14488) */
        CLK_PCM_DIV_REG |= 9 << 9;  /* PCM_STEP */ 
/* #endif */

        CLK_CODEC_REG &= ~0x300;    /* 00 = 1x frequency set by CLK_PCM_DIV_REG[PCM_DIV] */ 
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
        if ( ee_id_mode & 0x08 ) {
            CLK_CODEC_REG |=  0x200;  /* CLK_PCM = 2 x PCM_DIV-Clk. */ 
        }
#endif
        CLK_CODEC_REG |= 1 << 14;   /* CLK_PCM_EN */ 

        /* setup port functions: P2[0]: ECZ1->NRINGA, P2[1]: ECZ2->NRINGB */ 
        P2_MODE_REG &= ~(( 0x03 << 2 )|( 0x03 << 0 )); 
        P2_MODE_REG |= ( 0x01 << 2 )|( 0x01 << 0 ); 
        SET_DIR_REG( P2_DIR_REG, 0, Px_DIR_OUTPUT );
        SET_DIR_REG( P2_DIR_REG, 1, Px_DIR_OUTPUT );
        PAD_CTRL_REG &= ~RSBIT6;
        PAD_CTRL_REG &= ~RSBIT7;
        /* setup port for OFFHOOK (AB1_OFFHOOK) P3(6) */ 
        P3_MODE_REG &= ~( 0x03 << 2*6 );
        SET_DIR_REG( P3_DIR_REG, 6, Px_DIR_INPUT_PULL_UP );
        CODEC_TONE_REG_bit.RNG_PR_DIS = 1;
        /* setup port for EN48V (AB1_BOOST) P3(5) */ 
        P3_MODE_REG &= ~( 0x03 << 2*5 );/* P3_OUT_DATA_REG */ 
        SET_DIR_REG( P3_DIR_REG, 5, Px_DIR_OUTPUT );
        /* setup port for RINGp P3(7) */ 
        P3_MODE_REG &= ~( BIT14 + BIT15 ); /* clear BIT 14,15 */ 
        P3_MODE_REG |= BIT14;/* set Analog mode RINGp on P3[7] */ 
        SET_DIR_REG( P3_DIR_REG, 7, Px_DIR_OUTPUT );
        /* P3_DATA_REG |= BIT5; */
        CODEC_TONE_REG_bit.RNG_PD = 1;

#ifdef USE_CLASSD_INPUT
        /* POTS_RX -> PAOUTN */ 
        P3_MODE_REG &= ~( BIT1 | BIT0 );  /* */ 
        P3_MODE_REG |= BIT0; /* PAOUTn */ 
        P3_MODE_REG &= ~( BIT3 | BIT2 );
        P3_MODE_REG |= BIT2;   /* PAOUTp */ 
        P3_DIR_REG &= ~( BIT1 | BIT0 );  /* input mode, resistors disabled */ 
        P3_DIR_REG &= ~( BIT3 | BIT2 );  /* input mode, resistors disabled */ 

        CLASSD_CTRL_REG |= 0x1;
        CLASSD_CTRL_REG |= 1 << 12;
        CLASSD_CTRL_REG |= 1 << 14;
        CLASSD_CTRL_REG |= (( unsigned short )( 1 )) << 15;

        CLASSD_MIC2_REG_bit.MIC2_AD_ON          = 1;
        CLASSD_MIC2_REG_bit.MIC2_PAOUT          = 0;
        CLASSD_MIC2_REG_bit.MIC2_PAOUT_GAIN     = 0;
        CLASSD_MIC2_REG_bit.MIC2_PAOUT_PSRR     = 0;
        CLASSD_MIC2_REG_bit.PAOUT_INPUT         = 1;  /* use PAOUT as microphone input */ 

        CODEC_MIC2_REG_bit.MIC2_PD              = 0;
        CODEC_MIC2_REG_bit.MIC2_MUTE            = 0;
        CODEC_MIC2_REG_bit.MIC2_OFFCOM_SG       = 0;
        CODEC_MIC2_REG_bit.MIC2_OFFCOM_ON       = 0;
        CODEC_MIC2_REG_bit.MIC2_GAIN            = 0;
        /* NOTE: in Datasheet SC14441, APRIL 2, 2010 V0.52 NMUX/PMUX connections to PAOUTn/PAOUTp are wrongly drawn, PAOUTn->NMUX, PAOUTp->PMUX */ 
        /* PAOUTN and PAOUTP to MIC2 because CLASSD-output causes offset on both pins */ 
        CODEC_MIC2_REG_bit.MIC2_PMUX            = 0x4;
        CODEC_MIC2_REG_bit.MIC2_NMUX            = 0x4;  

        CODEC_MIC2_REG_bit.MIC2_CADJ            = 0x1;

        /* POTS_VREF -> VREFP */ 
        /* POTS_OFHK -> P1[2] */
        P1_DIR_REG &= ~( BIT5 | BIT4 );
        P1_MODE_REG |= BIT0; /* PAOUTn */ 
    
    /* POTS_CS -> P0[4] */ 
    /* POTS_SCLK -> P0[5] */ 
    /* POTS_DIN -> P0[6] */ 
    /* POTS_DOUT -> P0[7] */ 
#endif
        /* configure AD-Codec analog input */
        CODEC_MIC_REG_bit.MIC_MODE          = 0x01; /* MICp single ended. MICn disabled; High impedance */ 
        CODEC_MIC_REG_bit.MIC_PD            = 0; 
        CODEC_MIC_REG_bit.MIC_MUTE          = 0;
        CODEC_MIC_REG_bit.MIC_GAIN          = 0;
        CODEC_MIC_REG_bit.MIC_OFFCOM_SG     = 0;
        CODEC_MIC_REG_bit.MIC_OFFCOM_ON     = 0;
        CODEC_MIC_REG_bit.DSP_CTRL          = 0;
        CODEC_MIC_REG_bit.MICH_ON           = 0;
        CODEC_MIC_REG_bit.MIC_CADJ          = 1;

        /* configure codec DA analog out,  */ 
        CODEC_LSR_REG_bit.LSRP_MODE             = 0;
        CODEC_LSR_REG_bit.LSRN_MODE             = 3; /* single ended mode */ 
        CODEC_LSR_REG_bit.LSRN_PD               = 0;
        CODEC_LSR_REG_bit.LSREN_SE              = 1;
#if 1 /*--- defined (SC144441) ---*/
        CODEC_LSR_REG_bit.LSRP_MODE             = 2;
        CODEC_LSR_REG_bit.LSRN_MODE             = 2;
        CODEC_LSR_REG_bit.LSRN_PD               = 0;
        CODEC_LSR_REG_bit.LSREN_SE              = 0;
        CODEC_LSR_REG_bit.LSRP_PD               = 0;
        CODEC_LSR_REG_bit.LSRATT                = 1;
#else
        CODEC_LSR_REG_bit.LSRP_PD               = 1;    // power down for (-)amplifier
        CODEC_LSR_REG_bit.LSRATT                = 1;    // attenuation 0 dB
#endif
        CODEC_VREF_REG_bit.VREF_PD              = 0;
        CODEC_VREF_REG_bit.VREF_FILT_PD         = 0; 
        CODEC_VREF_REG_bit.VREF_FILT_CADJ       = 1;
        CODEC_VREF_REG_bit.VREF_INIT            = 1;  /* is later set to 0 */ 
        CODEC_VREF_REG_bit.AMP1V5_PD            = 0;
        CODEC_VREF_REG_bit.VREF_BG_PD           = 0;
        CODEC_VREF_REG_bit.BIAS_PD              = 0;
        CODEC_VREF_REG_bit.AGND_LSR_PD          = 0;
        CODEC_VREF_REG_bit.REFINT_PD            = 0;

        /* set port 2 for pcm usage 2.2=CLK 2.3=DI 2.4=DOUT 2.5=FSC  */ 
        /* PORT 2.         2            3                4              5     */ 
        /*                 CLK          DIN              DOUT           FSC   */ 
        P2_MODE_REG &= ~(( 0x03 << 4 ) | ( 0x03 << 6 ) | ( 0x03 << 8 ) | ( 0x3 << 10 ));
        P2_MODE_REG |= ( 0x01 << 4 ) | ( 0x01 << 6 ) | ( 0x01 << 8 ) | ( 0x1 << 10 );

        SET_DIR_REG( P2_DIR_REG, 2, Px_DIR_OUTPUT );
        SET_DIR_REG( P2_DIR_REG, 3, Px_DIR_INPUT );
        SET_DIR_REG( P2_DIR_REG, 4, Px_DIR_OUTPUT );
        SET_DIR_REG( P2_DIR_REG, 5, Px_DIR_OUTPUT );

        DspRegBank1->DSP_MAIN_SYNC1_REG &= ~PCM_SYNC;  /* 8 kHz */ 

        DspRegBank1->DSP_PCM_CTRL_REG = DSP_PCM_CTRL_PCM_MASTER;  /* master mode */ 
        /* DspRegBank1->DSP_PCM_CTRL_REG &= ~DSP_PCM_SYNC;         [+ Count enable upon PCM_FSC rising edge +]  */

        /* length of PCM_FSC equal to 1 data bit */ 
        /* DspRegBank1->DSP_PCM_CTRL_REG &= ~FSC0LEN_BITS;             [+ 1 bit FSC +]  */
        DspRegBank1->DSP_PCM_CTRL_REG |= DSP_PCM_CTRL_PCM_FSC0LEN_1;/*  */ 
        /* PCM_FSC starts at the same time as MSB bit */ 
        /* DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_FSC0DEL; */
        /* out in open-drain mode */ 
        DspRegBank1->DSP_PCM_CTRL_REG |= PCM_PPOD; 
        /* see SC14488.pdf note 69 */ 
        PAD_CTRL_REG |= RSBIT5;                       /* forces P2[3-4] to open drain/disabled pull-up */ 
        PAD_CTRL_REG |= RSBIT4;                       /* forces P2[2,5] to open drain/disabled pull-up */ 
        /* PCM_CLK Rising edge */ 
        /* DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_CLKINV; */
        /* DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_FSCINV;  */
#ifdef SC14441
        if ( ee_id_mode & 0x08 ) {
            DspRegBank1->DSP_PCM_CTRL_REG |= PCM_CLK_BIT;
        }
#endif
        /* DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_CH0_DEL;   [+ no delay +]  */
        /* DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_FSC0LEN48;    */

        DIP_CTRL2_REG |= 1 << 8;    /* FIXME: was macht das? */ 

        DspRegBank1->DSP_PCM_CTRL_REG |= DSP_PCM_CTRL_PCM_EN; 

    }
    else
    {  /* slave mode, 4 chns */ 
        /* set port 2 for pcm usage 2.2=CLK 2.3=DI 2.4=DOUT 2.5=FSC  */ 
        /* PORT 2.         2            3                4              5     */ 
        /*                 CLK          DIN              DOUT           FSC   */ 
        P2_MODE_REG &= ~(( 0x03 << 4 ) | ( 0x03 << 6 ) | ( 0x03 << 8 ) | ( 0x3 << 10 ));
        P2_MODE_REG |= ( 0x01 << 4 ) | ( 0x01 << 6 ) | ( 0x01 << 8 ) | ( 0x1 << 10 );

        SET_DIR_REG( P2_DIR_REG, 2, Px_DIR_INPUT );
        SET_DIR_REG( P2_DIR_REG, 3, Px_DIR_INPUT );
        SET_DIR_REG( P2_DIR_REG, 4, Px_DIR_OUTPUT );
        SET_DIR_REG( P2_DIR_REG, 5, Px_DIR_INPUT );

        DspRegBank1->DSP_MAIN_SYNC1_REG &= ~PCM_SYNC;  /* 8 kHz */ 

        DspRegBank1->DSP_PCM_CTRL_REG &= ~DSP_PCM_CTRL_PCM_MASTER;  /* slave mode */ 

        DspRegBank1->DSP_PCM_CTRL_REG |= DSP_PCM_SYNC;         /* Count enable upon PCM_FSC rising edge */ 

        /* length of PCM_FSC equal to 1 data bit */ 
        DspRegBank1->DSP_PCM_CTRL_REG &= ~FSC0LEN_BITS;             
        DspRegBank1->DSP_PCM_CTRL_REG |= DSP_PCM_CTRL_PCM_FSC0LEN_1;
        /* PCM_FSC starts at the same time as MSB bit */ 
        DspRegBank1->DSP_PCM_CTRL_REG |= PCM_FSC0DEL;
        /* out in open-drain mode */ 
        DspRegBank1->DSP_PCM_CTRL_REG |= PCM_PPOD; 
        /* see SC14488.pdf note 69 */ 
        PAD_CTRL_REG |= RSBIT5;                       /* forces P2[3-4] to open drain/disabled pull-up */ 
        PAD_CTRL_REG |= RSBIT4;                       /* forces P2[2,5] to open drain/disabled pull-up */ 
        /* PCM_CLK Rising edge */ 
        DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_CLKINV;
        DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_FSCINV; 
        DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_CLK_BIT; 
        DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_CH0_DEL;  /* no delay */ 
        DspRegBank1->DSP_PCM_CTRL_REG &= ~PCM_FSC0LEN48;   

        DIP_CTRL2_REG |= 1 << 8;    /* FIXME: was macht das? */ 

        DspRegBank1->DSP_PCM_CTRL_REG |= DSP_PCM_CTRL_PCM_EN; 
    }
#endif
#if 0
#ifdef USE_SIGMA_DELTA  /* FIXME: still used? */ 
    /* Codec DA sample clock to loudspeaker == 32 kHz, see 18.8 */
    DspRegBank1->DSP_MAIN_SYNC1_REG &= ~DSP_MAIN_SYNC1_DA_LSR_SYNC;
    DspRegBank1->DSP_MAIN_SYNC1_REG |= BIT11;
    DspRegBank1->DSP_MAIN_SYNC1_REG &= ~( 0x3 << 2 );
    DspRegBank1->DSP_MAIN_SYNC1_REG |= 0x02 << 2;  /* BIT2/3 = 01 */ 
#endif
#endif

#if defined(SC14441)
DspRegBank1->DSP_AUX_REG = DSP_AUX_REG_CR16_SHRA;
#endif
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcmdrv_init( void ) @ "LOWLEVELINIT_2"
{
    /* pcmdrv_hw_init(); */
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcmdrv_tx_int_handler( void )
{
    DspParamBufferType *p_buf = ( DspParamBufferType * ) &(gp_pcm_tx_buf->Buffer); /* der Buffer ist hier nicht volatile */ 
#if !defined(NDEBUG)
    if ( p_buf->ReadPtr == p_buf->BufferSize || p_buf->WritePtr == 0 )
    {   /* wiederholter Interrupt */ 
#ifdef STUB_DEBUG_PCMDRV
        PRINTF( "invalid interrupt: %d %d\n", p_buf->WritePtr, p_buf->ReadPtr );
#endif // ifdef STUB_DEBUG_PCMDRV
        return ;
    }
#endif
    p_buf->ReadPtr = p_buf->BufferSize; 
    p_buf->WritePtr = 0;                         /* freigeben dieses Buffers zum Schreiben */ 
}

/*-------------------------------------------------------------------------------------*\
 * RX
\*-------------------------------------------------------------------------------------*/
DspPcmBufferTypeTx volatile *gp_buf_rx = &DspBufferRx0;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcmdrv_rx_int_handler( void )
{
    uint16 cs, i;
    uint8 *p_data;
    static uint16 ucIrqCnt = 0;
    uint16 cnt = 0;

#if defined(SC14480) || defined(SC14488) || defined(SC14441)
#ifndef NO_PCM_DEBUG
    if ( DspBufferRxBufferOverrunCntr.Out != g_pcm_status.n_rx_buffer_overruns )
    {
#ifdef STUB_DEBUG_PCMDRV
        PRINTF( "error: Buffer overrun: %u\n", DspBufferRxBufferOverrunCntr.Out );
#endif // ifdef STUB_DEBUG_PCMDRV
        g_pcm_status.n_rx_buffer_overruns = DspBufferRxBufferOverrunCntr.Out;
    }
#endif
#endif
    ucIrqCnt++;
    for (;;)
    {
        if (( gp_buf_rx->Buffer.Mode & 0x8000 ) == 0x8000 )
        {  /* buffer overflow */ 
#if defined(USE_PCM_STATUS)
             g_pcm_status.n_rx_overflows++;
#endif
#ifdef STUB_DEBUG_PCMDRV
            PRINTF( "error: rx_overflow: %x %x %x\n", &gp_buf_rx->Buffer, gp_buf_rx->data[0], gp_buf_rx->Buffer.WritePtr );
#endif // ifdef STUB_DEBUG_PCMDRV
            gp_buf_rx->data[0] = 0;
            gp_buf_rx->Buffer.WritePtr = 1;
            gp_buf_rx->Buffer.Mode &= ~0x8000;
        }
#pragma diag_suppress=Pa082
        else if ((gp_buf_rx->Buffer.WritePtr > 1) && (gp_buf_rx->Buffer.WritePtr > gp_buf_rx->data[0])/*gp_buf_rx->Buffer.ReadPtr != 0 */)
        {   /* mehr als Längenwort geschrieben ( > 0 ) &&  alle Worte der Mail geschrieben */ 
#ifdef USE_PCM_TRANSFER_COUNT
            //PRINTF("(%d) new message %d -> ", ucIrqCnt, gp_buf_rx->data[1]);
            if((rx_cnt + 1) != gp_buf_rx->data[1])
            {
#ifdef STUB_DEBUG_PCMDRV
                PRINTF( "\n");
#endif // ifdef STUB_DEBUG_PCMDRV
                // PRINTF("ERROR: MESSAGE %d lost\n", rx_cnt + 1);
                g_pcm_status.n_lost_messages++;
            }
            rx_cnt = gp_buf_rx->data[1];
#endif
            //DUMP_MAIL( "STUB RX: ", gp_buf_rx->data, gp_buf_rx->data[0] * 2 + 2 );
            /* buffer gefüllt */
            if ( gp_buf_rx->data[0] < 3 || ( gp_buf_rx->data[0] * 2 < gp_buf_rx->data[LENGTH_POSITION] + 4 + 2))
#pragma diag_default=Pa082
            {   /* discard invalid buffers */ 
#if defined(USE_PCM_STATUS)
                 g_pcm_status.n_rx_len_errors++;
#endif
#ifdef STUB_DEBUG_PCMDRV
                PRINTF( "invalid frm_len 0x%x\n", gp_buf_rx->data[0]);
#endif // ifdef STUB_DEBUG_PCMDRV
                goto NEXT_BUFFER;
            }
            /* checksum += bytes  */ 
            cs = 0;
            p_data = ( uint8 * ) &gp_buf_rx->data[LENGTH_POSITION];
            for ( i=0; i<gp_buf_rx->data[LENGTH_POSITION] + 4; i++ )
                cs += *p_data++;
            if ( cs == *(( uint16 *) p_data ))
            {  /* einqueuen ohne checksum */ 
                p_data = ( uint8 * ) &gp_buf_rx->data[LENGTH_POSITION];
                if ( ! g_pcmdrv_up )
                {
                    g_pcmdrv_up = 1;
                    pcm_send_startup( );
                }
#if defined(CHECK_PHASE_INFO_REG)
                
                if ( check_phase_info_reg_active == 0 )    /* nach 1. empf. Mail Phase überwachen */ 
                {
                    check_phase_info_reg_active = 1;

#if defined (SC14434)
                    phase_info_reg_0 = PHASE_INFO_REG; 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
                    phase_info_reg_0 = DspRegBank1->DSP_PHASE_INFO_REG;
#else
                    #error SiTel Chip not handled
#endif
                }
#endif
#if defined(USE_PCM_STATUS)
                g_pcm_status.n_rx++;
#endif
                /* DUMP_MAIL( "RX: ", p_data, len ); */
                SendMailRaw(( uint8 * ) p_data);

            }
            else
            {
#if defined(USE_PCM_STATUS)
                 g_pcm_status.n_rx_cs_errors++;
#endif
#ifdef STUB_DEBUG_PCMDRV
                 PRINTF("checksum error: calculated[0x%x] received[0x%x]\n", cs , *((uint16*)p_data));
                 PRINTF( "[0x%x:0x%x](%u) rx checksum error: [%*B], rx: %u, phase_info_reg: 0x%x\n",
                         FreeRunCounterHigh, FreeRunCounter,
                         gp_buf_rx == &DspBufferRx0 ? 0 : 
                         gp_buf_rx == &DspBufferRx1 ? 1 : 
                         gp_buf_rx == &DspBufferRx2 ? 2 :
                         gp_buf_rx == &DspBufferRx3 ? 3 : 0xff,
                         ( uint16 ) 7, ( uint8 * ) &gp_buf_rx->data[0], 
                         g_pcm_status.n_rx, 
#if defined(SC14434)
                         PHASE_INFO_REG 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
                         DspRegBank1->DSP_PHASE_INFO_REG 
#else
#error SiTel Chip not handled
#endif
                         );
#endif // ifdef STUB_DEBUG_PCMDRV
#if defined(CHECK_PHASE_INFO_REG)
                CHECK_PHASE_INFO_REG( );
#endif
            }
            /* gp_buf_rx->Buffer.WritePtr = 0;  */
            gp_buf_rx->Buffer.ReadPtr = 0; 
        }
        else
        {
            /* found empty buffer, so leav the loop  */
            break;
        }
NEXT_BUFFER:
        /* hier sind Daten oder Fehler im aktuellen Buffer gefunden worden -> buffer freigeben */ 
        /* nächsten Buffer setzen */ 
        if ( gp_buf_rx == &DspBufferRx0 ) 
        {
            gp_buf_rx = &DspBufferRx1;
        }
        else if ( gp_buf_rx == &DspBufferRx1 ) 
        {
            gp_buf_rx = &DspBufferRx2;
        }
        else if ( gp_buf_rx == &DspBufferRx2 ) 
        {
            gp_buf_rx = &DspBufferRx3;
        }
        else if ( gp_buf_rx == &DspBufferRx3 ) 
        {
            gp_buf_rx = &DspBufferRx0;
        }

#ifdef NO_PCM_DEBUG
        if ( g_pcm_status.n_rx_buffer_overruns < ++cnt )
        { // count of max filled buffers
            g_pcm_status.n_rx_buffer_overruns = cnt;
            // PRINTF( "PCM: new max: %u\n", cnt );
        }
#endif
    }
#ifdef NO_PCM_DEBUG
    if ( g_pcm_status.n_rx_buffer_overruns )     // ignore first one
    {
        g_pcm_status.n_rx_buffer_overruns--;
    }
#endif
}

