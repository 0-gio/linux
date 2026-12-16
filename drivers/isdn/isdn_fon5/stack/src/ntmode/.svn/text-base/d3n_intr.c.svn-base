
#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_handler.h"
#include "d3n_ressource.h"
#include "d3n_events.h"
#include "d3n_bchannel.h"
#include "d3n_facility.h"
#include "cip.h"
#include "d3n_cr.h"
#include "d2l_d3.h"
#include "mem_sub.h"

#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_INTERFACE, a, b)

/*---------------------------------------------------------------------------*/
static char *ToneOptionString = "[ToneOption=\x01]";

/*---------------------------------------------------------------------------*/
unsigned D3N_Init_phase2(void);
/*---------------------------------------------------------------------------*\
 * Haupt-Initfunktion, ruft die einzelnen Module auf
\*---------------------------------------------------------------------------*/
void D3N_Init(unsigned NtControllerCount, unsigned FirstNtControllerOffset)
{               
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_BCHANNEL  ] = DL_TRC;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_EVENTS_CC ] = DL_TRC;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_EVENTS_D2 ] = DL_TRC;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_EVENTS_D3 ] = DL_TRC;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_EVENTS_INT] = DL_TRC;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_HANDLER   ] = DL_TRC;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_INTERFACE ] = DL_TRC;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_LISTE     ] = DL_WARN;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_RESSOURCE ] = DL_WARN;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_SCAN      ] = DL_WARN;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_SEND      ] = DL_TRC;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_TIMER     ] = DL_WARN;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_TONE      ] = DL_WARN;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_CAPI      ] = DL_TRC;
    BT_DebugLevel[DEBUG_ID_D3][DEBUG_SUBID_D3N_FACILITY  ] = DL_TRC;

    TRC(DL_TRC, ("D3N_Init: NtControllerCount(%d) FirstNtControllerOffset(%d)\n",
                        NtControllerCount, FirstNtControllerOffset) );
    
    memset(&D3N_GlobalData, 0, sizeof(D3N_GlobalData_t));
    D3N_GlobalData.NtControllerCount = NtControllerCount;
    D3N_GlobalData.FirstNtControllerOffset = FirstNtControllerOffset;
    D3N_GlobalData.ToneOption = ToneOptionString[12];
    
    CIP_Init();

    /* RessourceInit muß erstes sein */
    D3N_RessourceInit();
    D3N_HandlerInit();
    D3N_EventsInit();
    D3N_BChannelInit();
    D3N_TimerInit();
    D3N_CrInit();
    D3N_FacilityInit();

}
/*---------------------------------------------------------------------------*\
 * Initialisierungen mit Funktionen die Fehler liefern können
\*---------------------------------------------------------------------------*/
unsigned D3N_Init_phase2(void)
{
    unsigned Result;
                            
    /* RessourceInit muß erstes sein */
    if ((Result = D3N_RessourceInit_phase2()) != 0) return Result;
    if ((Result = D3N_HandlerInit_phase2()) != 0) return Result;
    if ((Result = D3N_EventsInit_phase2()) != 0) return Result;
    if ((Result = D3N_BChannelInit_phase2()) != 0) return Result;
    if ((Result = D3N_TimerInit_phase2()) != 0) return Result;
    if ((Result = D3N_FacilityInit_phase2()) != 0) return Result;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_Exit(void)
{
    D3N_FacilityExit();
    D3N_TimerExit();
    D3N_BChannelExit();
    D3N_EventsExit();
    D3N_RessourceExit();
    D3N_HandlerExit();
    MEM_SubFree(NULL, D3N_GlobalData.ControllerData);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_SetClearP2P(unsigned CapiController, unsigned P2P, unsigned Tei)
{
	unsigned c;
	c = (CapiController - D3N_GlobalData.FirstNtControllerOffset);
	
    if (c < D3N_GlobalData.NtControllerCount) {
		D3N_GlobalData.ControllerData[c].P2POption = P2P;
		D3N_GlobalData.ControllerData[c].P2PTei = Tei;
		d2l_dl_set_fix_TEI(EncodeBroadcastD2handle(c), D3N_GlobalData.ControllerData[c].P2PTei);
	}
}
#endif /* #if !defined(KILL_NT_MODE) */
