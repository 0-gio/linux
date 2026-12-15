
#if !defined(KILL_NT_MODE)

#define IMPLEMENT_DEBUG_FUNCTIONS
#include "d3n_const.h"
#include "d3n_const_debug.h"
#include "d3_etsi.h"
#include "d3_etsi_debug.h"
#include "d3n_interface.h"
#include "d3n_interface_debug.h"
#include "d3n_liste.h"
#include "d3n_liste_debug.h"
#include "d3n_scan.h"
#include "d3n_scan_debug.h"
#include "d3n_bchannel.h"
#include "d3n_bchannel_debug.h"
#include "d3n_facility.h"
#include "d3n_facility_debug.h"

char *Name_D3N_Events_t(int Value) {
    if (Value < D3N_MSG_ANZAHL)
        return Name_MessageIndex_t_((enum MessageIndex_t_)Value);
    else
        return Name_D3N_Events_t_((enum D3N_Events_t_)Value);
}

#endif /* #if !defined(KILL_NT_MODE) */
