/*--------------------------------------------------------------------------------*\


    $Log: ab_ubik2.c $
    Revision 1.109  2006/11/21 13:26:04Z  strevisany
    - HW-Version6 ( >3 fuer nicht FBox) mit 0dB CODEC-Pegelanpassung für RX und TX
    Revision 1.108  2006/11/08 13:08:24Z  strevisany
    - POTS CLIP mitschneiden moeglich
    Revision 1.107  2006/07/28 11:09:23Z  strevisany
    - max Routing Slots auf 12 bei normalen Anlagen ab VAG2 und auf 24 fuer Profivoip
    Revision 1.106  2006/07/05 07:30:54Z  strevisany
    - Bugfix: Ueberlappendes Ende der 3PTY freigabe der Resourcen
    Revision 1.105  2006/07/05 06:56:56Z  strevisany
    - 3PTY nach exterenem VOIP-Hold auf gehaltenem Kanal geht
    Revision 1.104  2006/06/20 14:52:37Z  strevisany
    - CLIP-OFFHOOK-Erkennung bei POTS
    Revision 1.103  2006/06/14 12:37:10Z  strevisany
    - bei DTMF auf POTS rx des POTS-Codec restaurieren
    Revision 1.102  2006/02/20 15:35:27Z  broesicke
    fix numer wieder raus, sicher ist sicher
    Revision 1.101  2006/02/16 12:54:21Z  broesicke
    DTMF-CLIP: Senden einer festen Nummer anstelle der wirklichen
    Revision 1.100  2005/10/28 10:56:28Z  strevisany
    Telefonie.System: -Workaroundversuch für TTL-Problem des Ubik2 bei POTS_OFFHOOK-Erkennung
    Revision 1.99  2005/10/05 14:18:32Z  strevisany
    Revision 1.98  2005/10/05 09:57:16Z  strevisany
    - Bugfix Powerbooster wurde beim Klingeln nie an gemacht
    Revision 1.97  2005/10/04 16:24:21Z  strevisany
    Revision 1.96  2005/07/14 13:07:28Z  strevisany
    - NLP fuer POTS und erste x050 HW
    Revision 1.95  2005/07/13 16:06:23Z  strevisany
    Revision 1.94  2005/07/13 16:02:47Z  strevisany
    Revision 1.93  2005/07/06 10:51:26Z  strevisany
    Revision 1.92  2005/07/06 07:18:17Z  strevisany
    Revision 1.91  2005/07/05 10:57:54Z  strevisany
    Revision 1.90  2005/07/04 14:38:15Z  strevisany
    - POTS Revisionen 2 und 3 zur Rauschminderung werden unterstützt
    Revision 1.89  2005/07/01 09:27:45Z  strevisany
    - POTS Antirauschhack mit #614*1*#91** von Telefon an analoger NS aktivierbar
      #614*0*#91** zum deaktivieren
    Revision 1.88  2005/06/16 15:24:50Z  strevisany
    - 3PTY für s0-NT vorbereitet
    - Interner Sonderwählton wieder ok
    Revision 1.87  2005/06/16 11:32:48Z  strevisany
    - 3PTY-Fix bei interner Wartemusik
    Revision 1.86  2005/06/13 10:53:52Z  strevisany
    Revision 1.85  2005/06/07 12:37:53Z  strevisany
    Revision 1.84  2005/06/07 09:17:23Z  strevisany
    Revision 1.83  2005/05/23 12:33:48Z  strevisany
    Revision 1.82  2005/05/20 09:16:01Z  strevisany
    - Bugfix für Sprachkanal bei Durchwahl bei F!Box
    Revision 1.81  2005/05/04 05:48:34Z  strevisany
    - CLIP-Offhook-Bugfix
    - POTS-Wählen mit 0dB
    Revision 1.80  2005/04/26 11:02:12Z  strevisany
    - Powerdown Unterstützung
    Revision 1.79  2005/03/24 16:12:06Z  strevisany
    Revision 1.78  2005/03/24 10:53:20Z  strevisany
    - Leveldetect bei POTS und UBIK2 per IPAC-B-Kanal-Kontroller
    Revision 1.77  2005/03/23 20:06:18Z  strevisany
    Revision 1.76  2005/03/21 13:39:04Z  strevisany
    Revision 1.75  2005/03/19 21:08:04Z  strevisany
    Revision 1.74  2005/03/19 20:24:55Z  strevisany
    - Routingslots für Ubik2 dazu
    Revision 1.73  2005/03/18 11:33:14Z  strevisany
    Revision 1.71  2005/03/18 06:38:26Z  strevisany
    Revision 1.70  2005/03/17 20:33:05Z  strevisany
    Revision 1.69  2005/03/17 17:02:40Z  strevisany
    Revision 1.68  2005/03/17 12:43:47Z  strevisany
    Revision 1.67  2005/03/14 12:49:25Z  strevisany
    Revision 1.66  2005/03/07 12:02:36Z  strevisany
    Revision 1.65  2005/02/28 10:26:51Z  broesicke
    inverse Ansteuerung von RINGINVA/B
    Revision 1.64  2005/02/24 13:44:29Z  strevisany
    Revision 1.63  2005/02/18 10:33:58Z  broesicke
    Konflikt Set_TimeSlot / SetDTFM_TGS beseitigt
    Revision 1.62  2005/01/31 08:37:51Z  broesicke
    DTMF_CLIP: Start/Stop in SetDTMF_TGS...
    Revision 1.61  2005/01/28 14:34:41Z  broesicke
    NL: DTMF CLIP
    Revision 1.60  2004/12/02 13:55:01Z  broesicke
    ChangeState geändert
    Revision 1.59  2004/12/01 13:52:08Z  strevisany
    Revision 1.58  2004/11/29 12:23:48Z  strevisany
    - Andere Gain-Werte ab HW-Revision 2
    Revision 1.57  2004/11/25 11:51:14Z  broesicke
    Revision 1.56  2004/11/25 10:55:00Z  ugillieron
    Revision 1.55  2004/11/25 10:46:50Z  broesicke
    Revision 1.54  2004/11/23 17:07:10Z  strevisany
    Revision 1.53  2004/11/23 14:40:47Z  broesicke
    Revision 1.52  2004/11/22 10:30:18Z  strevisany
    - +6dB bei Clip erst mal wieder weg
    Revision 1.51  2004/11/19 15:01:28Z  broesicke
    SoftOszillator optimiert
    Revision 1.50  2004/11/19 13:32:32Z  broesicke
    Revision 1.49  2004/11/19 11:43:35Z  strevisany
    Revision 1.48  2004/11/18 16:27:35Z  strevisany
    Revision 1.47  2004/11/18 07:15:10Z  broesicke
    Revision 1.46  2004/11/12 13:56:28Z  strevisany
    - TTX-Pin bei CLIP als Output wegen 3dB verlust bei alter HW
    Revision 1.45  2004/11/12 12:40:21Z  strevisany
    Revision 1.44  2004/10/29 15:51:20Z  strevisany
    Revision 1.43  2004/10/27 14:59:37Z  strevisany
    - Digital->Analog um 2 dB angehoben
    Revision 1.42  2004/10/22 13:46:44Z  strevisany
    - 12kHZ Gebührenimpuls für Oestereich
    - Pfeifen auf Port 1 weg und Rauschen reduziert durch TTX auf input
    Revision 1.41  2004/10/20 13:43:42Z  strevisany
    Revision 1.40  2004/10/20 12:38:08Z  broesicke
    Revision 1.39  2004/10/19 10:29:22Z  broesicke
    fix 3er-Konferenz
    Revision 1.38  2004/10/19 07:27:48Z  broesicke
    Revision 1.37  2004/10/18 14:55:34Z  broesicke
    Revision 1.36  2004/10/18 10:28:02Z  broesicke
    Revision 1.35  2004/10/13 15:24:43Z  strevisany
    Revision 1.34  2004/10/13 08:55:19Z  strevisany
    Revision 1.33  2004/10/12 15:02:18Z  broesicke
    Revision 1.32  2004/10/08 12:39:41Z  broesicke
    Revision 1.31  2004/10/08 10:06:04Z  strevisany
    Revision 1.30  2004/10/05 09:14:36Z  broesicke
    Revision 1.29  2004/10/05 08:58:57Z  broesicke
    Revision 1.28  2004/10/04 11:41:36Z  strevisany
    Revision 1.27  2004/10/01 20:25:46Z  broesicke
    Revision 1.26  2004/10/01 11:36:26Z  broesicke
    Revision 1.25  2004/09/30 15:43:06Z  broesicke
    Revision 1.24  2004/09/29 13:26:18Z  broesicke
    Revision 1.23  2004/09/24 11:30:37Z  broesicke
    Revision 1.22  2004/09/20 12:04:50Z  broesicke
    Revision 1.21  2004/09/20 07:53:31Z  broesicke
    Revision 1.20  2004/09/16 13:42:27Z  broesicke
    Revision 1.19  2004/09/10 12:33:21Z  broesicke
    Revision 1.18  2004/09/08 08:52:28Z  broesicke
    Revision 1.17  2004/09/07 14:08:10Z  broesicke
    Revision 1.16  2004/09/06 08:56:43Z  broesicke
    Revision 1.15  2004/08/30 12:20:25Z  broesicke
    Revision 1.14  2004/08/09 13:02:07Z  broesicke
    Revision 1.13  2004/08/04 12:08:47Z  broesicke
    Revision 1.12  2004/08/04 11:45:53Z  broesicke
    Revision 1.11  2004/08/04 09:21:56Z  broesicke
    Revision 1.10  2004/07/29 10:29:13Z  broesicke
    Revision 1.9  2004/07/28 12:47:23Z  broesicke
    Revision 1.8  2004/07/22 14:05:15Z  broesicke
    Revision 1.7  2004/07/21 14:36:25Z  ugillieron
    Revision 1.6  2004/07/21 14:11:31Z  broesicke
    Revision 1.5  2004/07/21 13:46:45Z  ugillieron
    Revision 1.4  2004/07/21 13:00:34Z  broesicke
    Revision 1.3  2004/07/21 06:53:59Z  broesicke
    Revision 1.2  2004/06/25 13:11:34Z  broesicke
    Revision 1.1  2004/06/10 06:17:19Z  broesicke
    Initial revision

\*--------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * 2do / FIXME
\*-------------------------------------------------------------------------------------*/

#if defined(_M_I86)
#pragma warning(disable:4001)
#endif /*--- #if defined(_M_86) ---*/

#include "ab_cpu.h"
#include "critical.h"
#include "clock.h"
#include "ab_timer.h"
#include "led.h"

#include <string.h>  
#include <ASSERT.h>
#include "system.h" 
#include "capidef.h"
#include "analogab.h"
#include "ubik2.h"
#include "v23pcm.h"
#include "gpio.h"
#if defined(USE_PCM_SYNTH) 
#include "pcm_synth.h"
#endif
#include "ab_ubik2.h"

#include "ab_debug.h"

#define _USE_3PTY_

#if (USE_MONITOR == 1)
void Monitor_ab_init(void);
void handle_monitor( unsigned slot, unsigned dtmf_int );
void Monitor_ab_set_debug( unsigned int slot, unsigned int f, unsigned int p  );
extern enum _MONITOR_MODE gf_ab_mode[4];
#endif

/*==========================================================================*/
#if !defined(_USE_UBIK2_AB_)
#error ab_ubik2.c shall not compile for this project 
#endif
#if (MAX_AB_SLOTS > 4)   /* see capidef.h */
#error ab_ubik2.c for max. 4 Slots implemented!!!
#endif

/*==========================================================================*/
#define DTMF_ID 0xD544DF00

/* ab polarity for active state */ 
#define RING_A_ACTIVE 0
#define RING_B_ACTIVE 1
#define RING_A_TEST 1
#define RING_B_TEST 1


/*-------------------------------------------------------------------------------------*\
 * defines to simplify access 
\*-------------------------------------------------------------------------------------*/

#define N_CODECS g_ab_cfg.number_of_codecs
#define N_SLICS  g_ab_cfg.number_of_slics

#define WAIT_PWR_SET  

#define UBIK2_SLOTMAP_START (( volatile unsigned int * ) 0x48006050 )

/*-------------------------------------------------------------------------------------*\
 * globals
\*-------------------------------------------------------------------------------------*/
PACKED union _RESET_CFG  *RESET_CFG = ( union _RESET_CFG  * ) UBIK2_RESETCONFIG;
PACKED struct _GPIO_CTRl *GPIO_REG  = ( struct _GPIO_CTRl * ) UBIK2_GPIO_CTRL_BASE; 
PACKED struct _CODEC_REG *CODEC_REG = ( struct _CODEC_REG * ) UBIK2_ISDN_CODSTAT( 0 );
PACKED struct _DTMF_REG  *DTMF_REG = ( struct _DTMF_REG * ) UBIK2_ISDN_DTMFCFG;
PACKED struct _PWM_REG   *PWM_REG  = ( struct _PWM_REG   * )  UBIK2_PWM_PWMCMP(0);
PACKED union _PCM_ROUTER_REG *PCM_ROUTER_REG = ( union _PCM_ROUTER_REG * ) UBIK2_SLOTMAP_START;
PACKED union _FIXVAL_REG *FIXVAL_REG  = ( PACKED union _FIXVAL_REG * ) UBIK2_ISDN_FIXVAL( 0 ); 
PACKED union _FIXVAL_REG FIXVAL_REG_SHADOW;   /* used in irq.c */ 

static struct _3PTY_ADD     g_3pty_adds[N_3PTY_ADD];
static struct _3PTY_GROUP   g_3pty_groups[2];

struct _prev_key
{
    BYTE  code;
	ULONG sidx[2];
	ULONG spwr[2];
};

static struct _dtmf_result  
{
    ULONG state;
	struct _prev_key prev_key;  /* previous key data, indexes and power, strongest first */
    BYTE ctr;
} g_dtmf_res[MAX_AB_SLOTS];

#if defined(_USE_POTS_)
static unsigned int FirstPotsCodecSlot = MAX_AB_SLOTS; 
static unsigned int MaxPotsCodecSlot = 0; 
static unsigned int POTS_RX_Off[MAX_AB_SLOTS];
static int POTS_LINESTATE[MAX_AB_SLOTS];
static ULONG POTS_pcm_tx[MAX_AB_SLOTS];
#endif /*--- #if defined(_USE_POTS_) ---*/

static unsigned int UBIK2_AB_State[MAX_AB_SLOTS];   /* FIXME */
static unsigned char SLIC_Error_[MAX_AB_SLOTS+1+MAX_ROUTING_SLOTS];
static unsigned int NoSLICSlots = (unsigned int)(-1);
static unsigned char DTMF_Value[MAX_AB_SLOTS]; 
static int ringtoggle[MAX_AB_SLOTS];

static void pcm_set_rx( ULONG pcm_rx, ULONG pcm_tx );
static int codecs_set_mic_vol( unsigned slot, int mic_vol_ddB ); 


#define SET_3PTY_STATE( slot, STATE )            \
{ \
    DBG( DID_INFO, ( "3PTY: (%d) %s" _LF_, ( slot ), #STATE )); \
    g_slot_con[(slot)].s_3pty = STATE; \
}
static struct _slot_set g_slot_con[MAX_AB_SLOTS+MAX_ROUTING_SLOTS];

#if !defined(USE_PCM_SYNTH)

/*-------------------------------------------------------------------------------------*\
 * 25 Hz at 8 kHz sampling rate 
\*-------------------------------------------------------------------------------------*/
const unsigned char SinPCMtab320[320] = {
         0xaa,  0xda,  0x92,  0x0e,  0x9e,  0x26,  0x06,  0xb6, 
         0x76,  0x56,  0x28,  0x68,  0x88,  0xc8,  0xb8,  0x38, 
         0x78,  0x18,  0xd8,  0xa0,  0x20,  0x20,  0xe0,  0x60, 
         0x80,  0x00,  0x00,  0xc0,  0x40,  0xb0,  0xb0,  0x30, 
         0xf0,  0xf0,  0x70,  0x90,  0x10,  0x10,  0xd0,  0xd0, 
         0x50,  0xac,  0xac,  0xac,  0xac,  0x2c,  0x2c,  0x2c, 
         0xec,  0xec,  0xec,  0xec,  0x6c,  0x6c,  0x6c,  0x6c, 
         0x6c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,  0x0c, 
         0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c, 
         0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc, 
         0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc, 
         0xcc,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c, 
         0x0c,  0x0c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c, 
         0x6c,  0x6c,  0x6c,  0x6c,  0x6c,  0xec,  0xec,  0xec, 
         0xec,  0x2c,  0x2c,  0x2c,  0xac,  0xac,  0xac,  0xac, 
         0x50,  0xd0,  0xd0,  0x10,  0x10,  0x90,  0x70,  0xf0, 
         0xf0,  0x30,  0xb0,  0xb0,  0x40,  0xc0,  0x00,  0x00, 
         0x80,  0x60,  0xe0,  0x20,  0x20,  0xa0,  0xd8,  0x18, 
         0x78,  0x38,  0xb8,  0xc8,  0x88,  0x68,  0x28,  0x56, 
         0x76,  0xb6,  0x06,  0x26,  0x9e,  0x0e,  0x92,  0xda, 
         0xaa,  0xdb,  0x93,  0x0f,  0x9f,  0x27,  0x07,  0xb7, 
         0x77,  0x57,  0x29,  0x69,  0x89,  0xc9,  0xb9,  0x39, 
         0x79,  0x19,  0xd9,  0xa1,  0x21,  0x21,  0xe1,  0x61, 
         0x81,  0x01,  0x01,  0xc1,  0x41,  0xb1,  0xb1,  0x31, 
         0xf1,  0xf1,  0x71,  0x91,  0x11,  0x11,  0xd1,  0xd1, 
         0x51,  0xad,  0xad,  0xad,  0xad,  0x2d,  0x2d,  0x2d, 
         0xed,  0xed,  0xed,  0xed,  0x6d,  0x6d,  0x6d,  0x6d, 
         0x6d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,  0x0d, 
         0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d, 
         0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd, 
         0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd, 
         0xcd,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d, 
         0x0d,  0x0d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d, 
         0x6d,  0x6d,  0x6d,  0x6d,  0x6d,  0xed,  0xed,  0xed, 
         0xed,  0x2d,  0x2d,  0x2d,  0xad,  0xad,  0xad,  0xad, 
         0x51,  0xd1,  0xd1,  0x11,  0x11,  0x91,  0x71,  0xf1, 
         0xf1,  0x31,  0xb1,  0xb1,  0x41,  0xc1,  0x01,  0x01, 
         0x81,  0x61,  0xe1,  0x21,  0x21,  0xa1,  0xd9,  0x19, 
         0x79,  0x39,  0xb9,  0xc9,  0x89,  0x69,  0x29,  0x57, 
         0x77,  0xb7,  0x07,  0x27,  0x9f,  0x0f,  0x93,  0xdb
};

#define Freq_Hz_2_Step_For_SinPCMtab320(freq) ((freq + ((8000/sizeof(SinPCMtab320)) / 2)) / \
                                            (8000/sizeof(SinPCMtab320)))
#endif
/*-------------------------------------------------------------------------------------*\
 * general configuration
\*-------------------------------------------------------------------------------------*/
const struct _DTMF_PARAM
{
    unsigned snr:6;       /* Pmax1 >= Pmax3 * SNR ? */
    unsigned twist:10;    /* Pmax1 < Pmax2 * TWIST  */
    unsigned diff1:8;     /* max. power deviation fmax1|t=0 and fmax1|t=1 */
    unsigned diff2:8;     /* max. power deviation fmax2|t=0 and fmax2|t=1 */
} g_dtmf_param_table[] = 
{
/* key code*/   { 0,    0,   0,   0 },  /* left blank, accessed through 'code' */
/* '1' 1 */     { 5,  475, 150, 150 },
/* '2' 2 */     { 7,  500, 125, 125 },
/* '3' 3 */     { 5,  525, 125, 150 },
/* '4' 4 */     { 10, 450, 150, 175 },
/* '5' 5 */     { 12, 450, 125, 175 },
/* '6' 6 */     { 11, 500, 125, 150 },
/* '7' 7 */     {  9, 650, 125, 225 },
/* '8' 8 */     { 11, 500, 175, 150 },
/* '9' 9 */     { 11, 500, 125, 125 },
/* '0' 10 */    {  9, 450, 125, 150 },
/* '*' 11 */    {  9, 600, 175, 175 },
/* '#' 12 */    { 10, 500, 125, 150 },
/* 'A' 13 */    {  8, 425, 125, 125 },
/* 'B' 14 */    { 14, 525, 150, 150 },
/* 'C' 15 */    { 10, 500, 125, 150 },
/* 'D' 16 */    { 18, 475, 175, 150 }
};
const struct _dtmf_param
{
    char *p_coeff_base;         
    char *p_coeff_harm;         
    BOOL use_harm;       /* use harmonics at all */
    BOOL use_all;        /* use all or only of two strongest freq. */
    BOOL use_critic;     /* use also harmonics where distance between harm. of base and higher base are small */
    BYTE no_recursions;     
    BYTE min_pwr;                          
    const struct _DTMF_PARAM *p_dtmf_param_table;
    BYTE base_harm_ratio[2][2];       /* min. power diff. f1/ow_f1,f2/ow_f2 */
    BYTE wnds_tone;      
    BYTE wnds_pause;
};

struct _CODEC_CFG
{
    int mic_vol_ddB;            /* mic volume in dB * 10 */ 
    UINT32 spk_vol_reg;         /* content of register in codec */ 
};

static struct _ab_int_config
{
    UINT32 number_of_codecs;   /* number of ab slots  */
    struct _CODEC_CFG codec_cfg;
    UINT32 number_of_slics;   /* number of ab slots  */
    int law;
    struct _dtmf_param dtmf;
} 

/*--- NL UBIK2_AB Coefficents 0/-7dBr! ---*/
/*--- Austria UBIK2_AB Coefficents +3/-10dBr! 50Hz ---*/
/*--- France UBIK2_AB Coefficents -1.9/-8.9Bbr! 50Hz ---*/
/*--- German UBIK2_AB Coefficents +3/-10dBr!\n ---*/
/*--- German POTS UBIK2_AB Coefficents 0/+7dBr (eigentlich -3/+10dBr)!\n ---*/
/*--- German POTS UBIK2_AB Coefficents -3/+10dBr!\n ---*/
#define CODEC_FRR_HW1_n7dB 	  8 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_HW1_0dB  	185 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRR_HW1_n10dB   9 /* 10 */ /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_HW1_3dB  	215 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRR_HW1_n9dB    9 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_HW1_n2dB 	165 /* Microfonvolume == Relative Pegel Transmit */

#define CODEC_FRR_HW2_n7dB 	  2 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_HW2_0dB  	 60 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRR_HW2_n10dB   3 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_HW2_3dB  	 90 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRR_HW2_n9dB    3 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_HW2_n2dB 	 75 /* Microfonvolume == Relative Pegel Transmit */

#define CODEC_FRR_HW6		  0 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_HW6   	  0 /* Microfonvolume == Relative Pegel Transmit */

#define CODEC_FRR_POTS_HW3_0dB    2 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_POTS_HW3_n5dB	 45 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRX_POTS_HW3_n2dB	 75 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRX_POTS_HW3_1dB 	105 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRX_POTS_HW3_7dB 	165 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRR_POTS_HW3_3dB    1 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_POTS_HW3_10dB 195 /* Microfonvolume == Relative Pegel Transmit */

#define CODEC_FRR_POTS_HW4_0dB    1 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_POTS_HW4_n3_5dB 45 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRX_POTS_HW4_n0_5dB 75 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRX_POTS_HW4_2_5dB 105 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRX_POTS_HW4_7dB 	150 /* Microfonvolume == Relative Pegel Transmit */
#define CODEC_FRR_POTS_HW5_0dB    1 /* Speakervolume == Relative Pegel Receive */
#define CODEC_FRX_POTS_HW5_7dB 	  0 /* Microfonvolume == Relative Pegel Transmit */

g_ab_cfg = 
{
					MAX_AB_SLOTS, 
                    { CODEC_FRX_HW2_3dB, CODEC_FRR_HW2_n10dB},
                    0,            /* set dyn.  */ 
                    ALAW,
					{   
							/* 697Hz   770Hz   852Hz   941Hz  1209Hz  1336Hz  1477Hz  1633Hz */ 
							/*0x6D4C, 0x694C, 0x6465, 0x5E9B, 0x4A81, 0x3FC5, 0x331D, 0x2463   */
/* p_coeff_base; */			"\x4C\x6D\x4C\x69\x65\x64\x9B\x5E\x81\x4A\xC5\x3F\x1D\x33\x63\x24",
							/*  1394Hz  1540Hz  1704Hz  1882Hz  2418Hz  2672Hz  2954Hz  3266Hz */
							/*0x3AA6, 0x2D3F, 0x1D7D, 0x0BD8, 0xD6BB, 0xBF8A, 0xA8D2, 0x94B0 */
/* p_coeff_harm */			"\xA6\x3A\x3F\x2D\x7D\x1D\xD8\x0B\xBB\xD6\x8A\xBF\xD2\xA8\xB0\x94",
/* use_harm;*/              FALSE,
/* use_all */               FALSE,
/* use_critic */            FALSE,
/* no_recursions; */		102, 
/* min_pwr; */				45, 
/* dtmf param */            g_dtmf_param_table,
/*-base_harm_ratio ------------------------------------------------------------------
 * OW8                        0   0     1               handling of two or all 8 harm
 * ALLF                       0   1     0               exclusion of critical harm  */
                    		{ 16, 2,    12, 0 },
/* wnds_tone; */			2,
/* wnds_pause; */			3,
					}
};

const BYTE keypad[4][4] = 
{
              /* 4 1209Hz 5 1336Hz 6 1477Hz 7 1633Hz */ 
/* 0  697Hz */   {     1,     2,     3,    13 }, 
/* 1  770Hz */   {     4,     5,     6,    14 },
/* 2  852Hz */   {     7,     8,     9,    15 },
/* 3  941Hz */   {    11,    10,    12,    16 }
};
      
#define GETKEY( idx_y, idx_x ) keypad[idx_y][idx_x - 4]; 

/*-------------------------------------------------------------------------------------*\
 * inits internal vars for DTMF for slot
\*-------------------------------------------------------------------------------------*/
static void dtmf_init_slot( ULONG slot )
{    
    ASSERT( slot < N_CODECS );

    DTMF_Value[slot] = KEY_INVALID & ~DTMF_NOT_CONSUMED;
    g_dtmf_res[slot].state = DTMF_WAIT_FOR_TONE;
    g_dtmf_res[slot].prev_key.code = KEY_INVALID;
    g_dtmf_res[slot].ctr = 0;

    /* receives from codec ... */

    DTMF_REG->STAT.r = CLR_INT_DTMF;
    
    return ;
}
/*-------------------------------------------------------------------------------------*\
 * called once after reset
\*-------------------------------------------------------------------------------------*/
static void dtmf_reset( void )
{
    ULONG i;

    DBG( DID_TRC, ("(dtmf_reset) %s, %s, rec=%d, min_pwr=%d, wnds_tone=%d, wnds_pause=%d",  
        g_ab_cfg.dtmf.use_harm == TRUE ? "use harm" : "no harm",
        g_ab_cfg.dtmf.use_critic == TRUE ? "use all harm" : "critical harm excluded",
        g_ab_cfg.dtmf.no_recursions,
        g_ab_cfg.dtmf.min_pwr,
        g_ab_cfg.dtmf.wnds_tone,      
        g_ab_cfg.dtmf.wnds_pause ));

    ASSERT( (g_ab_cfg.dtmf.use_harm == FALSE) || ( N_CODECS <= 2 ) );

    /* set DTMF register of UBIK2 */
    ASSERT( DTMF_REG->ID == DTMF_ID );

    Disable_Hardware_Interrupt( UBIK2_IEN_IRQ_DTMF );

    DTMF_REG->CFG.b.ENABLE = 1;

    memcpy(( void * ) &DTMF_REG->COEF[0], 
           ( void * ) g_ab_cfg.dtmf.p_coeff_base, 
           16 );
    
    /* set upper 4 registers */
    if ( g_ab_cfg.dtmf.use_harm )
        memcpy(( void * ) &DTMF_REG->COEF[4], ( void * ) g_ab_cfg.dtmf.p_coeff_harm, 16 );
    else
        memcpy(( void * ) &DTMF_REG->COEF[4], ( void * ) g_ab_cfg.dtmf.p_coeff_base, 16 );

    /* clear status, write one to clear */
    DTMF_REG->STAT.r = CLR_INT_DTMF;
    DTMF_REG->STAT.r = CLR_INT_SUM;

    ASSERT( DTMF_REG->CFG.b.RECURSIONS == 0x65 );
    /* set enable bit of config.reg */
    DTMF_REG->CFG.b.ENABLE = 1;

    /* set slot mapping DTMF0 .. 3 SILENCE */
    for ( i=0; i<N_CODECS; i++ )
    {
        pcm_set_rx( PCMSLOT_DTMF( i ), PCMSLOT_CODEC( i ) );
        dtmf_init_slot( i );
    }
    DBG( DID_INFO, ( "dtmf_reset done" ));
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void dtmf_reset_slot( ULONG slot )
{
    DTMF_Value[slot] = KEY_INVALID & ~DTMF_NOT_CONSUMED;
}
/*-------------------------------------------------------------------------------------*\
 * deviation of power to previous sample within allowed range?
 * sidx: array of sorted indexes to dtmf_base 
 * dtmf_base: array with dtmf tone pwr for each freq. 
\*-------------------------------------------------------------------------------------*/
static BOOL dtmf_check_pwr_dev( ULONG slot, ULONG sidx[], UINT32 dtmf_base[] )
{
	ULONG i = 0;
	ULONG cur[2];
	ULONG ratio[2];

    BYTE  cur_key_code = GETKEY( min( sidx[0], sidx[1] ), max( sidx[0], sidx[1] )); 
    ASSERT( cur_key_code > 0 && cur_key_code < 17 );

    /* no previous power */
    if ( g_dtmf_res[slot].prev_key.code == KEY_INVALID )
    {
        DBG( DID_WARN, ( "no previous power " ));
        return TRUE;
    }

	/* find prev pwr for stronges / next strongest */
	i = 0;
	while ( i < 2 )
	{
		if ( g_dtmf_res[slot].prev_key.sidx[i] == sidx[0] )
			cur[i] = dtmf_base[sidx[0]];
		else if ( g_dtmf_res[slot].prev_key.sidx[i] == sidx[1] )
			cur[i] = dtmf_base[sidx[1]];
		else 
			ASSERT(0);
		i++;
	}
	/* get absolut deviation */
	i = 0;
	while ( i < 2 )
	{
		ratio[i] = cur[i] >= g_dtmf_res[slot].prev_key.spwr[i] ? 
            ( cur[i] * 100 ) / g_dtmf_res[slot].prev_key.spwr[i] : 
            ( g_dtmf_res[slot].prev_key.spwr[i] * 100 ) / cur[i];
		i++;
	}

    if ( ratio[0] > g_ab_cfg.dtmf.p_dtmf_param_table[cur_key_code].diff1 )
        return FALSE;
    if ( ratio[1] > g_ab_cfg.dtmf.p_dtmf_param_table[cur_key_code].diff2 )
        return FALSE;

    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * reads result register for specific slot and makes decision 
 * returns key in g_dtmf_res [1..12], 0 -> no key
\*-------------------------------------------------------------------------------------*/
static BYTE dtmf_handle_int( ULONG slot )
{
    UINT32 dtmf_base[8];
    UINT32 dtmf_harm[2];
    ULONG i, sidx[] = { 0,1,2,3,4,5,6,7 }, sorted, idx_fx = 0xff, idx_fy = 0xff;
    UINT32 *p_res; 
    UINT32 tmp;
    BYTE   cur_key_code;
    enum _dtmf_error res;
    UINT32 next_state;

    ASSERT( slot < N_CODECS );
    ASSERT( DTMF_REG->CFG.b.ENABLE == 1 );

    cur_key_code = KEY_INVALID;
    res = DTMF_TONE_VALID;

    /* result of previous must be read */
    /*--- ASSERT(( DTMF_Value[slot] & DTMF_NOT_CONSUMED ) != DTMF_NOT_CONSUMED ); ---*/
    if ( DTMF_Value[slot] & DTMF_NOT_CONSUMED )
    {
        DBG( DID_WARN, ( "DTMF key not consumed -> data ignored" ));
		return DTMF_INVALID;
    }

    /* read 4 result register for this slot */ 
    p_res = ( UINT32 * ) &(DTMF_REG->RESULT[slot * 4]);
    for ( i=0; i<4; i++ )
    {
        dtmf_base[2*i] = p_res[i] & 0xffff;
        dtmf_base[2*i+1] =  ( p_res[i] >> 16 ) & 0xffff ; 
    }
    /* sort index, strongest in sidx[0] */
    do 
    {
        sorted = 0;
        for ( i=0; i<7; i++ )
        {
            if ( dtmf_base[sidx[i]] < dtmf_base[sidx[i+1]] )
            {
                tmp = sidx[i];
                sidx[i] = sidx[i+1];
                sidx[i+1] = ( UINT16 ) tmp;
                sorted = 1;
            }
        }
    } while ( sorted );

#if !defined(NDEBUG) && 0
    if ( dtmf_base[sidx[0]] > 10 )
    {    
        DBG( DID_INFO, ( "(%u) {%d} %04u %04u %04u %04u %04u %04u %04u %04u", 
                    slot, 
                    sidx[0],
                    dtmf_base[sidx[0]], 
                    dtmf_base[sidx[1]], 
                    dtmf_base[sidx[2]], 
                    dtmf_base[sidx[3]], 
                    dtmf_base[sidx[4]],
                    dtmf_base[sidx[5]],
                    dtmf_base[sidx[6]],
                    dtmf_base[sidx[7]]
                    )); 
    }
#endif    

    /* f1/f2 colum and row ? */
    if (!(( sidx[0] ^ sidx[1] ) & 4 )) 
    {
            res = DTMF_NO_CROSSPOINT;
            goto STATE_HDLR;
    }    
    idx_fx = max( sidx[0], sidx[1] );
    idx_fy = min( sidx[0], sidx[1] );

    ASSERT( idx_fx >= 4 && idx_fx < 8 ) ;
    ASSERT( idx_fy < 4 ) ;

    /* enough power ?*/ 
    if ( dtmf_base[sidx[1]] < g_ab_cfg.dtmf.min_pwr )
    {
        res = DTMF_NO_MIN_PWR;
        goto STATE_HDLR;
    }
    /* found a valid key witch may be invalidated by following checks */    
    cur_key_code = GETKEY( idx_fy, idx_fx );
    ASSERT( cur_key_code > 0 && cur_key_code < 17 );

    /* twist (max. power diff.) ok ? */ 
    if ( dtmf_base[sidx[0]] * 100  >= dtmf_base[sidx[1]] * g_ab_cfg.dtmf.p_dtmf_param_table[cur_key_code].twist )
    {
        res = DTMF_BAD_TWIST;
        goto STATE_HDLR;
    }    

    /* SNR */
    if ( dtmf_base[sidx[0]] < dtmf_base[sidx[2]] * g_ab_cfg.dtmf.p_dtmf_param_table[cur_key_code].snr )
    {
        res = DTMF_BAD_SNR;
        goto STATE_HDLR;
    }

    /* handle harmonics
     * USE_HARM:1 -> check harmonics, don't use this at all 
     *          |
     *          --  USE_ALL: 1 -> compare all to base freq. 
     *          |            0 -> compare only fmax1/2 to their harm
     *          |
     *          --  USE_CRITIC: 1 -> use even the critical freq. where harm( fmax_y) ~ fmax_x 
     *                          0 -> exclude critical freq. 
     *
     * check if first harmonic << base wave for fmax1 and fmax2

        if diff. between harmonic and fx too small -> don't use this criteria 

            table: difference between harmonic of fy and base of fx 

                 1209 1336 1477 1633
            697: -185  -58   83  239
            770: -331 -204  -63   93
            852: -495 -368 -227  -71
            941: -673 -546 -405 -249

    */
    if ( g_ab_cfg.dtmf.use_harm ) 
    {
        unsigned base_harm_ratio;
        ASSERT( N_CODECS < 3  );
        ASSERT( g_ab_cfg.dtmf.use_all == FALSE ); /* only strongest two freq. are implemented */

        base_harm_ratio = g_ab_cfg.dtmf.base_harm_ratio[g_ab_cfg.dtmf.use_all ? 1 : 0][g_ab_cfg.dtmf.use_critic ? 1 : 0];
        DBG( DID_TRC, ( "base_harm_ratio=%u", base_harm_ratio ));    
        
        /* first harm. of fy ~ fx -> don't use this */
        if ((( idx_fx - idx_fy ) != 5 ) && (( idx_fx - idx_fy ) != 6 ) || g_ab_cfg.dtmf.use_critic )
        {
            for ( i=0; i<2; i++ )
            {
                p_res = ( UINT32 * ) &DTMF_REG->RESULT[slot*8 + 4 + sidx[i]/2];
                dtmf_harm[i] = ( UINT16 ) ( *p_res >> sidx[i]%2 & 0xffff );
                DBG( DID_TRC, ( "slot: %u, idx: %u, 0x04%X 0x04%X", slot, sidx[i], dtmf_base[sidx[i]], dtmf_harm[i] ));
                if ( dtmf_base[sidx[i]] < dtmf_harm[i] * base_harm_ratio )
                {    
                    res = DTMF_BAD_HARMONIC;
                    goto STATE_HDLR;
                }    
            } 
        }
    }

/*--------------------------------------------------------*/
STATE_HDLR: /* state machine for dtmf events */
/*--------------------------------------------------------*/
    if ( res != DTMF_TONE_VALID )
        cur_key_code = KEY_INVALID;

	next_state = g_dtmf_res[slot].state;

    switch ( g_dtmf_res[slot].state )
    {
    case DTMF_WAIT_FOR_TONE:
        if ( res != DTMF_TONE_VALID )
            break;
        next_state = DTMF_TONE_FOUND;
        break;
    case DTMF_TONE_FOUND:
        if ( res != DTMF_TONE_VALID ) 
        {
            next_state = DTMF_WAIT_FOR_TONE;
            break;
        } 
        /* found other key */
        if ( g_dtmf_res[slot].prev_key.code != cur_key_code )
        { 
            next_state |= DTMF_DIFF_TONE_FOUND;
            break;
        }
        /* check diff. of fmax1 to previous power */ 
        if ( FALSE == dtmf_check_pwr_dev( slot, sidx, dtmf_base ))
        {
            res = DTMF_BAD_PWR_DEV;
            next_state = DTMF_WAIT_FOR_TONE;
            break;
        }
        /* found same tone again -> increment counter */
        if ( ++g_dtmf_res[slot].ctr >= g_ab_cfg.dtmf.wnds_tone )
        {
            next_state = DTMF_WAIT_FOR_PAUSE;
        }
        break;

    case DTMF_WAIT_FOR_PAUSE:
        if ( res == DTMF_TONE_VALID )
        {
            if ( g_dtmf_res[slot].prev_key.code != cur_key_code )
                next_state = DTMF_TONE_FOUND | DTMF_DIFF_TONE_FOUND;
            break;
        }    
        next_state = DTMF_PAUSE_FOUND;
        break;
    case DTMF_PAUSE_FOUND:
        if ( res == DTMF_TONE_VALID )
        {
            if ( g_dtmf_res[slot].prev_key.code != cur_key_code )
            {   /* found different tone */
                next_state = DTMF_TONE_FOUND | DTMF_DIFF_TONE_FOUND;
            }
            else
            {   /* found same tone again */
                g_dtmf_res[slot].ctr = 0;
                /*--- next_state = DTMF_WAIT_FOR_PAUSE; ---*/
            }
            break;
        }    
        if ( ++g_dtmf_res[slot].ctr >= g_ab_cfg.dtmf.wnds_pause )
        {
            next_state = DTMF_PAUSE_COMPLETE;
        }
        break;
    case DTMF_PAUSE_COMPLETE:
        DBG( DID_TRC, ( "DTMF_PAUSE_COMPLETE" ));
        break;
    default:
        DBG( DID_INFO, ( "(%d) %d", slot, g_dtmf_res[slot].state ));
        ASSERT( 0 );
        break;
    }

#if !defined(NDEBUG) && 0
    if ((( g_dtmf_res[slot].state != DTMF_WAIT_FOR_TONE ) || ( res == DTMF_TONE_VALID ) || ( res == DTMF_BAD_SNR )))
    {    
        DBG( DID_INFO, ( "(%u) %u = 0x%04X | %u = 0x%04X | %u = 0x%04X -> %s", 
                    slot,
                    sidx[0], dtmf_base[sidx[0]], 
                    sidx[1], dtmf_base[sidx[1]], 
                    sidx[2], dtmf_base[sidx[2]], 
                    dbg_value( dbg_dtmf_res, res )));
        
         DBG( DID_INFO, ( "c = %u, %s -> %s %s", 
                    g_dtmf_res[slot].ctr, 
                    dbg_value( dbg_dtmf_states, g_dtmf_res[slot].state ), 
                    dbg_value( dbg_dtmf_states, next_state & ~DTMF_DIFF_TONE_FOUND ),
                    next_state & DTMF_DIFF_TONE_FOUND ? "(DIFFERENT)" : "" ));
    }
#endif

    /* set new state and do state change handling */
    if ( next_state ^ g_dtmf_res[slot].state )
    {
        g_dtmf_res[slot].state = next_state & ~DTMF_DIFF_TONE_FOUND;  

        if ( next_state == DTMF_WAIT_FOR_TONE )
        {
            g_dtmf_res[slot].prev_key.code = KEY_INVALID; 
            g_dtmf_res[slot].ctr = 0;
			g_dtmf_res[slot].prev_key.sidx[0] = 0xff;
			g_dtmf_res[slot].prev_key.sidx[1] = 0xff;
        }
        else if (( next_state == DTMF_TONE_FOUND ) || ( next_state & DTMF_DIFF_TONE_FOUND ))
        {
			g_dtmf_res[slot].prev_key.sidx[0] = sidx[0];
			g_dtmf_res[slot].prev_key.spwr[0] = dtmf_base[sidx[0]];
			g_dtmf_res[slot].prev_key.sidx[1] = sidx[1];
			g_dtmf_res[slot].prev_key.spwr[1] = dtmf_base[sidx[1]];

            g_dtmf_res[slot].prev_key.code = cur_key_code;
            g_dtmf_res[slot].ctr = 1;
        }    
        else if ( next_state == DTMF_PAUSE_FOUND )
		{
			g_dtmf_res[slot].ctr = 1;
		}
        else if ( next_state == DTMF_PAUSE_COMPLETE )
        {
            g_dtmf_res[slot].state = DTMF_WAIT_FOR_TONE; 
            g_dtmf_res[slot].prev_key.code = KEY_INVALID; 
            g_dtmf_res[slot].ctr = 0;
        }
        else if ( next_state == DTMF_WAIT_FOR_PAUSE )
        {
            DTMF_Value[slot] = g_dtmf_res[slot].prev_key.code | DTMF_NOT_CONSUMED;
            /*--- DBG( DID_TRC, ("DTMF(%d): %u", slot, g_dtmf_res[slot].prev_key.code )); ---*/
            g_dtmf_res[slot].ctr = 0;
        }
        else
        {
            ASSERT( 0 );
        }    
    }
    return DTMF_Value[slot];     
}
/*-------------------------------------------------------------------------------------*\
 * level metering 
\*-------------------------------------------------------------------------------------*/
struct _LMR_LEVEL_SET 
{
    UINT16 thresh;              /* value for theshold register */ 
    BYTE   up_ctr_step; 
    BYTE   down_ctr_step; 
    BYTE   ctr_limit;           /* value of ctr for LMR active */ 
    BYTE   ctr_max;             /* max. value of ctr, stop counting */ 
    BYTE   add_mic_vol_ddB;     /* additional ampl. dB * 10, see MIC VOLUME in codec */ 
};

const static struct _LMR_LEVEL_SET g_lmr_level_table[LMR_MAX_LEVEL + 1] = 
{
    { 0xFFFF,  0,  0,  0,  0,  0 },  /* level 0 = OFF */ 
    {      0,  2,  1,  6, 40, 60 },
    {      0,  2,  1, 10, 40, 60 },
    {      0,  2,  1, 20, 40, 60 },
    {      0,  2,  1, 30, 40, 60 },
    {     10,  2,  1, 20, 40, 60 },
    {     10,  2,  1, 30, 40, 60 },
    {     20,  2,  1, 20, 40, 60 },  /* 7 */ 
    {     20,  2,  1, 30, 40, 60 },  /* 8 = LMR_MAX_NORMAL_LEVEL */
#if defined(_USE_POTS_)
	{      0,  1,  2,  2,  2, 00 },  /* POTS_VOICE_CALLINGTONE_LEVEL = Pegel für Sprach/Rufton Erkennung */
	{      8, 15,  1, 16, 16, 00 },  /* POTS_DIALTONE_LEVEL = Pegel nur für Waehlton Erkennung */
	{      3,  2,  1,  1,  2, 00 },  /* POTS_BUSYTONE_LEVEL = Pegel nur für Waehl-/Bestetztton Erkennung */
#endif /*--- #if defined(_USE_POTS_) ---*/
};

static struct _LMR_STATUS
{
    int  ctr;
    BYTE level;
    int saved_mic_vol;
} g_lmr_status[MAX_AB_SLOTS];

#define LMR_IS_ACTIVE( slot ) (( g_lmr_status[slot].level == 0 ) ? 0 : 1 )

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void lmr_set_level( unsigned slot, int level )
{
    ASSERT( slot < N_CODECS );
    ASSERT( (unsigned)level <= (unsigned)LMR_MAX_LEVEL );

    g_lmr_status[slot].level = level;
    g_lmr_status[slot].ctr = 0;

    DBG( DID_LMR, ( "lmr_set_level (%d) level: %d, thresh: %d, up: %d%,down: %d, add_mic: %d",
               slot, 
               level, 
               g_lmr_level_table[level].thresh, 
               g_lmr_level_table[level].up_ctr_step, 
               g_lmr_level_table[level].down_ctr_step, 
               g_lmr_level_table[level].add_mic_vol_ddB 
               ));

    DTMF_REG->THRESHOLD.r[slot>>1] &= ~( 0xFFFFUL  << ( 16U * ( slot & 1 ))); 
    DTMF_REG->THRESHOLD.r[slot>>1] |= ( g_lmr_level_table[level].thresh & 0xFFFFUL ) << ( 16U * ( slot & 1 )); 

#if defined(_USE_POTS_)
	if (slot >= N_SLICS) return;
#endif /*--- #if defined(_USE_POTS_) ---*/

    if ( level == LMR_LEVEL_OFF )
    { /* alten pegel wiederherstellen */ 
    	if (g_lmr_status[slot].saved_mic_vol != 0) {
        	codecs_set_mic_vol( slot, g_lmr_status[slot].saved_mic_vol );
			g_lmr_status[slot].saved_mic_vol = 0;
    	}
    } else {
    	if (g_lmr_status[slot].saved_mic_vol == 0)
			g_lmr_status[slot].saved_mic_vol = codecs_set_mic_vol( (int)slot, -1 );
        codecs_set_mic_vol( slot, g_lmr_status[slot].saved_mic_vol + g_lmr_level_table[level].add_mic_vol_ddB );
	}
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void lmr_reset( void )
{
    Disable_Hardware_Interrupt( UBIK2_IEN_IRQ_DTMFSUM );
    /* clear status, write one to clear, if set by HW in same cycle -> bits are set */
    DTMF_REG->STAT.r = CLR_INT_SUM;
    __asm { nop; nop; nop; }
    if ( 0 != ( DTMF_REG->STAT.b.INT_SUM & 1 ))
    {
        DBG( DID_ERR, ( "(error lmr_reset)" ));
        return;
    };
}
/*-------------------------------------------------------------------------------------*\
 * handling of level metering in 10 ms handler
 * up/down counting for all slots if threshold exceeded
\*-------------------------------------------------------------------------------------*/
static void lmr_handle_int( void )
{
    int slot;
    unsigned int thresh;
#if !defined(NDEBUG) && 0
    unsigned i;
    UINT32 dtmf_base[8];
    UINT32 *p_res; 
#endif    
    thresh = DTMF_REG->STAT.b.STAT_SUM;
    for ( slot=0; slot<N_CODECS; slot++ )
    {
        if ( ! LMR_IS_ACTIVE( slot ))
            continue;

        if ( thresh & ( 1 << slot ))
        {
#if !defined(NDEBUG) && 0
            /* read 4 result register for this slot */ 
            p_res = ( UINT32 * ) &(DTMF_REG->RESULT[slot * 4]);
            for ( i=0; i<4; i++ )
            {
                dtmf_base[2*i] = p_res[i] & 0xffff;
                dtmf_base[2*i+1] =  ( p_res[i] >> 16 ) & 0xffff ; 
            }
            DBG( DID_LMR, ( "%04X %04X %04X %04X %04X %04X %04X %04X",
                        dtmf_base[0], 
                        dtmf_base[1], 
                        dtmf_base[2], 
                        dtmf_base[3], 
                        dtmf_base[4], 
                        dtmf_base[5], 
                        dtmf_base[6], 
                        dtmf_base[7]
                        ));
#endif        
            if ( g_lmr_status[slot].ctr < g_lmr_level_table[g_lmr_status[slot].level].ctr_max ) {
                g_lmr_status[slot].ctr += g_lmr_level_table[g_lmr_status[slot].level].up_ctr_step;
            	DBG( DID_LMR, ( "(%d) + c=%d", slot, g_lmr_status[slot].ctr ));
			}
        }
        else 
        {
            if ( g_lmr_status[slot].ctr )
                g_lmr_status[slot].ctr -= g_lmr_level_table[g_lmr_status[slot].level].down_ctr_step;
            if ( g_lmr_status[slot].ctr < 0 )
                g_lmr_status[slot].ctr = 0;
            if ( g_lmr_status[slot].ctr )
                DBG( DID_LMR, ( "(%d) - c=%d", slot, g_lmr_status[slot].ctr ));
        }
    }
}
/*-------------------------------------------------------------------------------------*\
 * ********* CODECS ********************************************************************
\*-------------------------------------------------------------------------------------*/
struct _MIC_VOL
{
   int      mic_vol_ddB;
   unsigned step_15;
   unsigned add_200;
};
const struct _MIC_VOL g_mic_vol_table[5] = 
{
    { 200, 0, 1 },  
    { 210, 0xE, 0 },  
    { 215, 0x1, 1 },  
    { 225, 0xF, 0 },  
    { 230, 0x2, 1 }  
};
/*-------------------------------------------------------------------------------------*\
 * mic_vol_ddB: volume in deci dB 
 * returns old content of mic vol register
\*-------------------------------------------------------------------------------------*/
static int codecs_set_mic_vol( unsigned slot, int mic_vol_ddB ) 
{
    unsigned step_15 = 0, add_200 = 0; 
    int old;
    unsigned i, min_diff_idx;
    int diff, min_diff, rem = 0; 

    ASSERT( slot < N_CODECS );
    ASSERT( mic_vol_ddB <= 200 + 225 );
	old = (int)CODEC_REG[slot].CODMICVOLCTR.r;
    if (mic_vol_ddB >= 0) { 
		if ( mic_vol_ddB < 200 )
		{
			step_15 = mic_vol_ddB / 15;
			rem = mic_vol_ddB % 15;
			if ( rem >= 8 )
				step_15++;
			DBG( DID_CODECS, ( ". %d %d %d", step_15, add_200, rem ));
		}
		else if ( mic_vol_ddB >= 200 && mic_vol_ddB <= 230 )
		{ /* find nearest */ 
			min_diff = 100;
			min_diff_idx = 0xff;
			for ( i=0; i<5; i++ )
			{
				diff = max( g_mic_vol_table[i].mic_vol_ddB, mic_vol_ddB ) - 
					min( g_mic_vol_table[i].mic_vol_ddB, mic_vol_ddB );
				if ( diff < min_diff )
				{
					min_diff = diff;
					min_diff_idx = i;
				}
			}
			ASSERT( min_diff_idx != 0xff );
			step_15 = g_mic_vol_table[min_diff_idx].step_15;
			add_200 = g_mic_vol_table[min_diff_idx].add_200;
			rem = mic_vol_ddB - ( step_15 * 15 + add_200 * 200 );
			DBG( DID_CODECS, ( ".. %d %d %d %d", min_diff_idx, step_15, add_200, rem ));
		}
		else if ( mic_vol_ddB < 200 + 225 )
		{ /* 20 dB always */ 
			add_200 = 1; 
			mic_vol_ddB -= 200;
			step_15 = mic_vol_ddB / 15;
			rem = mic_vol_ddB % 15;
			if ( rem >= 8 )
				step_15++;
			DBG( DID_CODECS, ( "... %d %d %d", step_15, add_200, rem ));
		}
		else
		{
		   step_15 = 0xf;
		   add_200 = 1; 
		   DBG( DID_CODECS, ( ".... %d %d %d", step_15, add_200, rem ));
		}
		CODEC_REG[slot].CODMICVOLCTR.r = step_15; 
		if ( add_200 )
			CODEC_REG[slot].CODMICVOLCTR.r |= 0x80; 
		
		DBG( DID_CODECS, ( "set mic vol register: (%d) %d -> 0x%02X", slot, mic_vol_ddB, CODEC_REG[slot].CODMICVOLCTR.r ));
		if ( rem )
			DBG( DID_CODECS, ( "set mic vol register: (%d) %d ROUNDED", slot, mic_vol_ddB ));
	}
	if (old & 0x80) {
		old = 200 + ((old & 0x7f) * 15);
	} else {
		old = ((old & 0x7f) * 15);
	}
    return old;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL codecs_reset( unsigned codec_mask )
{
    int slot;
#if ( USE_MONITOR == 1 )
    if (( gf_ab_mode[0] == MM_MONITOR_ONLY ) && ( gf_ab_mode[1] == MM_MONITOR_ONLY ))
    {
        DBG( DID_TRC, ( "(codecs_reset) ignored ..." ));
        return 1; 
    }
#endif
    /* switch codecs to silence */ 
    for ( slot=0; slot<N_CODECS; slot++ )
    {
        if ( 0 == ( codec_mask & ( 1 << slot )))
           continue; 
        pcm_set_rx( PCMSLOT_CODEC( slot ), FIX_SILENCE );
		lmr_set_level( slot, LMR_LEVEL_OFF ); /* vor mic-einstellung */
    }
	if ((GetDeviceVersion() & 0xFF) == 1) {
		switch (*CountryAddrPtr) {
		case _COUNTRY_NL_:
			g_ab_cfg.codec_cfg.mic_vol_ddB = CODEC_FRX_HW1_0dB;
			g_ab_cfg.codec_cfg.spk_vol_reg = CODEC_FRR_HW1_n7dB; 
			break;
		case _COUNTRY_FR_:
			g_ab_cfg.codec_cfg.mic_vol_ddB = CODEC_FRX_HW1_n2dB;
			g_ab_cfg.codec_cfg.spk_vol_reg = CODEC_FRR_HW1_n9dB; 
			break;
		default:
			g_ab_cfg.codec_cfg.mic_vol_ddB = CODEC_FRX_HW1_3dB;
			g_ab_cfg.codec_cfg.spk_vol_reg = CODEC_FRR_HW1_n10dB; 
		}
	} else if ((GetDeviceVersion() & 0xFF) < 6) {
		switch (*CountryAddrPtr) {
		case _COUNTRY_NL_:
			g_ab_cfg.codec_cfg.mic_vol_ddB = CODEC_FRX_HW2_0dB;
			g_ab_cfg.codec_cfg.spk_vol_reg = CODEC_FRR_HW2_n7dB; 
			break;
		case _COUNTRY_FR_:
			g_ab_cfg.codec_cfg.mic_vol_ddB = CODEC_FRX_HW2_n2dB;
			g_ab_cfg.codec_cfg.spk_vol_reg = CODEC_FRR_HW2_n9dB; 
			break;
		default:
			g_ab_cfg.codec_cfg.mic_vol_ddB = CODEC_FRX_HW2_3dB;
			g_ab_cfg.codec_cfg.spk_vol_reg = CODEC_FRR_HW2_n10dB; 
		}
	} else {
		g_ab_cfg.codec_cfg.mic_vol_ddB = CODEC_FRX_HW6;
		g_ab_cfg.codec_cfg.spk_vol_reg = CODEC_FRR_HW6; 
	}
    codec_mask &= 0xF;

    RESET_CFG->b.CODECS = codec_mask;

    for ( slot=0; slot<N_CODECS; slot++ )
    {    
    	unsigned fint, nint;
        /*--- unsigned int s_time, e_time, wait; ---*/
        if ( 0 == ( codec_mask & ( 1 << slot )))
           continue; 

        /*--- wait = 0; ---*/
        
        nint = Disable_Hardware_Interrupt((unsigned int ) -1); 
        fint = Disable_Hardware_FastInterrupt((unsigned int ) -1 );

        FIXVAL_REG->r[1] = 0xaaaaaaaa;  /* löscht ISDNSOF */ 
        /*--- s_time = *UBIK2_TIMER_TPC(USER_TIMER); ---*/
        while (( *UBIK2_RAWIRQ & UBIK2_IRQSTAT_ISDNSOF ) == 0 )  /* warten bis SOF-Interrrupt */ 
            /*--- {wait++; s_time = *UBIK2_TIMER_TPC(USER_TIMER);} ---*/
            ;
		/* CODEC im 3. PCM- slot FS -> Reset aufheben Zeitigstens im 4. Slot, 3,9us per Slot */ 
    	/* vom Erkennen des SOF bis Reset Weg nehmen, brauchen wir uncached bei 48Mhz etwa 5us */
    	/* Sleep_us(0) Aufruf braucht uncached bei 48Mhz min. 7us */
    	/* Sleep_us(1) Aufruf braucht uncached bei 48Mhz min. 7us */
    	/* Sleep_us(2) Aufruf braucht uncached bei 48Mhz min. 9us */
    	/* Sleep_us(3) Aufruf braucht uncached bei 48Mhz min. 9us */
    	/* Sleep_us(4) Aufruf braucht uncached bei 48Mhz min. 11us */
    	/* Sleep_us(32) Aufruf braucht uncached bei 48Mhz min. 37us */
        Sleep_us( 32 );  /* wir nehmen den Reset Zeitigstens hinter dem 8. Slot (in EX1) weg/uncachced hinter dem 10. (in EX3) */

        RESET_CFG->b.CODECS &= ~(1 << slot);
        /*--- e_time = *UBIK2_TIMER_TPC(USER_TIMER); ---*/
        Sleep( 4 );
        Enable_Hardware_FastInterrupt( fint );
        Enable_Hardware_Interrupt( nint ); 

        /*--- DBG( DID_TRC, ( "(%d) wait: %d, time: %d", slot, wait, e_time - s_time )); ---*/

        if ( 0 == ( CODEC_REG[slot].CODSTAT & 1 ))
        {
            DBG( DID_ERR, ( "(error codecs_reset) slot (%u)", slot ));
            ASSERT( 0 );
        };

        CODEC_REG[slot].CODPWRMGMT = STDBY;
        Sleep( 100 );
        CODEC_REG[slot].CODMISCCTRL.r = 2;   /* disable calibration */ 

        CODEC_REG[slot].CODTMCTRL.r = 0;               /* all test modes disabled */

        codecs_set_mic_vol( (unsigned)slot, g_ab_cfg.codec_cfg.mic_vol_ddB ); 

        CODEC_REG[slot].CODSPKVOLCTR = g_ab_cfg.codec_cfg.spk_vol_reg;
        CODEC_REG[slot].CODSTVOLCTRL = 0;

        CODEC_REG[slot].CODPTSEL.r = 0xdc;

        DBG( DID_INFO, ( "(%d) codec reset done", slot ));
        
    }
    Sleep( 1 );
    
    return 1;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void codecs_power_mgmt( ULONG slot, BOOL power_up )
{
    ASSERT( slot < N_CODECS );    
    ASSERT( CODEC_REG[slot].CODSTAT == 1 );  /* reset done */
    if ( CODEC_REG[slot].CODSTAT != 1 )
        return;
    if ( power_up & CODEC_CLIP ) 
    { /* verhindern von Echo nach PCM */ 
        if (( power_up & ( CODEC_POWERUP )) == CODEC_POWERUP )
            CODEC_REG[slot].CODPWRMGMT = ALL_PWR_UP;
        else
        {
            DBG( DID_INFO, ("RX_ONLY (%d)", slot ));
            CODEC_REG[slot].CODPWRMGMT = RX_ONLY;
        }
    }
    else if (( power_up & ( CODEC_POWERUP | CODEC_RING )) == CODEC_POWERUP )
    {
        DBG( DID_INFO, ("ALL_PWR_UP (%d)", slot ));
        CODEC_REG[slot].CODPWRMGMT = ALL_PWR_UP;
    }
    else
    {
        DBG( DID_INFO, ("STDBY (%d)", slot ));
        CODEC_REG[slot].CODPWRMGMT = STDBY;
    }
}

/*-------------------------------------------------------------------------------------*\
 * S L I C
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * sets ring lines 
\*-------------------------------------------------------------------------------------*/
static void slic_toggle_ring( int slot )
{
    ASSERT( slot < N_SLICS );

    /* A - ring */ 
    if ( GPIO_REG->OUT.r[0] & RING_A_MASK( slot ))
        GPIO_ClearBit( UBIK2_GPIO_RING_A_BIT( slot ));
    else
        GPIO_SetBit( UBIK2_GPIO_RING_A_BIT( slot ));
    /* B - ring */ 
    if ( GPIO_REG->OUT.r[0] & RING_B_MASK( slot ))
        GPIO_ClearBit( UBIK2_GPIO_RING_B_BIT( slot ));
    else
        GPIO_SetBit( UBIK2_GPIO_RING_B_BIT( slot ));
#if 0    
    DBG( DID_TRC, ( "slic ring (%u): %u %u", 
            slot, 
            GPIO_REG->OUT.r[0] & RING_A_MASK( slot ) ? 1 : 0, 
            GPIO_REG->OUT.r[0] & RING_B_MASK( slot ) ? 1 : 0 ));
#endif    
}

/*-------------------------------------------------------------------------------------*\
 * sets RING_A, RING_B
\*-------------------------------------------------------------------------------------*/
void slic_set_ring( int slot, int a, int b )
{
    ASSERT( slot < N_SLICS );

    /* inverse Ansteuerung der RINGINV-Leitungen ab Rev. 3 */ 
    if (( GetDeviceVersion( ) & 0xff ) > 2 ) 
    {
        a = ! a;
        b = ! b;
    }

    if ( a ) 
        GPIO_SetBit( UBIK2_GPIO_RING_A_BIT( slot ));
    else
        GPIO_ClearBit( UBIK2_GPIO_RING_A_BIT( slot ));

    if ( b ) 
        GPIO_SetBit( UBIK2_GPIO_RING_B_BIT( slot ));
    else
        GPIO_ClearBit( UBIK2_GPIO_RING_B_BIT( slot ));

    DBG( DID_INFO, ( "slic ring (%u): %u %u", 
                slot, 
                GPIO_REG->OUT.r[0] & RING_A_MASK( slot ) ? 1 : 0, 
                GPIO_REG->OUT.r[0] & RING_B_MASK( slot ) ? 1 : 0 ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void slic_enable_ring( unsigned slot, int on_off )
{
	ASSERT( slot <= N_SLICS );
	DBG( DID_TRC, ( "slic_enable_ring: %s", on_off ? "ON" : "OFF" ));

	if ( on_off ) 
	{
	   GPIO_SetBit( GPIO_SLIC_EN_BIT( slot ));    /* switch off prev limit in slic */ 
	}   
	else
	{
	   GPIO_ClearBit( GPIO_SLIC_EN_BIT( slot ));
	}
}

/*-------------------------------------------------------------------------------------*\
 * level of hook input of slict no. slot  
 * pin is LOW active
\*-------------------------------------------------------------------------------------*/
static ULONG slic_get_hook_state( ULONG slot )
{
    ULONG hook;
#if !defined(NDEBUG)
    static ULONG hook_state[4] = { 0x80, 0x80, 0x80, 0x80 };
#endif    
    
    ASSERT( slot < N_SLICS );

    hook = ( GPIO_REG->IN.r[0] >> ( 10 + slot * 3 )) & 1; 
    hook = hook == 1 ? _ONHOOK : _OFFHOOK;

#if !defined(NDEBUG)
    if ( hook_state[slot] & 0x80 )
    {    
        DBG( DID_TRC, ("(%u) %s", slot, hook == _OFFHOOK ? "_OFFHOOK" : "_ONHOOK" )); 
        hook_state[slot] = hook & 1;
    }
    else if ( hook_state[slot] ^ hook )
    {
        DBG( DID_INFO, ("(%u) %s", slot, hook == _OFFHOOK  ? "_OFFHOOK" : "_ONHOOK" )); 
        hook_state[slot] = hook;
    }
#endif    
    return hook;
}
/*-------------------------------------------------------------------------------------*\
 * ttx on off is set via enable/disable GPIO DIS, PWM 0 is always on 
\*-------------------------------------------------------------------------------------*/
void ttx_switch( int slot, BOOL onoff )
{
    ASSERT( slot >= 0 && slot < N_CODECS );

    if ( onoff )
        GPIO_EnableFunc( UBIK2_GPIO_TTX_BIT( slot )); 
    else
        GPIO_DisableFunc( UBIK2_GPIO_TTX_BIT( slot ));
}
/*-------------------------------------------------------------------------------------*\
 *                          GPIO for slot number ...
 * function    mode      1         2         3          4
 * ---------------------------------------------------------
 * PWM         out       0         1         2           3
 * _USE_TTX_   out       4         5         6           7
 * RINGINV_A   out       8        11        14          17  
 * RINGINV_B   out       9        12        15          18
 * OFFOOK      in       10        13        16          19          
 *
 * return: number of slics
\*-------------------------------------------------------------------------------------*/
unsigned slics_reset( void )
{
   	int slot, last_slic;

    ASSERT( GPIO_REG != NULL );
    ASSERT( PWM_REG != NULL );

    /* setup PWM for generation of 48V and _USE_TTX_ 0...3 */ 
    PWM_REG->CMP[0] = 0x017F017F;  /* PWM0: sym.  */ 
	switch (*CountryAddrPtr) {
	case _COUNTRY_OEST_:
    	PWM_REG->CMP[1] = 0x03FF03FF;  /* PWM1: 12kHz  */ 
		break;
	default:
    	PWM_REG->CMP[1] = 0x02FF02FF;  /* PWM1: 16kHz  */ 
	}
    PWM_REG->CTRL =  0x05 | UBIK2_PWM_CTRL_AB_HIGHVOL;    /* 11 -> source is PWM0 == 32 kHz */ 

#if !defined(AR7_FON2)
    GPIO_EnableFunc( UBIK2_GPIO_PWM_BIT( 0 )); /* enable 48 V */ 
#endif

    /* Erkennen der HW-Version der SLICS anhand pull Widerstand an RINGINV für 1. Slic -> auf Eingang schalten */ 
    if (( GetDeviceVersion() & 0xff ) < 3 )
    {
        GPIO_SetInput( 8U ); 
        GPIO_SetInput( 9U ); 
        if ( 0 == ( GPIO_REG->IN.r[0] & RING_A_MASK( 0 ))) {/* wenn PULL-DOWN -> Version 3 */ 
			DBG( DID_INFO, ( "slics_reset Set HW-Version %d to HW-Version 3", (GetDeviceVersion() & 0xff)));
            SetDeviceRevision( 3 );
		}
    }
	last_slic = 0;
	N_SLICS = N_CODECS; 
    for ( slot=0; slot<N_CODECS; slot++ )
    {

#if defined(_USE_POTS_)
		if (MaxPotsCodecSlot == 0) { /*  POTS-Slic wird nur einmal initialisiert */
			GPIO_SetInput( 8U + slot * 3 ); /* for Test */
			GPIO_SetInput( 9U + slot * 3 ); /* for Test */
			if ((( GetDeviceVersion() & 0xff ) >= 3 ) && ( GPIO_REG->IN.r[0] & RING_A_MASK( slot ))) {

				if (FirstPotsCodecSlot >= N_CODECS) {
					FirstPotsCodecSlot = (unsigned int)slot; 
				}
				if ((MaxPotsCodecSlot == 0) && (slot == (N_CODECS-1))) MaxPotsCodecSlot = (unsigned int)N_CODECS; 

				GPIO_SetOutput( 4U + slot ); /* /CID */
				GPIO_SetBit( 4U + slot ); /* /CID */
				GPIO_SetOutput( 8U + slot * 3 ); /* /OH */ 
				GPIO_SetBit( 8U + slot * 3 ); /* /OH */ 
				GPIO_SetInput( 9U + slot * 3 );  /* /OH_Done */ 
				GPIO_SetBit( 9U + slot * 3 ); /* /OH_Done */ 
				GPIO_SetInput( 10U + slot * 3 ); /* /RING */
				/* set level for power mgmt off hook event -> low active -> set to 0 */
				GPIO_REG->EXTLVL.b.OFFHOOK_0_3 &= ~( 1 << slot );
				DBG( DID_INFO, ( "slics_reset (%d) POTS_SLIC found", slot));
				SLIC_Error_[slot+1] = SLIC_ERROR_NOSLIC;
				continue;
			}
		}
		if (slot >= FirstPotsCodecSlot) {
			if (MaxPotsCodecSlot == 0) MaxPotsCodecSlot = slot; 
			SLIC_Error_[slot+1] = SLIC_ERROR_NOSLIC;
			DBG( DID_INFO, ( "slics_reset (%d) NO_SLIC found", slot));
			continue;
		}
#endif /*--- #if defined(_USE_POTS_) ---*/
		{
			/* set GPIO for RINGIN A/B as output */ 
			GPIO_SetOutput( 8U + slot * 3 ); 
			GPIO_SetOutput( 9U + slot * 3 ); 
			GPIO_SetInput( 10U + slot * 3 ); 
			/* set level for power mgmt off hook event -> low active -> set to 0 */
			GPIO_REG->EXTLVL.b.OFFHOOK_0_3 &= ~( 1 << slot );
			/* set initial state of ring A/B to 1 */ 
			/* auf hochohmig setzen -> wenn offhook -> noslic */ 
			slic_set_ring( slot, RING_A_TEST, RING_B_TEST );
			Sleep( 100 );
			if ( _OFFHOOK == slic_get_hook_state( slot ) )
			{
				GPIO_SetInput( 8U + slot * 3 ); 
				GPIO_SetInput( 9U + slot * 3 ); 
				SLIC_Error_[slot+1] = SLIC_ERROR_NOSLIC;
    			DBG( DID_INFO, ( "slics_reset (%d) NO_SLIC found", slot));
				continue;
			}
			last_slic = slot+1;
			DBG( DID_INFO, ( "slics_reset (%d) SLIC found", slot));
			SLIC_Error_[slot+1] = SLIC_NOERROR;
			GPIO_SetOutput( GPIO_SLIC_EN_BIT( slot ));
			slic_enable_ring( slot, 0 );
			/* _USE_TTX_ */ 
			GPIO_DisableFunc( UBIK2_GPIO_TTX_BIT( slot )); 
			GPIO_SetInput( UBIK2_GPIO_TTX_BIT( slot )); /* TTX Pin als Input, sonst Störungen */
			/*--- GPIO_SetOutput( UBIK2_GPIO_TTX_BIT( slot )); ---*/
			GPIO_ClearBit( UBIK2_GPIO_TTX_BIT( slot ));
#if defined(_USE_TTX_)        
			/* enable _USE_TTX_ ( 12/16 kHz ) for slots in PWM */ 
			PWM_REG->CTRL |= UBIK2_PWM_CTRL_AB_TTX( slot ); 
#endif        
		}
    }
#if defined(_USE_POTS_)
	N_SLICS = FirstPotsCodecSlot;
#else
	N_SLICS = last_slic;
#endif /*--- #if defined(_USE_POTS_) ---*/
    DBG( DID_INFO, ( "slics_reset done, {%d available}", N_SLICS ));

    return (unsigned)N_SLICS;
}

/*-------------------------------------------------------------------------------------*\
 * setting of timeslots
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct 
{
    int  pcm_rx1_slot;
    int  pcm_tx1_slot;
    int  pcm_rx2_slot;
    int  pcm_tx2_slot;
} codec_capi_slot_id[MAX_AB_SLOTS+MAX_ROUTING_SLOTS];

struct 
{
    int capi_slot_id;           /* index as given by capi */
    int  pcm_tx_slot;           /*  enum _pcm_tx_slot */

} g_pcm_ref_tab[] = 
{
    { 0,                S0B1 },
    { 1,                S0B2 },
    { 2,                FIX_SILENCE }, /* unbenutzt */
    { 3,                FIX_SILENCE }, /* unbenutzt */
    { 4,                EX1 }, /* NT-Bus B1 */
    { 5,                EX2 }, /* NT-Bus B2 */
    { 6,                FIX_SILENCE }, /* POTS */
    { 7,                FIX_SILENCE }, /* SIP mapping */
    { 8,                FIX_SILENCE }, /* SIP mapping */
    { 9,                FIX_SILENCE }, /* SIP mapping */
    { _V23_CLIP_SLOT_,  FIX_V23CLIP },
    { OFFTIMESLOT,      FIX_SILENCE },
    { 0 + 0x80,         CO1 },
    { 1 + 0x80,         CO2 },
    { 2 + 0x80,         CO3 },
    { 3 + 0x80,         CO4 },
#if 0
    { -1,               DTMF1 },
    { -1,               DTMF2 },
    { -1,               DTMF3 },
    { -1,               DTMF4 },

    { -1,               S0E }, 
    { -1,               S0D },
    { -1,               EX1 },
    { -1,               EX2 }, 
    { -1,               EX3 }, 
    { -1,               EX4 }, 
    { -1,               M1 },
    { -1,               M1_16Mode },
    { -1,               M2 },
    { -1,               M2_16Mode },
    { -1,               M3 },
    { -1,               M3_16Mode }, 
    { -1,               M4_D },
    { -1,               RESERVED }, 
    { -1,               PTY1 },
    { -1,               PTY2 }, 
    { -1,               PTY3 }, 
    { -1,               PTY4 }, 
    { -1,               PTY5 }, 
    { -1,               PTY6 }, 
    { -1,               FIXVAL1 },
    { -1,               FIXVAL2 },
    { -1,               FIXVAL3 }, 
    { -1,               FIXVAL4 }, 
    { -1,               FIXVAL5 }, 
#endif
    { PCM_INVALID_SLOT, PCM_INVALID_SLOT}
} ;

const int g_pcm_addr_tab[DTMF4+4] = 
{
    RX_B1, RX_B2, INVALID_ADDR, INVALID_ADDR, /* S0 Slot 0-3 */ 
    RX_CO1, RX_CO2, RX_CO3, RX_CO4, /* Codecs Slot 4-7 */
    RX_EX1, RX_EX2, RX_EX3, RX_EX4, /* external Slot 8-11 */
    RX_M1, INVALID_ADDR, RX_M2, INVALID_ADDR, RX_M3, INVALID_ADDR, RX_M4D, INVALID_ADDR, /* Manhatten Slot 12-19 */
    RX_P1A, RX_P2A, RX_P3A, RX_P4A, RX_P5A, RX_P6A, /* 3PTY-Adder Slot 20-25 */ 
	INVALID_ADDR, INVALID_ADDR, INVALID_ADDR, INVALID_ADDR, INVALID_ADDR, /* Fix Value Slot 26-30 */
	INVALID_ADDR, /* Slot 31 */
    RX_DTMF1,RX_DTMF2, RX_DTMF3, RX_DTMF4 /* virtual Slot 32-35 */
} ;

struct _dtmf_clip g_dtmf_clip[2];  /* writing buffers with DTMF samples to FIXVAL 4/5 registers in FiRQ in order to generate DTMF tones */ 

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcm_reset( void )
{
    unsigned i;

#if defined(USE_PCM_SYNTH)
    DBG( DID_INFO, ( "SoftOscillator version" ));
#endif    

    /*--- GPIO_SetOutput( 24U ); ---*/ /* PCM_RX auf output und '1', damit wir 0xFF auf EX4 bekommen */
    /*--- GPIO_SetBit( 24U ); ---*/
    for ( i=0; i<(MAX_AB_SLOTS+MAX_ROUTING_SLOTS); i++ )
    {
        g_slot_con[i].rx.f_changed = FALSE;
        g_slot_con[i].rx.f_lock = FALSE;
        g_slot_con[i].rx.next = FIX_SILENCE;
        g_slot_con[i].rx.curr = PCM_INVALID_SLOT;
        g_slot_con[i].rx.adder = NOT_IN_USE;
        g_slot_con[i].tx.f_changed = FALSE;
        g_slot_con[i].tx.curr = PCM_INVALID_SLOT;
        g_slot_con[i].tx.next = PCM_INVALID_SLOT;
        SET_3PTY_STATE( i, _3PTY_OFF ); 
        g_slot_con[i].ptys[0] = PCM_INVALID_SLOT;
        g_slot_con[i].ptys[1] = PCM_INVALID_SLOT;
        g_slot_con[i].ptys[2] = PCM_INVALID_SLOT;
		codec_capi_slot_id[i].pcm_rx1_slot = PCM_INVALID_SLOT;
		codec_capi_slot_id[i].pcm_tx1_slot = PCM_INVALID_SLOT;
		codec_capi_slot_id[i].pcm_rx2_slot = PCM_INVALID_SLOT;
		codec_capi_slot_id[i].pcm_tx2_slot = PCM_INVALID_SLOT;
    }

    /* reset 3 pty adder status */
    for ( i=0; i<N_3PTY_ADD; i++ )
    {
        g_3pty_adds[i].dest = NOT_IN_USE;  
    }
    g_3pty_groups[0].adds[0] = NOT_IN_USE;
    g_3pty_groups[1].adds[1] = NOT_IN_USE;
    g_3pty_groups[1].adds[2] = NOT_IN_USE;

    Disable_Hardware_FastInterrupt( UBIK2_IRQSTAT_ISDNSOF );

    g_dtmf_clip[0].slot = -1; 
    g_dtmf_clip[0].ctr = 0;
    g_dtmf_clip[0].p_buf = NULL;
    g_dtmf_clip[1].slot = -1; 
    g_dtmf_clip[1].ctr = 0;
    g_dtmf_clip[1].p_buf = NULL;

    /* is written in Fast INterrupt */ 
    FIXVAL_REG_SHADOW.b.SILENCE =      0xFF; /* hier kein  0xAA, weil wir bei S0 0xFF senden muessen */
    FIXVAL_REG_SHADOW.b.DEFAULT_TONE = PCM_SILENCE;
    FIXVAL_REG_SHADOW.b.SPECIAL_TONE = PCM_SILENCE;
    FIXVAL_REG_SHADOW.b.V23 =          PCM_SILENCE;
    FIXVAL_REG_SHADOW.b._DTMF_ =       PCM_SILENCE;

    *FIXVAL_REG = FIXVAL_REG_SHADOW;

	pcm_route_manhattan(0, PCM_INVALID_SLOT, PCM_INVALID_SLOT);
	pcm_route_manhattan(1, PCM_INVALID_SLOT, PCM_INVALID_SLOT);
	pcm_route_manhattan(2, PCM_INVALID_SLOT, PCM_INVALID_SLOT);
    /* enable fast irq for 8 kHz */ 
    Enable_Hardware_FastInterrupt( UBIK2_IRQSTAT_ISDNSOF );

    DBG( DID_INFO, ( "pcm reset done ..." ));
}
/*-------------------------------------------------------------------------------------*\
 * translate capi representation of tx_slot to UBIK2 pcm_router timeslot number ( enum _pcm_tx_slot )
\*-------------------------------------------------------------------------------------*/
static unsigned pcm_get_ref_idx( unsigned capi_slot_id )
{
   int i = 0;

   while ( g_pcm_ref_tab[i].capi_slot_id != PCM_INVALID_SLOT )
   {
      if ( g_pcm_ref_tab[i].capi_slot_id == ( capi_slot_id & 0xff ))
         return i;
      i++;
   }
   return PCM_INVALID_SLOT;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void pcm_set_capi_slot_to_txslot( unsigned capi_slot_id, int txslot )
{
   	int i = 0;

	while ( g_pcm_ref_tab[i].capi_slot_id != PCM_INVALID_SLOT )
	{
      	if ( g_pcm_ref_tab[i].capi_slot_id == ( capi_slot_id & 0xff )) {
			g_pcm_ref_tab[i].pcm_tx_slot = txslot;
			return;
      	}
      	i++;
	}
	ASSERT(0); 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void pcm_clear_txslot(int txslot)
{
   	int i = 0;

	while ( g_pcm_ref_tab[i].capi_slot_id != PCM_INVALID_SLOT )
	{
      	if ( g_pcm_ref_tab[i].pcm_tx_slot == txslot) {
			g_pcm_ref_tab[i].pcm_tx_slot = FIX_SILENCE;
			return;
      	}
      	i++;
	}
    DBG( DID_TRC, ( "pcm_clear_txslot %x not found\n", txslot ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int pcm_get_rx_addr( ULONG tx )
{
    if (tx > DTMF4)
   		return INVALID_ADDR; 
	return g_pcm_addr_tab[tx];
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int pcm_read_rx( unsigned rx )
{
    int rx_addr, tx;

    ASSERT( rx != PCM_INVALID_SLOT );
    rx_addr = pcm_get_rx_addr(rx);
    if ( rx_addr == INVALID_ADDR )
    {
        if (rx != FIX_SILENCE) {
        	DBG( DID_ERR, ( "pcm_read_rx: %x -> invalid rx_addr -> set to PCM_INVALID_SLOT", rx));
		}
        return PCM_INVALID_SLOT; 
    }
    tx = ( int )( PCM_ROUTER_REG->r[(( rx_addr & 0xff00 ) >> 8 ) & 0xff] >> 8 * ( rx_addr & 0xff )) & 0x1f; 
    return tx;
}
/*-------------------------------------------------------------------------------------*\
 * receiver rx_idx switched to sender tx_slot on PCM bus 
 * pcm_rx, pcm_tx: numbers on pcm bus
\*-------------------------------------------------------------------------------------*/
static void pcm_set_rx( ULONG pcm_rx, ULONG pcm_tx )
{
    int rx_addr;
    unsigned slot_offs;
    unsigned reg_offs;
    
    rx_addr = pcm_get_rx_addr( pcm_rx );
    if ( rx_addr == INVALID_ADDR )
    {
		if (pcm_rx != FIX_SILENCE) {
        	DBG( DID_ERR, ( "pcm_set_rx: invalid rx_addr(%x;%x) ....",pcm_rx,pcm_tx  ));
		}
        return;
    }
    DBG( DID_INFO, ( "%s=%s ", 
                dbg_value( g_debug_rx_slot, rx_addr ),
                dbg_value( g_debug_tx_slot, (unsigned int)(pcm_tx & 0x1F) ))); 


	if ((pcm_rx >= EX1) && (pcm_rx <= EX4)) {
		SetExternalDeviceRxSlot((unsigned int)(pcm_rx - EX1), (unsigned int)pcm_tx); 
	}

    slot_offs = rx_addr & 0xf;
    ASSERT( slot_offs < 6 );
    reg_offs = (( rx_addr & 0xf00 ) >> 8 ) + (( slot_offs >> 2 ) & 1 );
    ASSERT( reg_offs < 9 );
    slot_offs = slot_offs >> 2 ? slot_offs & 1 : slot_offs;
    ASSERT( slot_offs < 4 );
    /*--- DBG( DID_TRC, ( "reg_offs: %d, slot_offs: %d, tx_value: 0x%02X", reg_offs, slot_offs,( pcm_tx & 0x1fL ) << 8 * slot_offs )); ---*/
    PCM_ROUTER_REG->r[reg_offs] &= ~( 0xffL << 8L * slot_offs );
    PCM_ROUTER_REG->r[reg_offs] |=  ( pcm_tx & 0x1fL ) << 8 * slot_offs; 
    return;
}
/*-------------------------------------------------------------------------------------*\
pty_add:    idx of pty adder to use 
pcm_tx_a:   pcm slot no of pty 2 
pcm_tx_b:   pcm slot no of pty 3  
pcm_dest    pcm slot no of pty 1 
\*-------------------------------------------------------------------------------------*/
static void pcm_3pty_set_adder( ULONG pty_add_idx, ULONG pcm_tx_a, ULONG pcm_tx_b, ULONG pcm_dest )
{
    ULONG slot_offs, reg_offs;

    ASSERT( pty_add_idx < 6 );
    
    DBG( DID_INFO, ( "3PTY: %s/%s -> %s", 
                dbg_value( g_debug_tx_slot, (unsigned int)pcm_tx_a ),
                dbg_value( g_debug_tx_slot, (unsigned int)pcm_tx_b ),
                dbg_value( g_debug_tx_slot, (unsigned int)pcm_dest )));

    slot_offs = pty_add_idx >> 2 ? pty_add_idx & 1 : pty_add_idx;
    ASSERT( slot_offs < 4 );
    reg_offs = (( RX_P1A & 0xf00 ) >> 8 ) + ( pty_add_idx >> 2 );

    PCM_ROUTER_REG->r[reg_offs] &= ~( 0xffL << 8 * slot_offs );
    PCM_ROUTER_REG->r[reg_offs] |=  (( pcm_tx_a & 0x1fL ) << 8 * slot_offs ); 
    reg_offs += 2;
    PCM_ROUTER_REG->r[reg_offs] &= ~( 0xffL << 8 * slot_offs );
    PCM_ROUTER_REG->r[reg_offs] |=  (( pcm_tx_b & 0x1fL ) << 8 * slot_offs ); 
    
	if ((pcm_dest >= CO1) && 
		((pcm_dest < PCMSLOT_CODEC(N_SLICS)) && (g_slot_con[pcm_dest-CO1].rx.f_lock))) {
		g_slot_con[pcm_dest-CO1].rx.next = (int)PCMSLOT_3PTY( pty_add_idx );
		g_slot_con[pcm_dest-CO1].rx.f_changed = TRUE;;
		DBG( DID_TRC, ( "3PTY set rx of codec %d ignored -> set rx.next to %s", (pcm_dest - CO1), dbg_value( g_debug_tx_slot, (unsigned int)PCMSLOT_3PTY( pty_add_idx ) ) ));
	} else {
    	/* connect adder to pcm_dest */
    	pcm_set_rx( pcm_dest, PCMSLOT_3PTY( pty_add_idx ));
	}
    return;
}
/*-------------------------------------------------------------------------------------*\
 * sucht nach freiem Adder, belegt ihn und gibt Index zurück, sonst -1
\*-------------------------------------------------------------------------------------*/
int pcm_occupy_add( unsigned pcm_dest )
{
    unsigned i = 0;

    for ( i=0; i<N_3PTY_ADD; i++ )
    {
        if ( g_3pty_adds[i].dest == NOT_IN_USE )
        {
            g_3pty_adds[i].dest = pcm_dest;  

			DBG( DID_3PTY, ( "pcm_occupy_add: used {%d}", i )); 
			return i;
        }
    }
	DBG( DID_TRC, ( "pcm_occupy_add: nothing free " )); 
	return -1;
}
/*-------------------------------------------------------------------------------------*\
 * releases one adder
\*-------------------------------------------------------------------------------------*/
unsigned pcm_rel_add( int add_idx )
{
    unsigned old;

    if ( add_idx < 0 || add_idx > 5 )
        return -1;
    
    old = g_3pty_adds[add_idx].dest;
#if !defined(NDEBUG)
    if ( g_3pty_adds[add_idx].dest == NOT_IN_USE )
    {
        DBG( DID_WARN, ( "pcm_rel_add: {%d} is not used", add_idx )); 
    }
#endif    
    g_3pty_adds[add_idx].dest = NOT_IN_USE;
    DBG( DID_TRC, ( "pcm_rel_add: free {%d}", add_idx )); 
    return old;
}
/*-------------------------------------------------------------------------------------*\
 * look for free 3pty adder group 
 * returns index of free group or -1
\*-------------------------------------------------------------------------------------*/
static int pcm_get_free_3pty_group( void )
{
    int i;

    for ( i=0; i<2; i++ )
    {
        if ( g_3pty_groups[i].adds[0] == NOT_IN_USE )
        {
            DBG( DID_INFO, ( "pcm_get_free_3pty_group: {%d}", i ));
            return i;
        }
    }
    DBG( DID_WARN, ( "pcm_get_free_3pty_group: no 3pty group available." ));
    return -1;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void pcm_3pty_group_rel_idx( unsigned group_idx  )
{
    unsigned j, addidx; 

    ASSERT( group_idx < 2 );

    DBG( DID_INFO, ( "pcm_3pty_group_rel: {%d}", group_idx ));
    for ( j=0; j<3; j++ )
    {/* adder freigeben */ 
        addidx = g_3pty_groups[group_idx].adds[j];
        if ( addidx != NOT_IN_USE ) {
        	pcm_rel_add( addidx );
        	g_3pty_groups[group_idx].adds[j] = NOT_IN_USE; 
		}
    }
}
/*-------------------------------------------------------------------------------------*\
 * releases all 3pty groups containing pty_id
\*-------------------------------------------------------------------------------------*/
static void pcm_3pty_group_rel( unsigned pty_id  )
{
    unsigned i, j; 

    for ( i=0; i<2; i++ )
    {
		for ( j=0; j<3; j++ )
        {
        	if ( g_3pty_groups[i].adds[j] != NOT_IN_USE )
            {
                if ( g_3pty_adds[g_3pty_groups[i].adds[j]].dest == pty_id )
                {
                    DBG( DID_INFO, ( "release 3pty_group %d for id {%d}", i, pty_id ));
                    pcm_3pty_group_rel_idx( i );
                    break;
                }
            }
        }
    }
}
/*-------------------------------------------------------------------------------------*\
 * setup 3 pty 
 * return: idx of 3pty group if success, otherwise -1
\*-------------------------------------------------------------------------------------*/
static int pcm_3pty_con( int ptys[3] )
{
    int i, j, pty2, pty3;

    /* look for free 3pty adder group */
    i = pcm_get_free_3pty_group(  );
    if ( i == -1 )
    {
        DBG( DID_WARN, ( "pcm_3pty_con: 3pty group not available ..." ));
        return -1;
    }
    /* mark party adders as used */
    j = pcm_occupy_add( ptys[0] ); 
    if ( j != -1 )
        g_3pty_groups[i].adds[0] = j;
    j = pcm_occupy_add( ptys[1] ); 
    if ( j != -1 )
        g_3pty_groups[i].adds[1] = j;
    j = pcm_occupy_add( ptys[2] ); 
    if ( j != -1 )
        g_3pty_groups[i].adds[2] = j;

    /* if one fails -> release all */ 
    for ( j=0; j<3; j++ )
    {
       if ( g_3pty_groups[i].adds[j] == NOT_IN_USE )
       { /* at least one of 3pty adder reservation failed -> release */ 
            pcm_3pty_group_rel_idx( i );
            return -1;
       }
    }

    for ( j=0; j<3; j++ )
    {
        pty2 = ( j + 1 ) < 3 ? j + 1 : j + 1 - 3;
        pty3 = ( j + 2 ) < 3 ? j + 2 : j + 2 - 3;
        pcm_3pty_set_adder( g_3pty_groups[i].adds[j], ptys[pty2], ptys[pty3], ptys[j] );
    }

    return i;
}
#if !defined(USE_PCM_SYNTH)    
/*-------------------------------------------------------------------------------------*\
 * FIRQ: Schreiben des DTMF-shadow registers für DTMF-clip und dual tone alerting
\*-------------------------------------------------------------------------------------*/
void pcm_write_dtmf( void )
{
    if ( g_dtmf_clip[FIX_V23_IDX].ctr ) {
		if ( g_dtmf_clip[FIX_V23_IDX].ctr == (unsigned)-1)
		{
			V23sendFSK( ); /* set FIXVAL_REG_SHADOW.b.V23 */ 
		} else {
			FIXVAL_REG_SHADOW.b.V23 = *g_dtmf_clip[FIX_V23_IDX].p_buf++; 
			--g_dtmf_clip[FIX_V23_IDX].ctr;
		}
	}

    if ( g_dtmf_clip[FIX_DTMF_IDX].ctr )
    {
        FIXVAL_REG_SHADOW.b._DTMF_ = *g_dtmf_clip[FIX_DTMF_IDX].p_buf++;
        --g_dtmf_clip[FIX_DTMF_IDX].ctr;
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(PCM_SOF_IN_C) && !defined(USE_PCM_SYNTH)
void pcm_set_fixvalues( void )
{
	static unsigned int g_next_default_tone;
	static unsigned int g_next_special_tone;

	pcm_write_dtmf( );

    FIXVAL_REG_SHADOW.b.DEFAULT_TONE = SinPCMtab320[g_next_default_tone];
    g_next_default_tone += 17;
    if ( g_next_default_tone >= 320 )
        g_next_default_tone -= 320;
    FIXVAL_REG_SHADOW.b.SPECIAL_TONE = SinPCMtab320[g_next_special_tone];
    g_next_special_tone += 18;
    if ( g_next_special_tone >= 320 )
        g_next_special_tone -= 320;
	FIXVAL_REG->r[1] = FIXVAL_REG_SHADOW.r[1];  /* löscht ISDNSOF */ 
}
#endif
/*-------------------------------------------------------------------------------------*\
 * routing:  rx -> manhattan -> tx in pcm router register
 * manh: 0..2
 * rx/tx:   0..9 (S0B1/B2,???), 0x80..0x83 )
\*-------------------------------------------------------------------------------------*/
void pcm_route_manhattan( unsigned manh, int rx, int tx )
{
    int  i, _rx, _tx, _manh;

    ASSERT( manh < 3 );

    DBG( DID_INFO, ( "pcm_route_manhattan (%d) 0x%02X 0x%02X", 
                manh,
                ( unsigned char ) rx,
                ( unsigned char ) tx ));

    /* convert to pcm slot numbers */ 
    _manh = PCMSLOT_MANH( manh );

	pcm_clear_txslot(_manh); /* immer Tabelle loeschen */
    i = pcm_get_ref_idx( rx );
    if ( i == PCM_INVALID_SLOT ) {
		DBG( DID_INFO, ( "pcm_route_manhattan invalid slot rx: %x  -> set to FIX_SILENCE ", rx ));
		_rx = FIX_SILENCE;
	} else {
    	_rx = g_pcm_ref_tab[i].pcm_tx_slot;
#if defined(_USE_POTS_)
		if ((rx == 0x06) && (_rx == FIX_SILENCE) && (FirstPotsCodecSlot < MaxPotsCodecSlot)) {
			_rx = PCMSLOT_CODEC(FirstPotsCodecSlot);
		}
#endif /*--- #if defined(_USE_POTS_) ---*/
	}
    if ( tx == PCM_INVALID_SLOT ) {
		i = pcm_read_rx( _manh );
		if ( i != PCM_INVALID_SLOT ) {
			if (_manh == pcm_read_rx( i )) {
				DBG( DID_INFO, ( "pcm_route_manhattan set %s to FIX_SILENCE", dbg_value( g_debug_rx_slot, i ) ));
				pcm_set_rx( i, FIX_SILENCE);
			}
		}
    }

    pcm_set_rx( _manh, _rx );

    if ( tx != PCM_INVALID_SLOT )
    {
		if (((unsigned char)tx >= (unsigned char)0x80) && ((unsigned char)tx <= (unsigned char)0x83)) {
            /*--- int slot; ---*/
     		pcm_set_capi_slot_to_txslot(tx, _manh);
            pcm_set_rx( _rx, _manh );
            /*--- for (slot = 0; slot<(MAX_AB_SLOTS+MAX_ROUTING_SLOTS); slot++) { ---*/
                /*--- if ((codec_capi_slot_id[slot].pcm_rx1_slot == tx) || (codec_capi_slot_id[slot].pcm_tx1_slot == tx)) ---*/
                    /*--- Set_Timeslot_UBIK2_AB(slot, codec_capi_slot_id[slot].pcm_rx1_slot, codec_capi_slot_id[slot].pcm_tx1_slot, codec_capi_slot_id[slot].pcm_rx2_slot, codec_capi_slot_id[slot].pcm_tx2_slot); ---*/
            /*--- } ---*/
		} else if ((tx >= 7) && (tx <= 9)) {
            int slot;
     		pcm_set_capi_slot_to_txslot(tx, _manh);
            for (slot = 0; slot<(MAX_AB_SLOTS+MAX_ROUTING_SLOTS); slot++) {
				if ((codec_capi_slot_id[slot].pcm_rx1_slot == tx) ||
					(codec_capi_slot_id[slot].pcm_tx1_slot == tx) ||
					(codec_capi_slot_id[slot].pcm_rx2_slot == tx))
                	Set_Timeslot_UBIK2_AB(slot, codec_capi_slot_id[slot].pcm_rx1_slot, codec_capi_slot_id[slot].pcm_tx1_slot, codec_capi_slot_id[slot].pcm_rx2_slot, codec_capi_slot_id[slot].pcm_tx2_slot);
            }
        } else {
            i = pcm_get_ref_idx( tx );

			if ( i == PCM_INVALID_SLOT ) {
				DBG( DID_ERR, ( "pcm_route_manhattan invalid slot tx: %x  -> What to do??? ", tx ));
			} else {
        	    _tx = g_pcm_ref_tab[i].pcm_tx_slot;
				pcm_set_rx( _tx, _manh );
			}
        }
    }

    return;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void pcm_set_silence_or_restore_manh( int slot, ULONG pcm_rx) {
	if (( pcm_rx >= CO1 ) && ( pcm_rx < PCMSLOT_CODEC(N_SLICS))) {
		DBG( DID_TRC, ( "(%d) clear %s ignored", slot, dbg_value( g_debug_rx_slot, (unsigned int)pcm_rx ) ));
	} else {/* alle anderen ausser CODEC auf 0xFF schalten */
		int  i, _manh;
		for (i=0; i<3; i++) {
			_manh = PCMSLOT_MANH( i );
			if ((pcm_rx == pcm_read_rx( _manh )) && (_manh != pcm_read_rx((int)pcm_rx))) {
				DBG( DID_TRC, ( "(%d) restore %s to %s", slot,
					dbg_value( g_debug_rx_slot, _manh ), dbg_value( g_debug_rx_slot, (unsigned int)pcm_rx ) ));
				pcm_set_rx( pcm_rx, _manh );
				return;
			}
		}
		DBG( DID_TRC, ( "(%d) clear %s to FIX_SILENCE", slot, dbg_value( g_debug_rx_slot, (unsigned int)pcm_rx ) ));
		pcm_set_rx( pcm_rx, FIX_SILENCE );
	}
}

/*-------------------------------------------------------------------------------------*\
 * tempor. Setzen eines Timeslots für RX vorbereiten, aktueller Slot wird gemerkt
\*-------------------------------------------------------------------------------------*/
static void pcm_set_rx_tmp( int slot, int rx_next )
{
    /* Set_Timeslot kann asynchron gesetzt worden sein -> dann nach Ausschalten des tmp - Zustandes geforderten Slot einstellen */ 

	g_slot_con[slot].rx.f_lock = TRUE;
    if (g_slot_con[slot].rx.f_changed == FALSE)
    {
        g_slot_con[slot].rx.next = pcm_read_rx( PCMSLOT_CODEC( slot ) ); /* wegen restore */
		g_slot_con[slot].rx.curr = PCM_INVALID_SLOT; 
		g_slot_con[slot].rx.f_changed = TRUE;
    }
	DBG( DID_TRC, ( "(%d) pcm_set_rx_tmp -> %x ", slot, rx_next ));
	pcm_set_rx( PCMSLOT_CODEC( slot ), rx_next );
}
/*-------------------------------------------------------------------------------------*\
 * ******* EXPORTED FUNCTIONS **********************************************************
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * Reset_UBIK2_AB 
\*-------------------------------------------------------------------------------------*/
void Reset_UBIK2_AB( void ) 
{
#if defined(_USE_POTS_)
	int codecs = FirstPotsCodecSlot;
#else
	int codecs = (int)N_CODECS;
#endif /*--- #if defined(_USE_POTS_) ---*/
    DBG( DID_INFO, ( "Reset ..." ));

    pcm_reset( );
    slics_reset( );
    dtmf_reset( );
    lmr_reset( );
    codecs_reset(( 1 << codecs ) - 1 );

    *UBIK2_ISDN_LAWCFG = g_ab_cfg.law; 
    return;
}
/*-------------------------------------------------------------------------------------*\
 * Init_UBIK2_AB 
 * returns number of used codecs
 * called first in StartAnalog( )
\*-------------------------------------------------------------------------------------*/
int Init_UBIK2_AB( void )
{
    DBG( DID_INFO, ( "Init" ));

    if ( N_CODECS == 0 ) 
        return 0;

#if (USE_MONITOR == 1)
    Monitor_ab_init();
#endif

    Reset_UBIK2_AB( ); 

    return ( int ) N_CODECS;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int Start_UBIK2_AB( void ) 
{
    unsigned int slot;
    ULONG HOOKState = 0;

    DBG( DID_INFO, ( "Start" ));

    NoSLICSlots = (unsigned int)(-1);  /* set all slots to NOSLIC */ 

    for ( slot=0; slot<N_CODECS; slot++ ) 
    {
#if ( USE_MONITOR == 1 )
        if ( gf_ab_mode[slot] == MM_MONITOR_ONLY )
        {
            DBG( DID_INFO, ( "ignored" ));
            return NoSLICSlots; 
        }
#endif
        g_3pty_groups[slot].adds[0] = NOT_IN_USE;
        g_3pty_groups[slot].adds[1] = NOT_IN_USE;
        g_3pty_groups[slot].adds[2] = NOT_IN_USE;

        /*--- dtmf_init_slot( slot ); ---*/
        UBIK2_AB_State[slot] = CODEC_POWERDOWN;
		ringtoggle[slot] = 0;

        if (slot >= N_SLICS) {
            SLIC_Error_[slot+1] = SLIC_ERROR_NOSLIC;
		}

        if ( SLIC_Error_[slot+1] & ( SLIC_ERROR_NOSLIC | SLIC_ERROR_RING_HIGHVOLTAGE | SLIC_ERROR_TIP_HIGHVOLTAGE )) 
        { /* NOSLIC oder Fremdspannung */
            ;
        }
        else 
        {
        	slic_set_ring( slot, RING_A_ACTIVE, RING_B_ACTIVE );
            if ( SLIC_Error_[slot+1] == SLIC_NOERROR )
            {
                NoSLICSlots &= ~( 1<<slot );
            }
        	HOOKState |= slic_get_hook_state( slot ) << slot;   /* 1 = _OFFHOOK */
        }
        /*--- DBG( DID_TRC, ( "HOOKState: 0x%02X", HOOKState )); ---*/
    }    
    for ( ; slot<(MAX_AB_SLOTS + MAX_ROUTING_SLOTS); slot++ ) {
		SLIC_Error_[slot+1] = SLIC_ERROR_NOSLIC;
    }
    SLIC_Error_[0] = (unsigned char)MAX_AB_SLOTS + MAX_ROUTING_SLOTS;

    return ( NoSLICSlots & (( 1<<N_CODECS ) - 1));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned char *GetSlicError_UBIK2_AB( void ) 
{
    DBG( DID_TRC, ( "GetSlicError ..." ));
    return (unsigned char *) &SLIC_Error_[0];
}
/*-------------------------------------------------------------------------------------*\
 * called every 10 ms
 * reading DTMF, LMR, _OFFHOOK detection
 * returns HOOK state ( 1 -> OFFHOOK )
\*-------------------------------------------------------------------------------------*/
unsigned int Handle_Ints_UBIK2_AB( int PendingInt ) 
{
    unsigned int slot;
    unsigned int HOOKState = 0;
    unsigned dtmf_new; 

    dtmf_new = DTMF_REG->STAT.b.INT_DTMF;
    if ( dtmf_new )
    {
        lmr_handle_int( ); 
        DTMF_REG->STAT.r = CLR_INT_DTMF;
    }
    /* level metering */ 

    for ( slot=0; slot<(int)N_SLICS; slot++ ) 
    {
#if ( USE_MONITOR == 1 )
        if ( gf_ab_mode[slot] != MM_NORMAL_ONLY )
        {
            handle_monitor( slot, dtmf_new );
            if ( gf_ab_mode[slot] == MM_MONITOR_ONLY )
                continue;
        }
#endif
        /* ringing */
        if (( UBIK2_AB_State[slot] & (CODEC_POWERUP | CODEC_RING)) == (CODEC_POWERUP | CODEC_RING)) 
        {
            switch (*CountryAddrPtr) 
            { /*--- wir kommen alle 10 ms hier herein -> ---*/
            default: /*--- bei 25 Hz nur jedes 2. mal toglen (25 Hz == 40ms) ---*/
                if (ringtoggle[slot] & 1) {
					ringtoggle[slot]++;
                    break;
				}
            case _COUNTRY_OEST_: /*--- bei 50 Hz nur jedes mal toglen (50 Hz == 20ms) ---*/
            case _COUNTRY_FR_:
                /* if RING -> OFFHOOK detection only just before change, 
                   because line current used for OFFHOOK detection (capacitor) must settle, 
                   otherwise OFFHOOK is detected false */
				if ( slic_get_hook_state( slot ) == _OFFHOOK ) {
					if (ringtoggle[slot]++ >= 10) { /* OFFHOOK detection erst nach 100ms toggle */
						HOOKState |= 1 << slot;
					}
				} else if (ringtoggle[slot] & 1) {
					ringtoggle[slot]++;
				} else {
					ringtoggle[slot] = 1; /* reseten wegen Offhookdetection */
				}
                slic_toggle_ring( slot );
            }
        } else if (ringtoggle[slot] < 4) { /* OFFHOOK detection erst nach 40ms */
			ringtoggle[slot]++;
		} else {
        	if ( slic_get_hook_state( slot ) == _OFFHOOK ) {
            	NoSLICSlots &= ~(1<<slot);
            	HOOKState |= 1 << slot;
			}
        }
        if (( UBIK2_AB_State[slot] & CODEC_POWERUP ) == CODEC_POWERUP )
        {
            if (( UBIK2_AB_State[slot] & CODEC_RING ) == 0 )
            {    
                if ( dtmf_new )
                {
                    dtmf_handle_int( slot ); 
                }
            }
        }
   }  
   /* slots with no slics return ONHOOK */ 
   return ( NoSLICSlots | HOOKState );
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int GetSlots_UBIK2( void )
{
    return ( int ) N_CODECS;
}
/*-------------------------------------------------------------------------------------*\
 * level metering 
 * DetectLevel: 0 ... 7
 * if DetectLevel != -1 -> set level, else get level
 * returns 1 if level reached
\*-------------------------------------------------------------------------------------*/
unsigned int GetLMR_UBIK2_AB( int slot, int DetectLevel ) 
{
    ASSERT( slot < N_CODECS);
    if ((unsigned) slot >= N_CODECS )
        return 0;

#if defined(_USE_LMR_)        
    if ( DetectLevel >= 0 )
    {
        DetectLevel += 1;
        lmr_set_level( slot, DetectLevel );
    }
    else
    { 
        if ( LMR_IS_ACTIVE( slot ))
        {
            if ( g_lmr_status[slot].ctr >= g_lmr_level_table[g_lmr_status[slot].level].ctr_limit )
            {
                DBG( DID_INFO, ( "GetLMR (%d) ON", slot ));
                return 1;
            }
        }
    }    
#endif    
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * called in HandleAnalog( ) after get_dt
\*-------------------------------------------------------------------------------------*/
unsigned char GetDTMF_UBIK2_AB( int slot ) 
{
    unsigned char ret;
    
    ASSERT( slot < N_CODECS );
    if ((unsigned) slot >= N_CODECS )
        return KEY_INVALID;

#if ( USE_MONITOR == 1 ) && 0
    if ( gf_ab_mode[slot] == MM_MONITOR_ONLY )
        return KEY_INVALID;
#endif
    if ( DTMF_Value[slot] & DTMF_NOT_CONSUMED )
    {
#if !defined(NDEBUG)
        if ( DTMF_Value[slot] != KEY_INVALID )
            DBG( DID_WARN, ( "GetDTMF(%d) key = %d", slot, DTMF_Value[slot] & ~DTMF_NOT_CONSUMED )); 
#endif    
        ret = DTMF_Value[slot] & ~DTMF_NOT_CONSUMED;
        DTMF_Value[slot] = KEY_INVALID & ~DTMF_NOT_CONSUMED;
        return ret;
    }
    return KEY_INVALID;
}
/*-------------------------------------------------------------------------------------*\
 * used for DTMF_CLIP 
 * ==================
 * start code for calling number     'A' or 'D'
 * start code for redirecting number 'D'
 * start code for information values 'B'
 * end of information transfer       'C'
 * '0' .. '9'   
 * used for V23_CLIP
 * =================
 * Dual Tone Alerting Signal         'T'  2130 / 2750 Hz -16dBV +/-3,5 dB
 * ====
 * 0                                 TG to normal freq. ( 425/450 Hz ), not req.
 * zwei Festwertregister für DTMF- CLIP:
 * FIX_V23 für slot 0/2 und FIX_DTMF für slot 1/3
 * wenn entsprechendes FIX_VAL- Register aktuell in Benutzung ist -> return DTMF_BUSY
\*-------------------------------------------------------------------------------------*/
int SetDTMF_TGS_UBIK2_AB( int slot, char DTMFTone ) 
{
    int slot_group;
    
    ASSERT( slot < N_CODECS );

    slot_group = slot & 1;  /* für DTMF_CLIP: slots werden aufgeteilt: 0,2: FIX_V23_IDX; 1,3: FIX_DTMF */ 

    /* DTMF abschalten */ 
    if ( DTMFTone == 0 )
    { 
        if ( g_dtmf_clip[slot_group].slot == slot ) /* slot == slot der eingeschaltet hat */ 
        {
            g_dtmf_clip[slot_group].slot = -1; 
            g_dtmf_clip[slot_group].ctr = 0;      /* Senden beenden auch wenn Buffer noch nicht abgearbeitet */ 
            g_slot_con[slot].rx.f_lock = FALSE;
#if defined(_USE_POTS_)
			if ((slot >= N_SLICS) && ( g_slot_con[slot].rx.f_changed ))
			{
				ASSERT(g_slot_con[slot].rx.next != PCM_INVALID_SLOT ); 
        		g_slot_con[slot].rx.curr = PCM_INVALID_SLOT;
				DBG( DID_INFO, ( "(%d) Reset %d -> %d", slot, pcm_read_rx(PCMSLOT_CODEC(slot)), g_slot_con[slot].rx.next ));
				pcm_set_rx( PCMSLOT_CODEC( slot ), g_slot_con[slot].rx.next );  
				g_slot_con[slot].rx.f_changed = FALSE;
			}
#endif /*--- #if defined(_USE_POTS_) ---*/
            DBG( DID_INFO, ( "DTMF OFF (%d)", slot ));
        }
        return DTMF_DONE;
    }
    DBG( DID_INFO, ( "SetDTMF_TGS(%d) 0x%X", slot, DTMFTone  ));
    /* convert to index in table */ 
    if (DTMFTone == 'T') { DTMFTone = 17; }  
	else if (DTMFTone == '0') { DTMFTone = 10; }
    else if (DTMFTone == '*') { DTMFTone = 11; }
    else if (DTMFTone == '#') { DTMFTone = 12; }
    else 
    {
        DTMFTone ^= 0x30;
        if (((unsigned char)DTMFTone) > ((unsigned char)9)) {
            DTMFTone ^= 0x70;
            if (((unsigned char)DTMFTone) <= ((unsigned char)4)) {
                 DTMFTone += 12;
            } else {
                return DTMF_DONE;
            }
        }
    }
    /* wenn FIXVAL nicht frei -> warten */ 
    if ( g_dtmf_clip[slot_group].ctr != 0 )
    {
        DBG( DID_INFO, ( "DTMF_BUSY for slot group (%d)", slot_group ));
        return DTMF_BUSY;
    }
    /* auf buffer setzen und gleich senden */
#if defined(USE_PCM_SYNTH)
    gen_set_dtmf( slot_group, DTMFTone );
#else        
    g_dtmf_clip[slot_group].slot = slot;
    g_dtmf_clip[slot_group].p_buf = g_dtmf_tone[DTMFTone-1];
    g_dtmf_clip[slot_group].ctr = N_DTMF_SAMPLES;
#endif
    pcm_set_rx_tmp( slot, slot_group ? FIX_DTMF : FIX_V23CLIP );

	return DTMF_DONE;
}
/*-------------------------------------------------------------------------------------*\
 * ChangeState_UBIK2_AB 
\*-------------------------------------------------------------------------------------*/
void ChangeState_UBIK2_AB( int slot, unsigned NewState ) 
{
    int i;
    unsigned change;
    unsigned switched_on;
    unsigned switched_off;

    ASSERT( slot >= 0 );
    if ( slot >= N_CODECS )
        return;

#if ( USE_MONITOR == 1 )
	if ( gf_ab_mode[slot] == MM_MONITOR_ONLY ) return;
#endif
	change = (UBIK2_AB_State[slot] ^ NewState);
	UBIK2_AB_State[slot] = NewState;

    if ((slot < N_SLICS) && (change != 0)) 
    {
        switched_on  = change & NewState;
        switched_off = change & ~NewState;
#if !defined(NDEBUG)    
        {
            static char on_str[0xff];
            static char off_str[0xff];
            
            if ( switched_on || switched_off )
                DBG( DID_INFO, ("(%u) 0x%04X ON: %s,OFF: %s", 
                            slot, 
                            NewState,
                            dbg_ab_state( switched_on, on_str, sizeof( on_str )),
                            dbg_ab_state( switched_off, off_str, sizeof( off_str ))));
        }
#endif    
        if ( change & ( CODEC_POWERUP | CODEC_RING | CODEC_CLIP | CODEC_POLREV | CODEC_TGLOOP | CODEC_CHARGE )) 
        {
            if ( change & ( CODEC_POWERUP | CODEC_POLREV | CODEC_RING )) 
            {
                if ( NewState & CODEC_POLREV )
                    slic_set_ring( slot, ! RING_A_ACTIVE, ! RING_B_ACTIVE );
                else
                    slic_set_ring( slot, RING_A_ACTIVE, RING_B_ACTIVE );
            }
            
#if defined(_USE_TTX_)
            if ( change & CODEC_CHARGE )
            {
                ttx_switch( slot, NewState & CODEC_CHARGE ? 1 : 0 );
            }
#endif
            /* dtmf */ 
            if ( switched_on & CODEC_POWERUP )
                dtmf_init_slot( slot );  /* reset dtmf result for this slot */
            else if ( switched_off & CODEC_POWERUP )
                dtmf_reset_slot( slot );  

            /* ringing */ 
            if ( change & ( CODEC_POWERUP  | CODEC_RING )) {
				ringtoggle[slot] = ( NewState & ( CODEC_POWERUP | CODEC_RING )) == ( CODEC_POWERUP ) ? 4 : 0; 
                slic_enable_ring( slot, ( NewState & ( CODEC_POWERUP | CODEC_RING )) == ( CODEC_POWERUP | CODEC_RING ) ? 1 : 0 );
			}
            /* power down/up, if CLIP codecs must be powered up */
            if ( change & ( CODEC_POWERUP | CODEC_CLIP | CODEC_RING )) 
            {
                codecs_power_mgmt( slot, ( NewState & ( CODEC_POWERUP | CODEC_CLIP | CODEC_RING )));
            }
        }
        if ( switched_on & CODEC_CLIP )
            GPIO_SetOutput( UBIK2_GPIO_TTX_BIT( slot )); /* sonst fehlen uns 3dB im oberen Bereich*/
        else if ( switched_off & CODEC_CLIP )
            GPIO_SetInput( UBIK2_GPIO_TTX_BIT( slot )); /* TTX Pin als Input, sonst Störungen */

#if defined(_USE_LMR_)        
        if ( switched_off & CODEC_LMR )
            lmr_set_level( slot, LMR_LEVEL_OFF );
#endif        

        if ( change & CODEC_TGLOOP ) 
        {
			if (( NewState & ( CODEC_TGLOOP | CODEC_TG1ON )) == ( CODEC_TGLOOP | CODEC_TG1ON )) {
				pcm_set_rx_tmp( slot, FIX_DEFAULT_TONE );
				CODEC_REG[slot].CODMISCCTRL.b.DBYP = 1;
			} else {
				CODEC_REG[slot].CODMISCCTRL.b.DBYP = 0;
				g_slot_con[slot].rx.f_lock = FALSE;
            }
        } else if ( change & ( CODEC_TG1ON | CODEC_TG2ON | CODEC_RXOFF | CODEC_V23 ) )
        {
            if (( NewState & CODEC_TG1ON_TG2ON ) != CODEC_TG1ON_TG2ON )
            {   
        		if (g_slot_con[slot].rx.adder != NOT_IN_USE) {
					pcm_rel_add(g_slot_con[slot].rx.adder);
        			g_slot_con[slot].rx.adder = NOT_IN_USE;
				}
                if ( NewState & CODEC_V23 )
                    pcm_set_rx_tmp( slot, FIX_V23CLIP );
                else if ( NewState & CODEC_RXOFF )
                    pcm_set_rx_tmp( slot, FIX_SILENCE );
                else if ( NewState & CODEC_TG1ON )
                    pcm_set_rx_tmp( slot, FIX_DEFAULT_TONE );
                else if ( NewState & CODEC_TG2ON )
                    pcm_set_rx_tmp( slot, FIX_SPECIAL_TONE );
                else  {/* none is set -> restore old value */ 
                    g_slot_con[slot].rx.f_lock = FALSE;
				}
            }
            else   /*  ! CODEC_CLIP */ 
            { /* TG1 + TG2 with 3pty adder */
				i = g_slot_con[slot].rx.adder;
				if (i == NOT_IN_USE) {
                	i = pcm_occupy_add( PCMSLOT_CODEC( slot ));
				}
                if ( i == NOT_IN_USE )
                {   /* kein Adder frei -> nur 450 Hz */ 
                    DBG( DID_WARN, ( "handle_3pt: no 3pty available." ));
                    pcm_set_rx_tmp( slot, FIX_SPECIAL_TONE );
                }
                else
                {
					pcm_set_rx_tmp( slot, FIX_SILENCE ); /* erst mal auf ruhe und im naechsten schritt auf den 3pty-adder */
					g_slot_con[slot].rx.f_lock = FALSE; /* damit der 3PTY-Adder auch sofort aktiviert wird */
                    pcm_3pty_set_adder( i, FIX_DEFAULT_TONE, FIX_SPECIAL_TONE, PCMSLOT_CODEC( slot ));
					g_slot_con[slot].rx.f_lock = TRUE; /* RX-Umsetzen verhindern */
        			g_slot_con[slot].rx.adder = i;
                }
            }
        }    
    }
    
#if defined(_USE_3PTY_)
	if (slot < N_SLICS) switch ( g_slot_con[slot].s_3pty )
    {
	case _3PTY_OFF_PENDING:
        pcm_3pty_group_rel( g_slot_con[slot].ptys[0] );
		/* eigener rx wird unten neu gesetzt */
        SET_3PTY_STATE( slot, _3PTY_OFF ); 
        break;
    case _3PTY_ON_PENDING:
		if ( g_slot_con[slot].rx.f_lock == FALSE ) {
        	if ( -1 != pcm_3pty_con( g_slot_con[slot].ptys ))
        	{
        	    SET_3PTY_STATE( slot, _3PTY_ON ); 
				g_slot_con[slot].rx.f_changed = FALSE;
        	}
        	else
        	{
        	    SET_3PTY_STATE( slot, _3PTY_OFF );
        	}
		}
        break;
    case _3PTY_ON:
        if (( g_slot_con[slot].rx.f_lock == FALSE ) && ( g_slot_con[slot].rx.f_changed ))
        {
            ASSERT(g_slot_con[slot].rx.next != PCM_INVALID_SLOT ); 
            DBG( DID_INFO, ( "(%d) 3PTY RX restore %d -> %d", slot, pcm_read_rx(g_slot_con[slot].ptys[0]), g_slot_con[slot].rx.next ));
            pcm_set_rx( g_slot_con[slot].ptys[0], g_slot_con[slot].rx.next );  
            g_slot_con[slot].rx.f_changed = FALSE;
        }
        break;
    }
    if ( g_slot_con[slot].s_3pty == _3PTY_OFF ) 
#endif
	{
    	/* 1. CODEC_PCMLOOP 2. SetTimeslot ( 1, 0 , ... ) -> */ 
        if ( (NewState & CODEC_PCMLOOP ) || (change & CODEC_PCMLOOP) )
        {   
			if ( g_slot_con[slot].rx.f_changed && g_slot_con[slot].tx.f_changed )
			{   
#if defined(_USE_POTS_)
				i = g_slot_con[slot].tx.next;
				if ((i >= CO1) && (i <= CO4) && (POTS_RX_Off[i-CO1])) {
					DBG( DID_INFO, ( "CODEC_PCMLOOP  ignore rx: %d -> tx: %d",g_slot_con[slot].rx.next, g_slot_con[slot].tx.next ));
					g_slot_con[slot].tx.curr = PCM_INVALID_SLOT;
					g_slot_con[slot].rx.curr = FIX_SILENCE;
				} else 
#endif /*--- #if defined(_USE_POTS_) ---*/
				{
					DBG( DID_INFO, ( "CODEC_PCMLOOP  active rx: %d -> tx: %d",g_slot_con[slot].rx.next, g_slot_con[slot].tx.next ));
					ASSERT( g_slot_con[slot].rx.next != PCM_INVALID_SLOT );
					g_slot_con[slot].tx.curr = g_slot_con[slot].tx.next;
					g_slot_con[slot].rx.curr = g_slot_con[slot].rx.next;
					/* loop channels */ 
					if (g_slot_con[slot].tx.next != PCM_INVALID_SLOT ) {
						pcm_set_rx( g_slot_con[slot].tx.next, g_slot_con[slot].rx.next );
					}
				}
				g_slot_con[slot].tx.f_changed = FALSE; /* nur tx.f_changed zuruecksetzen */
			}
		} else if (slot < N_SLICS) {    
			if (( g_slot_con[slot].rx.f_lock == FALSE ) && ( g_slot_con[slot].rx.f_changed ))
			{
				ASSERT(g_slot_con[slot].rx.next != PCM_INVALID_SLOT ); 
        		g_slot_con[slot].rx.curr = PCM_INVALID_SLOT;
				DBG( DID_INFO, ( "(%d) RX change %d -> %d", slot, pcm_read_rx(PCMSLOT_CODEC(slot)), g_slot_con[slot].rx.next ));
				pcm_set_rx( PCMSLOT_CODEC( slot ), g_slot_con[slot].rx.next );  
				g_slot_con[slot].rx.f_changed = FALSE;
			}
			/* TX */ 
			if (g_slot_con[slot].tx.f_changed)
			{
				if (g_slot_con[slot].tx.next != PCM_INVALID_SLOT ) {
					i = g_slot_con[slot].tx.next;
					if (i != PCMSLOT_CODEC( slot )) { /* nur wenn nicht auf uns selbst  */ 
						if ((i >= CO1) && ((i < PCMSLOT_CODEC(N_SLICS))
#if defined(_USE_POTS_)
							|| ((i <= CO4) && (POTS_RX_Off[i-CO1]))
#endif /*--- #if defined(_USE_POTS_) ---*/
							 )) {
							DBG( DID_TRC, ( "(%d) TX change -> %d set rx of codec %d ignored", slot, i, (i - CO1) ));
						} else {
							DBG( DID_TRC, ( "(%d) TX change -> %d", slot, i ));
							pcm_set_rx( i , PCMSLOT_CODEC( slot ) );
							g_slot_con[slot].tx.curr = i;
						}
					}
				}
				g_slot_con[slot].tx.f_changed = FALSE;
			}
      	}
    }
    return ;
}
/*-------------------------------------------------------------------------------------*\
 * switch timeslots for codecs 
 * receive pin of codec for slot is switched to receive slot
 * codec         AB slot no 0..3
 *
 * rxn, txn:
 * 0 -> B1
 * 1 -> B2
 *_V23_CLIP_SLOT_  clip FIXVAL
 * OFFTIMESLOT tx_slot 0x08  FIXVAL -> silence
 *
 * wenn & 0x80 -> intern,  0x80 intern slot 0, 0x81 intern slot 1, ...
 * wenn Rx1 > 0x83 -> auf Ruhe schalten
 * wenn Rx2 | Tx2 > 0x83 -> auf Ruhe schalten
 * if -1 -> don't change
 * wenn Rx2 und Tx2 != -1 -> 3 PTY
\*-------------------------------------------------------------------------------------*/
void Set_Timeslot_UBIK2_AB( int slot, char Rx1, char Tx1, char Rx2, char Tx2 ) 
{
    int  rx_1, tx_1, rx_2, i; 
#if defined(NEED_TX2)
    int  tx_2; 
#endif /*--- #if defined(NEED_TX2) ---*/

    ASSERT( (unsigned int)slot < (unsigned int)(MAX_AB_SLOTS+MAX_ROUTING_SLOTS) );
    if ( (unsigned int)slot >= (unsigned int)(MAX_AB_SLOTS+MAX_ROUTING_SLOTS) ) return;
#if ( USE_MONITOR == 1 )
    if ( (slot < 4) && (gf_ab_mode[slot] == MM_MONITOR_ONLY) )
    {
        DBG( DID_TRC, ("ignored ..."));
        return;
    }
#endif
    DBG( DID_INFO, ( "(%d) SetTimeSlot 0x%02X 0x%02X 0x%02X 0x%02X", 
                slot,
                ( unsigned char ) Rx1,
                ( unsigned char ) Tx1,
                ( unsigned char ) Rx2,
                ( unsigned char ) Tx2 ));

    /* translate all params to internal idx: enum _pcm_tx_slot is used */

    if ( Rx1 != PCM_INVALID_SLOT )
    {
    	Rx1 &= ~0x40; /* POTS-Korrektur */
        codec_capi_slot_id[slot].pcm_rx1_slot = Rx1;
        i = pcm_get_ref_idx( Rx1 );
        if ( i == PCM_INVALID_SLOT ) {
        	DBG( DID_INFO, ( "(%d) Rx1 = PCM_INVALID_SLOT -> OFFTIMESLOT", slot ));  
            rx_1 = OFFTIMESLOT; /* aktuellen slot auf Ruhe schalten */ 
        } else
            rx_1 = g_pcm_ref_tab[i].pcm_tx_slot;
        g_slot_con[slot].rx.next = rx_1;
        g_slot_con[slot].rx.f_changed = TRUE;
    }
    else
        rx_1 = PCM_INVALID_SLOT;
    if ( Tx1 != PCM_INVALID_SLOT )
    {
    	Tx1 &= ~0x40; /* POTS-Korrektur */
        codec_capi_slot_id[slot].pcm_tx1_slot = Tx1;
        i = pcm_get_ref_idx( Tx1 );
        if ( i == PCM_INVALID_SLOT ) {
        	DBG( DID_INFO, ( "(%d) Tx1 = PCM_INVALID_SLOT -> OFFTIMESLOT", slot ));  
            tx_1 = PCM_INVALID_SLOT;
        } else
            tx_1 = g_pcm_ref_tab[i].pcm_tx_slot;
        g_slot_con[slot].tx.next = tx_1;
		/* previous TX */
		i = g_slot_con[slot].tx.curr;
		if ( i != PCM_INVALID_SLOT ) {
			if ((g_slot_con[slot].rx.curr == pcm_read_rx( i )) ||
				((slot < N_SLICS) && (PCMSLOT_CODEC( slot ) == pcm_read_rx( i )))
				) {
				pcm_set_silence_or_restore_manh(slot, i);
			}
			g_slot_con[slot].tx.curr = PCM_INVALID_SLOT;
		}
        g_slot_con[slot].tx.f_changed = TRUE;
    } 
    else
        tx_1 = PCM_INVALID_SLOT;

    codec_capi_slot_id[slot].pcm_rx2_slot = Rx2;
    if ( Rx2 != PCM_INVALID_SLOT )
    {
    	Rx2 &= ~0x40; /* POTS-Korrektur */
        i = pcm_get_ref_idx( Rx2 );
        if ( i == PCM_INVALID_SLOT ) {
        	DBG( DID_INFO, ( "(%d) Rx2 = PCM_INVALID_SLOT -> OFFTIMESLOT", slot ));  
            rx_2 = PCM_INVALID_SLOT;
        } else
            rx_2 = g_pcm_ref_tab[i].pcm_tx_slot;
    }
    else
        rx_2 = PCM_INVALID_SLOT;

    codec_capi_slot_id[slot].pcm_tx2_slot = Tx2;
#if defined(NEED_TX2)
    if ( Tx2 != PCM_INVALID_SLOT )
    {
    	Tx2 &= ~0x40; /* POTS-Korrektur */
    	Tx2 &= ~maxSlots; /* 3PTY-Korrektur */
        i = pcm_get_ref_idx( Tx2 );
        if ( i == PCM_INVALID_SLOT ) {
        	DBG( DID_INFO, ( "(%d) Tx2 = PCM_INVALID_SLOT -> OFFTIMESLOT", slot ));  
            tx_2 = PCM_INVALID_SLOT;
        } else
            tx_2 = g_pcm_ref_tab[i].pcm_tx_slot;
    }
    else
        tx_2 = PCM_INVALID_SLOT;
#endif /*--- #if defined(NEED_TX2) ---*/

#if defined(_USE_3PTY_)    
    /* 3 PTY ? */ 
    if (( rx_2 != PCM_INVALID_SLOT ) 
#if defined(NEED_TX2)
    	&& ( tx_2 != PCM_INVALID_SLOT )
#endif /*--- #if defined(NEED_TX2) ---*/
    	) 
    {   /* set state to 3pty on pending */ 
        ASSERT(( rx_1 != PCM_INVALID_SLOT ) && ( tx_1 != PCM_INVALID_SLOT )); 
        /* only new 3pty if not yet active */ 
        if ( g_slot_con[slot].s_3pty == _3PTY_OFF ) 
        {
			if (slot < N_SLICS) {
            	i = PCMSLOT_CODEC( slot );
			} else if (slot < MAX_AB_SLOTS) {
        		i = pcm_get_ref_idx( slot | 0x80 );
			} else {
        		i = tx_1;
			}
			if ( i == PCM_INVALID_SLOT ) {
				DBG( DID_ERR, ( "Set_3PTY invalid slot" ));
			} else {
				g_slot_con[slot].ptys[0] = i;
				g_slot_con[slot].ptys[1] = rx_1;
				g_slot_con[slot].ptys[2] = rx_2;
				SET_3PTY_STATE( slot, _3PTY_ON_PENDING ); 
			}
            
        }
        else /*--- if ( g_slot_con[slot].s_3pty == _3PTY_ON) ---*/
        {
            DBG( DID_ERR, ( "(%d) 3PTY reestablish ", slot ));
			pcm_3pty_group_rel( g_slot_con[slot].ptys[0] );
			SET_3PTY_STATE( slot, _3PTY_ON_PENDING ); 
        /*--- else ---*/
        /*--- { ---*/
            /*--- DBG( DID_WARN, ( "(%d) 3PTY reestablish ignored ...", slot )); ---*/
        }
    }
    else
    {
        if ( g_slot_con[slot].s_3pty == _3PTY_ON )
        {
			i = g_slot_con[slot].ptys[1];
			if ( i != PCM_INVALID_SLOT ) {
				pcm_set_silence_or_restore_manh(slot, i);
			}
			i = g_slot_con[slot].ptys[2];
			if ( i != PCM_INVALID_SLOT ) {
				pcm_set_silence_or_restore_manh(slot, i);
			}
            SET_3PTY_STATE( slot, _3PTY_OFF_PENDING ) 
        }
        else if ( g_slot_con[slot].s_3pty != _3PTY_OFF )
        {
            DBG( DID_ERR, ( "(%d) 3PTY off, but was pending ...", slot ));
        	pcm_3pty_group_rel( g_slot_con[slot].ptys[0] );
            SET_3PTY_STATE( slot, _3PTY_OFF ) 
        }
    }
#endif    
	DBG( DID_TRC, ( "(%d) SetTimeSlot, RX: {%d} %d, TX: {%d} %d", 
				slot, 
				g_slot_con[slot].rx.f_changed,
				g_slot_con[slot].rx.next,
				g_slot_con[slot].tx.f_changed,
				g_slot_con[slot].tx.next
				)); 
	if (slot >= MAX_AB_SLOTS) {
#if defined(_USE_3PTY_)
		switch ( g_slot_con[slot].s_3pty )
		{
		case _3PTY_OFF_PENDING:
			pcm_3pty_group_rel( g_slot_con[slot].ptys[0] );
			/* eigener rx wird unten neu gesetzt */
			SET_3PTY_STATE( slot, _3PTY_OFF ); 
			break;
		case _3PTY_ON_PENDING:
			if ( g_slot_con[slot].rx.f_lock == FALSE ) {
				if ( -1 != pcm_3pty_con( g_slot_con[slot].ptys ))
				{
					SET_3PTY_STATE( slot, _3PTY_ON ); 
					g_slot_con[slot].rx.f_changed = FALSE;
				}
				else
				{
					SET_3PTY_STATE( slot, _3PTY_OFF );
				}
			}
			break;
		case _3PTY_ON:
			break;
		}
		if ( g_slot_con[slot].s_3pty == _3PTY_OFF ) 
#endif
		if ( g_slot_con[slot].rx.f_changed || g_slot_con[slot].tx.f_changed )
		{   
#if defined(_USE_POTS_)
			i = g_slot_con[slot].tx.next;
			if ((i >= CO1) && (i <= CO4) && (POTS_RX_Off[i-CO1])) {
				DBG( DID_INFO, ( "EXTENDED_PCMLOOP  ignore rx: %d -> tx: %d",g_slot_con[slot].rx.next, g_slot_con[slot].tx.next ));
				g_slot_con[slot].tx.curr = PCM_INVALID_SLOT;
				g_slot_con[slot].rx.curr = FIX_SILENCE;
			} else
#endif /*--- #if defined(_USE_POTS_) ---*/
			{
				DBG( DID_INFO, ( "EXTENDED_PCMLOOP  active rx: %d -> tx: %d",g_slot_con[slot].rx.next, g_slot_con[slot].tx.next ));
				ASSERT( g_slot_con[slot].rx.next != PCM_INVALID_SLOT );
				g_slot_con[slot].tx.curr = g_slot_con[slot].tx.next;
				g_slot_con[slot].rx.curr = g_slot_con[slot].rx.next;
				/* loop channels */ 
				if ( g_slot_con[slot].tx.next != PCM_INVALID_SLOT ) {
					pcm_set_rx( g_slot_con[slot].tx.next, g_slot_con[slot].rx.next );
				}
			}
			g_slot_con[slot].rx.f_changed = FALSE;
			g_slot_con[slot].tx.f_changed = FALSE;
		}
	}
    return ;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void SetStatusLED_UBIK2_AB( unsigned int StatusLED, char OnOff ) 
{
	StatusLED = StatusLED;
	OnOff = OnOff;
    return ;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(AR7_FON2)
void Set_ExternalTone_UBIK2_AB(int Slot, int Value) {

    int  i, _rx, _tx;

    DBG( DID_TRC, ( "Set_ExternalTone_UBIK2_AB (%d) TG%s%s", 
                Slot, (Value & CODEC_TG1ON) ? "_1ON" : ((Value & CODEC_TG2ON) ? "" : "_OFF"),
                (Value & CODEC_TG2ON) ? "_2ON" : "" ));
    i = pcm_get_ref_idx( Slot );
    if ( i == PCM_INVALID_SLOT ) {
		DBG( DID_ERR, ( "Set_ExternalTone_UBIK2_AB invalid slot" ));
		return;
	} else {
    	_tx = g_pcm_ref_tab[i].pcm_tx_slot;
	}
	if ((_tx < EX1) || (_tx > EX2)) return; /* nur die beiden NT-Kanaele */

	i = pcm_read_rx( _tx );

	if ( (Value & (CODEC_TG1ON_TG2ON)) == 0) {
		if (/* hat noch keiner was geaendert? */
			(i == FIX_DEFAULT_TONE) ||
			(i == FIX_SPECIAL_TONE)) {
			pcm_set_rx( _tx, FIX_SILENCE);
		}
	} else {
		if ( Value & CODEC_TG1ON ) {
			if ((i != FIX_SILENCE) && /* da ist schon was verbunden */
				((i < EX1) || (i > EX2))) return; /* und das ist nicht der andere EXx */
		}
		/* TG2 machen wir immer */
		if (_tx == EX2) /* Wegen ISAC-HW-Fehler: 2* Crossover von gleicher Quelle geht nicht */
			_rx = FIX_SPECIAL_TONE;
		else
			_rx = FIX_DEFAULT_TONE;
    	pcm_set_rx( _tx, (_rx | 0x40UL /* Progresstoene in beide Richtungen */));
	}
}
#endif /*--- #if defined(AR7_FON2) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(AR7_FON2)
int Set_Powerdown_UBIK2_AB(void) {
	int slot, i;

	for (slot = 0; slot < N_SLICS; slot++) {
		if (UBIK2_AB_State[slot] != CODEC_POWERDOWN) return 1;
   	} 
#if defined(_USE_POTS_)
	for (; slot < MaxPotsCodecSlot; slot++) {
		if (CODEC_REG[slot].CODPWRMGMT != STDBY) return 1;
	}
#endif /*--- #if defined(_USE_POTS_) ---*/

	for (slot = EX1; slot <= EX2; slot++) { /* nur die beiden NT-Kanaele */
		i = pcm_read_rx( slot );
		if ((i == FIX_DEFAULT_TONE) ||
			(i == FIX_SPECIAL_TONE)) return 1;
	}
	return 0;
}
#endif /*--- #if defined(AR7_FON2) ---*/

#if defined(_USE_POTS_)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int Init_POTS_UBIK2_AB(void) {

    DBG( DID_INFO, ( "Init POTS" ));
	if ((FirstPotsCodecSlot >= N_CODECS) && (N_SLICS == 0) &&
		(Init_UBIK2_AB() == 0)) { /* Startet Pots-Erkennung */
		DBG( DID_ERR, ( "POTS Init_UBIK2_AB failed")); 
		return 0;
	}

    if (MaxPotsCodecSlot > FirstPotsCodecSlot) {
        unsigned int slot;
        for (slot = FirstPotsCodecSlot; slot < MaxPotsCodecSlot; slot++) {
			pcm_clear_txslot(PCMSLOT_CODEC(slot)); /* damit die NS-Settimeslots uns nicht dazwischen funken */
        	lmr_set_level( slot, LMR_LEVEL_OFF ); /* vor mic-einstellung */
 			*UBIK2_GPSET0 = (unsigned int)OFFHOOK_MASK( slot ); /* out auf 1 setzen, firq loescht ggf. */
			if ( 0 == ( CODEC_REG[slot].CODSTAT & 1 ))
			{
				DBG( DID_ERR, ( "(error codecs_reset) slot (%u)", slot ));
				ASSERT( 0 );
			};

			CODEC_REG[slot].CODPWRMGMT = STDBY;
			Sleep( 100 );
			CODEC_REG[slot].CODMISCCTRL.r = 2;   /* disable calibration */ 
			CODEC_REG[slot].CODTMCTRL.r = 0;               /* all test modes disabled */
    		switch ( GetDeviceVersion() & 0xff ) {
    		case 0:
    		case 1:
    		case 2:
    		case 3:
				codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW3_7dB ); 
				CODEC_REG[slot].CODSPKVOLCTR = CODEC_FRR_POTS_HW3_0dB;
				break;
    		case 4:
				codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW4_7dB ); 
				CODEC_REG[slot].CODSPKVOLCTR = CODEC_FRR_POTS_HW4_0dB;
				break;
			default:
				codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW5_7dB ); 
				CODEC_REG[slot].CODSPKVOLCTR = CODEC_FRR_POTS_HW5_0dB;
				break;
			}
			CODEC_REG[slot].CODSTVOLCTRL = 0;
			CODEC_REG[slot].CODPTSEL.r = 0xdc;

			POTS_RX_Off[slot] = 0;
			POTS_pcm_tx[slot] = PCM_INVALID_SLOT;
		}	
	}
	DBG( DID_INFO, ( "POTS Init found %d POTS-Slots", MaxPotsCodecSlot-FirstPotsCodecSlot)); 
    return (MaxPotsCodecSlot - FirstPotsCodecSlot);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Set_POTS_FRX_UBIK2_AB(int slot,unsigned short FRX) { /*--- ANTIRAUSCHHACK ---*/ 
    slot += FirstPotsCodecSlot;
    if (((unsigned)slot) >= MaxPotsCodecSlot) return;

    switch ( GetDeviceVersion() & 0xff ) {
    case 2:
    case 3:
		if (FRX == 1) /* per #614*1* aktivierte 6dB Minderung */
            codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW3_1dB ); 
		else if (FRX == 2) /* per #614*0* deaktivierte 6dB Minderung -> NLP */
            /*--- codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW3_n2dB ); ---*//* -9dB */
            codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW3_n5dB ); /* -12dB */
		else 
			codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW3_7dB ); 
		break;
    case 4:
		if (FRX == 1) /* per #614*1* aktivierte 4,5dB Minderung */
			codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW4_2_5dB ); 
		else if (FRX == 2) /* per #614*0* deaktivierte 4,5dB Minderung -> NLP */
            /*--- codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW4_n0_5dB ); ---*//* -7,5dB */
            codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW4_n3_5dB ); /* -10,5dB */ 
		else
			codecs_set_mic_vol(slot, CODEC_FRX_POTS_HW4_7dB ); 
		break;
	default: /*--- ab >4 nicht mehr aendern ---*/
		break;
	}
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Set_POTS_Line_UBIK2_AB(int slot, int Linestate) {
    slot += FirstPotsCodecSlot;
    if (((unsigned)slot) >= MaxPotsCodecSlot) return;
	if ((CODEC_REG[slot].CODPWRMGMT != STDBY) || (Linestate != 0))
		DBG( DID_TRC, ( "POTS (%d) SetLine %d", slot, Linestate ));
	POTS_LINESTATE[slot] = Linestate; 
    switch (Linestate) {
    case 0: /* ON-Hook */
        if ((CODEC_REG[slot].CODPWRMGMT != STDBY) || 
        	((GPIO_REG->OUT.r[0] & ((1L << (8 + slot * 3)) | (1L << (4U + slot)))) != 
        						   ((1L << (8 + slot * 3)) | (1L << (4U + slot)))
        	 )) {
			GPIO_SetBit( 8U + slot * 3 ); /* /OH */ 
			GPIO_SetBit( 4U + slot ); /* /CID */
			SetDTMF_TGS_UBIK2_AB(slot, 0); /* DTMF aus */
            /*--- lmr_set_level( slot, LMR_LEVEL_OFF ); ---*/
			CODEC_REG[slot].CODPWRMGMT = STDBY;
        	CODEC_REG[slot].CODPTSEL.r = 0xdc;
        }
		break;
	case 1: /* ON-Hook CLIP-Erkennung */
		GPIO_SetBit( 8U + slot * 3 ); /* /OH */ 
		GPIO_ClearBit( 4U + slot ); /* /CID */
		pcm_set_rx( (EX3 + CHAN_CLIP_RX), PCMSLOT_CODEC( slot ) );  
		CODEC_REG[slot].CODPTSEL.r = 0xd8; /* RX off POTS->PCM */
		CODEC_REG[slot].CODPWRMGMT = ALL_PWR_UP;
        /*--- CODEC_REG[slot].CODPWRMGMT = TX_ONLY; ---*/ /* POTS->PCM */
		break;
	case 2: /* OFF-Hook Req */
		GPIO_ClearBit( 8U + slot * 3 ); /* /OH */ 
		GPIO_ClearBit( 4U + slot ); /* /CID */
        CODEC_REG[slot].CODPTSEL.r = 0xdc;
		CODEC_REG[slot].CODPWRMGMT = ALL_PWR_UP;
		pcm_set_rx( (EX3 + CHAN_CLIP_RX) , PCMSLOT_CODEC( slot ) );  
        /*--- lmr_set_level( slot, POTS_VOICE_CALLINGTONE_LEVEL); ---*/ /* Pegel für Sprach/Rufton Erkennung */
		break;
	case 3: /* OFF-Hook outgoing */
		/* Pegel für DTMF senden -4dB */
        /*--- CODEC_REG[slot].CODSPKVOLCTR = CODEC_FRR_POTS_n4dB; ---*/
        break;
	case 4: /* OFF-Hook outgoing TX-OFF */
		CODEC_REG[slot].CODPTSEL.r = 0x1c; /* TX off PCM->POTS */
        /*--- CODEC_REG[slot].CODPWRMGMT = RX_ONLY; ---*/ /* PCM->POTS */
		break;
	case 5: /* OFF-Hook outgoing TX-ON */
		/* RX/TX an */
		CODEC_REG[slot].CODPTSEL.r = 0xdc;
        /*--- CODEC_REG[slot].CODPWRMGMT = ALL_PWR_UP; ---*/
		break;
	case 6: /* OFF-Hook incomming */
		CODEC_REG[slot].CODPTSEL.r = 0xdc;
        /*--- CODEC_REG[slot].CODPWRMGMT = ALL_PWR_UP; ---*/
        /*--- lmr_set_level( slot, POTS_DIALTONE_LEVEL); ---*/ /* Pegel nur für Waehlton Erkennung hoch */
		break;
	case 7: /* Connected */
		/* RX/TX an */
		CODEC_REG[slot].CODPTSEL.r = 0xdc;
        /*--- CODEC_REG[slot].CODPWRMGMT = ALL_PWR_UP; ---*/
		/* Sende Pegel wieder normal */
        /*--- CODEC_REG[slot].CODSPKVOLCTR = CODEC_FRR_POTS_HW3_0dB; ---*/
        /*--- lmr_set_level( slot, POTS_BUSYTONE_LEVEL); ---*/ /* Pegel nur für Busy Erkennung hoch */
		if (POTS_pcm_tx[slot] != PCM_INVALID_SLOT) {
        	ULONG i;
			i = POTS_pcm_tx[slot];
			if ((FIX_SILENCE == pcm_read_rx( (unsigned)i )) &&
				(FIX_SILENCE == pcm_read_rx(PCMSLOT_CODEC(slot)))) {
				DBG( DID_TRC, ( "POTS (%d) Reset rx of device %d to %d", slot, i, PCMSLOT_CODEC( slot ) ));
				pcm_set_rx( POTS_pcm_tx[slot], PCMSLOT_CODEC( slot ));
				DBG( DID_TRC, ( "POTS (%d) Reset rx of device %d to %d", slot, PCMSLOT_CODEC( slot ), i ));
				pcm_set_rx( PCMSLOT_CODEC( slot ), POTS_pcm_tx[slot] );
			}
			POTS_pcm_tx[slot] = PCM_INVALID_SLOT;
		}
		break;
	case 8: /* Connected CLIP_OFFHOOK*/
		/* RX/TX an */
		CODEC_REG[slot].CODPTSEL.r = 0xdc;
        /*--- CODEC_REG[slot].CODPWRMGMT = ALL_PWR_UP; ---*/
        {
        	ULONG i;
			i = pcm_read_rx(PCMSLOT_CODEC(slot));
			if ( i != PCM_INVALID_SLOT ) {
				POTS_pcm_tx[slot] = i;
				if (PCMSLOT_CODEC(slot) == pcm_read_rx( (unsigned)i )) {
					DBG( DID_TRC, ( "POTS (%d) Set rx of device %d temporarily to FIX_SILENCE", slot, i ));
					pcm_set_rx( i, FIX_SILENCE);
					DBG( DID_TRC, ( "POTS (%d) Set rx of device %d temporarily to FIX_SILENCE", slot, PCMSLOT_CODEC(slot) ));
					pcm_set_rx( PCMSLOT_CODEC(slot), FIX_SILENCE);
				}
			}
        }
		break;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Set_POTS_Timeslot_UBIK2_AB(int slot, char Rx1, char Tx1) {

    slot += FirstPotsCodecSlot;
    if (((unsigned)slot) < MaxPotsCodecSlot) {
		DBG( DID_INFO, ( "POTS (%d) SetTimeSlot 0x%02X 0x%02X", 
					slot, ( unsigned char ) Rx1, ( unsigned char ) Tx1 ));
		if (OFFTIMESLOT == Tx1) {
			int i;
			pcm_clear_txslot(PCMSLOT_CODEC(slot));
			i = pcm_read_rx(PCMSLOT_CODEC(slot));
			if ( i != PCM_INVALID_SLOT ) {
				if (PCMSLOT_CODEC(slot) == pcm_read_rx( i )) {
					DBG( DID_TRC, ( "POTS (%d) Set rx of device %d to FIX_SILENCE", slot, i ));
					pcm_set_rx( i, FIX_SILENCE);
				}
			}
		} else if ( Tx1 != PCM_INVALID_SLOT ) {
			pcm_set_capi_slot_to_txslot(Tx1, PCMSLOT_CODEC(slot));
		}
		if (OFFTIMESLOT == Rx1) {
			pcm_set_rx( PCMSLOT_CODEC( slot ), FIX_SILENCE );  
			POTS_RX_Off[slot] = TRUE;
			DBG( DID_TRC, ( "POTS (%d) Set rx off", slot ));
		} else if ( Rx1 != PCM_INVALID_SLOT ) {
			POTS_RX_Off[slot] = FALSE;
			DBG( DID_TRC, ( "POTS (%d) Set rx on", slot ));
		}
	}
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Get_POTS_LineState_UBIK2_AB(int slot) {
	unsigned int i, GPIO_in;
    slot += FirstPotsCodecSlot;
    if (((unsigned)slot) >= MaxPotsCodecSlot) return 0;
	GPIO_in = *UBIK2_GPIN0;
	i = 0;
	if ((GPIO_in & RING_B_MASK( slot )) == 0) {
		i |= 0x0100; /* OFFHOOK complete */ 
        /*--- GPIO_SetOutput( 9U + slot * 3 ); ---*/  /* /OH_Done */ 
        /*--- GPIO_SetInput( 9U + slot * 3 ); ---*/  /* /OH_Done */ 
	} else if (POTS_LINESTATE[slot] > 2) { /* TTL-Pegelworkaround */
        GPIO_SetOutput( 9U + slot * 3 );  /* /OH_Done */ 
		GPIO_ClearBit( 9U + slot * 3 ); /* /OH_Done */ 
		GPIO_SetInput( 9U + slot * 3 );  /* /OH_Done */ 
	}
	if (((GPIO_in & OFFHOOK_MASK( slot )) == 0) ||
		((*UBIK2_GPOUT0 & OFFHOOK_MASK( slot )) == 0)) {
		i |= 0x01; /* ring */ 
	}
 	*UBIK2_GPSET0 = (unsigned int)OFFHOOK_MASK( slot ); /* out auf 1 setzen, firq loescht ggf. */
#if !defined(NDEBUG)
	{
		static int tmp;
		if (tmp != i) {
			tmp = i;
			DBG( DID_TRC, ( "POTS (%d) LS: %04x", slot, i));
		}
	}
#endif /*--- #if !defined(NDEBUG) ---*/
	return i;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int GetLMR_POTS_UBIK2_AB(int slot) {
    slot += FirstPotsCodecSlot;
    if ((((unsigned)slot) < MaxPotsCodecSlot) &&
	 	( LMR_IS_ACTIVE( slot ))) {
		if ( g_lmr_status[slot].ctr >= g_lmr_level_table[g_lmr_status[slot].level].ctr_limit ) {
            /*--- DBG( DID_LMR, ( "GetLMR_POTS (%d) ON", slot )); ---*/
			return 1;
        }
    }    
	return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int SetDTMF_TGS_POTS_UBIK2_AB(int slot, char DTMFTone) {
    slot += FirstPotsCodecSlot;
    if (((unsigned)slot) >= MaxPotsCodecSlot) return DTMF_DONE;
	return SetDTMF_TGS_UBIK2_AB(slot, DTMFTone);
}

#endif /*--- #if defined(_USE_POTS_) ---*/

#if (USE_MONITOR==1)
#include "ab_monitor.c"
#endif
