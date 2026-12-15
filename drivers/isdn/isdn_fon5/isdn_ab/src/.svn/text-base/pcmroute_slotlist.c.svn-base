/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
 * handling of slot connection list
\*--------------------------------------------------------------------------------*/

#if defined(__KERNEL__)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/string.h>
#endif/*--- #if defined(__KERNEL__) ---*/

#include "pcmroute.h"
#include "pcmroute_intern.h"

/*--- #define DEBUG_PCMROUTESLOTLIST_C ---*/

#if defined(DEBUG_PCMROUTESLOTLIST_C)
#define DBG_TRC_LIST          if(pscl->signalize) DBG_ERR
#define DBG_TRC               if(pscl->signalize) DBG_ERR
#define DBG_WARN              if(pscl->signalize) DBG_ERR
#else/*--- #if defined(DEBUG_PCMROUTESLOTLIST_C) ---*/
#define DBG_TRC_LIST(a)
#define DBG_TRC(a)
#define DBG_WARN(a)
#endif/*--- #else ---*//*--- #if defined(DEBUG_PCMROUTESLOTLIST_C) ---*/

static unsigned int l_pcmroute_fill(struct _slotconnection_list *pscl, struct _slotlistentry *pslotlist, unsigned char Rx, unsigned char Rx2);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_slotconnectionlist_init(struct _slotconnection_list *pscl, 
                                      unsigned short SlotTabEntries, 
                                      struct _slotentry_priv *pSlotTab,
                                      unsigned short MaxListEntries,
                                      struct _slotlistentrymem *pSlotList,
                                      int signalize
                                      ) {
    if(SlotTabEntries) {
        pscl->SlotTabEntries = SlotTabEntries;
        pscl->pSlotTab       = pSlotTab;
    }
    if(MaxListEntries) {
        pscl->MaxListEntries = MaxListEntries;
        pscl->pSlotList      = pSlotList;
    }
    pscl->signalize = signalize;
    pscl->Anker     = NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_slotconnectionlist_exit(struct _slotconnection_list *pscl) {
    memset(pscl, 0, sizeof(*pscl));
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _slotlistentry *l_alloc_slotlistentry(struct _slotconnection_list *pscl) {
    unsigned int i;
    for(i = 0; i < pscl->MaxListEntries; i++) {
        if(pscl->pSlotList[i].used == 0) {
            struct _slotlistentry *pslot;
            pscl->pSlotList[i].used = 1;
            pslot = &pscl->pSlotList[i].SlotEntry;
        
            pslot->SourceIdx[0]     = PCMROUTE_NO_HANDLE;  
            pslot->SourceIdx[1]     = PCMROUTE_NO_HANDLE;      /*--- fuer Konferenz ---*/ 
            pslot->SinkIdx          = PCMROUTE_NO_HANDLE;
            pslot->SaveSourceIdx[0] = PCMROUTE_NO_HANDLE;  
            pslot->SaveSourceIdx[1] = PCMROUTE_NO_HANDLE;
            pslot->next         = NULL;
            return pslot;
        }
    }
    return NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void l_free_slotlistentry(struct _slotconnection_list *pscl, struct _slotlistentry *slotlistentry) {
    unsigned int i;
    for(i = 0; i < pscl->MaxListEntries; i++) {
        if(&pscl->pSlotList[i].SlotEntry == slotlistentry ){
            pscl->pSlotList[i].used = 0;
            return;
        }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _slotlistentry *pcmroute_findslot_by_sink(struct _slotconnection_list *pscl, struct _slotlistentry **last, unsigned int slot) {
    struct _slotlistentry *pslotlist = pscl->Anker;
    if(last)*last = NULL;
    while(pslotlist) {
        if(slot == pslotlist->SinkIdx) {
            return pslotlist;
        }
        if(last)*last = pslotlist;
        pslotlist     = pslotlist->next;
    }
    return NULL;
}
/*--------------------------------------------------------------------------------*\
 * loeschen/aendern/hinzufuegen des aktuellen Eintrags in der Liste
 * Returnwert: -1 aus Liste geloescht, +1 in Liste eingetragen 0: Liste unveraendert
\*--------------------------------------------------------------------------------*/
static int l_adddremove_entry(struct _slotconnection_list *pscl, struct _slotlistentry *pslotlist, struct _slotlistentry *last, unsigned int new) {
    struct _slotentry_priv *pslot;
    int ret = 0;
    if(pslotlist->SourceIdx[0] == pslotlist->SourceIdx[1]) {
        /*--- Adder von gleicher Quelle verwenden: unsinnige Einstellung - --*/
        pslotlist->SourceIdx[1] = PCMROUTE_NO_HANDLE;
    }
    if((pslotlist->SourceIdx[0] == PCMROUTE_NO_HANDLE) && 
       (pslotlist->SourceIdx[1] == PCMROUTE_NO_HANDLE)) {
        /*--- Austragen ---*/
        if(new) {
            DBG_TRC_LIST(("%s: free (new)\n", __func__));
            /*--- einfach: nie in der Liste gewesen ---*/
            l_free_slotlistentry(pscl, pslotlist);
            return 0;
        } else if(last == NULL) {
            DBG_TRC_LIST(("%s: free (first)\n", __func__));
            /*--- erste Element ---*/
            pscl->Anker = pslotlist->next; 
        } else {
            DBG_TRC_LIST(("%s: free (after last)\n", __func__));
            last->next = pslotlist->next;
        }
        ret = -1;
        if(pscl->signalize) {
            pcmroute_userset(pscl, pslotlist->SinkIdx, PCMROUTE_NO_HANDLE, PCMROUTE_NO_HANDLE);
        }
        l_free_slotlistentry(pscl, pslotlist);
    } else {
        if(new) {
            pslotlist->next = pscl->Anker;
            pscl->Anker     = pslotlist; 
            ret             = 1;
        }
        pslot = pscl->pSlotTab + pslotlist->SinkIdx;
        /*--- pslot->RxOff = 0; ---*/  /*--- vorhergehenden Stop aufheben ---*/
        pslot->TxOff = 0;  /*--- vorhergehenden Stop aufheben ---*/
        if(pscl->signalize) {
            pcmroute_userset(pscl, pslotlist->SinkIdx, pslotlist->SourceIdx[0], pslotlist->SourceIdx[1]);
        }
        assert(pslotlist->SinkIdx < pscl->SlotTabEntries);
        DBG_TRC_LIST(("%s: %s entry %x(%x) %x(%x)\n", new ? "new" : "changed", __func__, pslotlist->SourceIdx[0], pslotlist->SaveSourceIdx[0],
                                                                                               pslotlist->SourceIdx[1], pslotlist->SaveSourceIdx[1]));
    }
    return ret;
}
/*--------------------------------------------------------------------------------*\
 * Signalisiere ueber user_settimeslot()
 * Checke dabei aber zusätzlich noch, ob diese beiden Slots exclusiv miteinander verbunden 
 * d.h: sink_rx1idx <-> rx1_idx  
 * + sink_rx1idx/sink_rx2idx: keine Senke von anderen 
 * -> wichtig fuer Hw-Crossloop
\*--------------------------------------------------------------------------------*/
void pcmroute_userset(struct _slotconnection_list *pscl, unsigned int sink_idx, unsigned int rx1_idx, unsigned int rx2_idx) {
    struct _user_settimeslotparam user_settimeslot;
    unsigned int hwcrosspossible = 0;
    struct _slotlistentry *pslotlist;
    unsigned int ec_off = 0;
    
    DBG_TRC(("%s: %x %x %x\n", __func__, sink_idx, rx1_idx, rx2_idx));
    if((rx2_idx == PCMROUTE_NO_HANDLE) &&
       (rx1_idx != PCMROUTE_NO_HANDLE) && 
       (rx1_idx != sink_idx)) {
        /*---  rx2 nicht verschaltet, rx1 verschaltet, nicht mit sich selbst ---*/
       pslotlist = pcmroute_findslot_by_sink(pscl, NULL, rx1_idx);
       if(pslotlist != NULL) {
            if((pslotlist->SourceIdx[1] == PCMROUTE_NO_HANDLE) &&
               (pslotlist->SourceIdx[0] == sink_idx) &&
                /* da user_settimeslot() BEIDE neu verschalten DARF, MUESSEN TxOffs/RxOffs von Quelle<->Senke zu Rate gezogen werden */
    		   ((pscl->pSlotTab + rx1_idx)->RxOff == 0) &&
    		   ((pscl->pSlotTab + sink_idx)->RxOff == 0) &&
    		   ((pscl->pSlotTab + rx1_idx)->TxOff == 0) &&
    		   ((pscl->pSlotTab + sink_idx)->TxOff == 0) 
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
                /* da user_settimeslot() BEIDE neu verschalten DARF, MUESSEN wegen DTMFGen von Quelle<->Senke zu Rate gezogen werden */
    		   && ((pscl->pSlotTab + rx1_idx)->dtmfgen.ToneIdx == 0) &&
    		      ((pscl->pSlotTab + sink_idx)->dtmfgen.ToneIdx == 0) 
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    		   && ((pscl->pSlotTab + rx1_idx)->inst_eq == NULL) 
    		   && ((pscl->pSlotTab + sink_idx)->inst_eq == NULL) 
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
               ){
                /*--- rx2 nicht verschaltet, rx1 entspricht sink_idx  ---*/
                hwcrosspossible = 1;
                DBG_TRC(("%s: hwcrosspossible: %x <-> %x\n", __func__, sink_idx, rx1_idx));
            } else {
    		   DBG_WARN(("%s: no hwcrosspossible : src1(%x) %c= sink_idx(%x) src2=%x RxOff-sink=%x RxOff-src1=%x\n",
                           __func__, 
                           pslotlist->SourceIdx[0],
                           (pslotlist->SourceIdx[0] == sink_idx) ? '=' : '!',
                           sink_idx,
                           pslotlist->SourceIdx[1],
                           (pscl->pSlotTab + sink_idx)->RxOff,
                           (pscl->pSlotTab + rx1_idx)->RxOff
                           ));
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
                if(((pscl->pSlotTab + rx1_idx)->dtmfgen.ToneIdx) || 
                   ((pscl->pSlotTab + sink_idx)->dtmfgen.ToneIdx)) {
                    DBG_WARN(("%s: no hwcrosspossible while dtmfgen : %x <-> %x\n", __func__, sink_idx, rx1_idx));
                }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
            }
       }
    }
    user_settimeslot.sink_idx                   = sink_idx;
    user_settimeslot.source1_idx                = rx1_idx;
    user_settimeslot.source2_idx                = rx2_idx;
    user_settimeslot.hwcross_possible           = hwcrosspossible;
    user_settimeslot.hwrcv_on                   = (rx1_idx != PCMROUTE_NO_HANDLE) || (rx2_idx != PCMROUTE_NO_HANDLE);
    user_settimeslot.hwsend_on                  = ((rx1_idx != PCMROUTE_NO_HANDLE) && (rx1_idx != sink_idx)) || 
                                                  ((rx2_idx != PCMROUTE_NO_HANDLE) && (rx2_idx != sink_idx)) ||
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
    /*--- selbst wenn sink_idx == rx1_idx (rcv-only-Mode) muss in diesem Fall senden angeschaltet werden ---*/
                                                  ((pscl->pSlotTab + sink_idx)->dtmfgen.ToneIdx != 0)  ||
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
                                                  0;     
    user_settimeslot.reserved                   = 0;
    ec_off  = (pscl->pSlotTab + sink_idx)->CEDDetect ? SLOT_NO_EC : 0; 
    if(rx1_idx != PCMROUTE_NO_HANDLE) {
        ec_off |= (pscl->pSlotTab + rx1_idx)->CEDDetect ? SLOT_NO_EC : 0; 
    }
    if(rx2_idx != PCMROUTE_NO_HANDLE) {
        ec_off |= (pscl->pSlotTab + rx2_idx)->CEDDetect ? SLOT_NO_EC : 0; 
    }
    user_settimeslot.sink_idx_txcodecparam      = ((pscl->pSlotTab + sink_idx)->txCodecParam | ec_off);
    user_settimeslot.source1_idx_rxcodecparam   = (rx1_idx == PCMROUTE_NO_HANDLE) ? 0 : ((pscl->pSlotTab + rx1_idx)->rxCodecParam | ec_off); 
    user_settimeslot.source2_idx_rxcodecparam   = (rx2_idx == PCMROUTE_NO_HANDLE) ? 0 : ((pscl->pSlotTab + rx2_idx)->rxCodecParam | ec_off);
    /*--- noch melden, das sich Verschaltung geaendert ---*/
    /*--- Referenz im DSP (-> enqueue) oder Kernel (PCMLINK_NO_VOICE_DSP) ---*/
#if defined(PCMLINK_UK0_HACK)
    /*--- kein Hw-Cross, da TE extern ---*/
    user_settimeslot.hwcross_possible           = 0;
#endif/*--- #if defined(PCMLINK_UK0_HACK) ---*/
    if(pscl->signalize) {
        pcmroute_signalize_usersettimeslot(&user_settimeslot);
    }
    /*--------------------------------------------------------------------------------*\
     * jetzt die Nacharbeit: falls Senke komplett entfernt, kann es sein, dass 
     * diese Senke noch irgendwo als Quelle existiert. Dann muss dem ISDN-Treiber
     * mitgeteilt werden, das dieser (ehemalige Senken-)Slot immerhin noch Daten empfangen muss (rcv-only-Mode) !
    \*--------------------------------------------------------------------------------*/
    if((sink_idx != PCMROUTE_NO_HANDLE) && (rx1_idx == PCMROUTE_NO_HANDLE) && (rx2_idx == PCMROUTE_NO_HANDLE)) {
         /*--- es kann aber sein, das die gerade entfernte Senke noch irgendwo Quelle ist: ---*/
         if(pcmroute_findslot_as_source(pscl, sink_idx, 1) != PCMROUTE_NO_HANDLE) {
             /*--- ... als Quelle gefunden: signalisieren das da noch rcv-only aktiv sein muss !! ---*/
             pcmroute_userset(pscl, sink_idx, sink_idx, PCMROUTE_NO_HANDLE);
         }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int pcmroute_ismultisrcslot(struct _slotconnection_list *pscl, unsigned int slot_idx) {
    struct _slotentry_priv *pslot;
    if(slot_idx >= pscl->SlotTabEntries) {
        return 0;
    }
    pslot = pscl->pSlotTab + slot_idx;
    return (pslot->rxCodecParam & SLOT_MULTISRC) ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
 * schaut ob der Slot ueberhaupt noch irgendwo verschaltet
 * fast: bei ersten gefunden return
 * verodert:
 * 0x1: als Senke
 * 0x2: als Quelle
 * 0x4: als SavedQuelle
\*--------------------------------------------------------------------------------*/
unsigned int pcmroute_is_slot_activ(struct _slotconnection_list *pscl, unsigned int slot, unsigned int fast) {
    struct _slotlistentry *pslotlist = pscl->Anker;
    unsigned int ret = 0;
    int i;
    while(pslotlist) {
        DBG_TRC(("%s: slot %x: in %x %x(%x) %x(%x)\n", __func__, slot,    pslotlist->SinkIdx, 
                                                                            pslotlist->SourceIdx[0], 
                                                                            pslotlist->SaveSourceIdx[0],
                                                                            pslotlist->SourceIdx[1], 
                                                                            pslotlist->SaveSourceIdx[1]));
        if(slot == pslotlist->SinkIdx) {
            ret |= 1;
            if(fast) return ret;
        }
        for(i = 0; i < 2; i++) {
            if(slot == pslotlist->SourceIdx[i]) {
                ret |= 2;
                if(fast) return ret;
            }
            if(pcmroute_ismultisrcslot(pscl, pslotlist->SourceIdx[i])) {
                if(slot == pslotlist->SaveSourceIdx[i]) {
                    ret |= 4;
                    if(fast) return ret;
                }
            }
        }
        if((ret & 0x7) == 0x7) {
            return ret;
        }
        pslotlist     = pslotlist->next;
    }
    /*--- if(ret == 0) {DBG_ERR(("%s slot %x doesn't exist\n", __func__, slot)); } ---*/
    return ret;
}
/*--------------------------------------------------------------------------------*\
 * tausche ALLE RxTimeslots OldRx durch NewRx 
\*--------------------------------------------------------------------------------*/
void pcmroute_setrxtimeslot(struct _slotconnection_list *pscl, unsigned char OldRx, unsigned char NewRx){
    struct _slotlistentry *pslotlist;
    struct _slotlistentry *last = NULL;

    if((NewRx >= pscl->SlotTabEntries) && (NewRx != PCMROUTE_NO_HANDLE) && (NewRx != PCMROUTE_OFF)) {
        DBG_ERR(("%s(%s): ERROR: invalid NewRx = %x\n", __func__, pscl->signalize ? "router" : "local", NewRx));
        return;
    }
    pslotlist = pscl->Anker;
    DBG_TRC_LIST(("%s: %x -> %x ?\n", __func__, OldRx, NewRx));
    while(pslotlist) {
        unsigned char ChangeRx1 = (OldRx == pslotlist->SourceIdx[0]) || (OldRx == pslotlist->SaveSourceIdx[0]) ? NewRx : PCMROUTE_NO_HANDLE;
        unsigned char ChangeRx2 = (OldRx == pslotlist->SourceIdx[1]) || (OldRx == pslotlist->SaveSourceIdx[1]) ? NewRx : PCMROUTE_NO_HANDLE; 
        if((ChangeRx1 != PCMROUTE_NO_HANDLE) || (ChangeRx2 != PCMROUTE_NO_HANDLE)) {
            DBG_TRC_LIST(("%s %x: %x ->  %x %x\n", __func__, pslotlist->SinkIdx, OldRx, ChangeRx1, ChangeRx2));
            if(l_pcmroute_fill(pscl, pslotlist, ChangeRx1, ChangeRx2)){
                /*--- Checke nun ob der Eintrag dadurch nun komplett rausfliegt ---*/
                DBG_TRC_LIST(("%s: really changed %x: %x %x\n", __func__, pslotlist->SinkIdx, pslotlist->SourceIdx[0], pslotlist->SourceIdx[1]));
                if(l_adddremove_entry(pscl, pslotlist, last, 0)) {
                    /*--- wurde aus Liste gelöscht -> beginne von vorn ---*/
                    last      = NULL;
                    pslotlist = pscl->Anker;
                    continue;
                }
            }
        }
        last      = pslotlist;
        pslotlist = pslotlist->next;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_resetmultislot(struct _slotconnection_list *pscl, unsigned char slot) {
    struct _slotlistentry *pslotlist;
    struct _slotlistentry *last; 

    DBG_TRC(("pcmroute_resetmultislot: %x\n", slot));
    /*--- Senke sollte vorhanden sein ---*/
    pslotlist = pcmroute_findslot_by_sink(pscl, &last, slot);
    if(pslotlist == NULL) {
        return;
    }
    if(pcmroute_ismultisrcslot(pscl, pslotlist->SourceIdx[0])){ 
        DBG_TRC(("l_pcmroute_resetmultislot: %x is MultiSlot -> restore to %x\n", pslotlist->SourceIdx[0],  pslotlist->SaveSourceIdx[0]));
        pslotlist->SourceIdx[0]     = pslotlist->SaveSourceIdx[0];
        pslotlist->SaveSourceIdx[0] = PCMROUTE_NO_HANDLE;
        /*--- Checke nun ob der Eintrag dadurch nun rausfliegt/ andere Hw-Beschaltung ---*/
        l_adddremove_entry(pscl, pslotlist, last, 0);
    } else {
        DBG_TRC(("l_pcmroute_resetmultislot: %x no MultiSlot %x -> ignore\n", slot, pslotlist->SourceIdx[0]));
    }
}
/*--------------------------------------------------------------------------------*\
 * Füllt Rx/Rx2 
 * Returnwert: 1: wenn Änderung sonst 0
\*--------------------------------------------------------------------------------*/
static unsigned int l_pcmroute_fill(struct _slotconnection_list *pscl, struct _slotlistentry *pslotlist, unsigned char Rx, unsigned char Rx2) {
    unsigned int Changed = 0, rx_idx;
    unsigned char RxTab[2];
    RxTab[0] = Rx, RxTab[1] = Rx2;

    for(rx_idx = 0; rx_idx  < 2; rx_idx++) {
        if(RxTab[rx_idx] != PCMROUTE_NO_HANDLE) {
            if(RxTab[rx_idx] == PCMROUTE_OFF) {
                if(pslotlist->SourceIdx[rx_idx] != PCMROUTE_NO_HANDLE) {
                    /*--- ausschalten ---*/
                    unsigned char oldrx =  pslotlist->SourceIdx[rx_idx];
                    pslotlist->SourceIdx[rx_idx] = PCMROUTE_NO_HANDLE;
                    if(pcmroute_is_slot_activ(pscl, oldrx, 1) == 0) {
                        /*--------------------------------------------------------------------------------*\
                         evtl. verwaiste Kanaele abbauen: keine Senke aber ab jetzt auch nirgendwo mehr als Quelle
                         dies signalisieren, da sonst evtl. Hw-Verschaltung nicht aufgehoben wird (-> XDU-Requests)
                        \*--------------------------------------------------------------------------------*/
                        struct _user_settimeslotparam user_settimeslot;
                        memset(&user_settimeslot, 0, sizeof(user_settimeslot));
                        user_settimeslot.sink_idx              = oldrx;
                        user_settimeslot.source1_idx           = PCMROUTE_NO_HANDLE;
                        user_settimeslot.source2_idx           = PCMROUTE_NO_HANDLE;
                        user_settimeslot.sink_idx_txcodecparam = (pscl->pSlotTab + oldrx)->txCodecParam;
                        /*--- noch melden, das sich Verschaltung geaendert ---*/
                        if(pscl->signalize) {
                            DBG_TRC(("%s: no old_rx found: %x signalize\n", __func__, oldrx));
                            pcmroute_signalize_usersettimeslot(&user_settimeslot);
                        }
                    }
                    Changed |= 1;
                }
            } else if(pslotlist->SourceIdx[rx_idx] != RxTab[rx_idx]) {
                /*--- Werte nicht identisch ---*/
                if(pcmroute_ismultisrcslot(pscl, RxTab[rx_idx])){ 
                    /*--- der Neue ist ein MultiSourceSlot ---*/
                    if(!pcmroute_ismultisrcslot(pscl, pslotlist->SourceIdx[rx_idx])){
                        /*---  der neue ist kein MultiSourceSlot: alten sichern ---*/
                        pslotlist->SaveSourceIdx[rx_idx] = pslotlist->SourceIdx[rx_idx];
                    }
                } else {
                    /*--- der neue ist kein MultiSourceSlot: SaveSource aus ---*/
                    pslotlist->SaveSourceIdx[rx_idx] = PCMROUTE_NO_HANDLE;
                }
                pslotlist->SourceIdx[rx_idx] = RxTab[rx_idx];
                Changed |= 1;
            }
        }
    }
    return Changed;
}
/*--------------------------------------------------------------------------------*\
 *  sinkslot: Senke nach hierhin sollen die Daten gehen
 *  Rx:  Quelle 1
 *  Rx2: Quelle 2 (Konferenz)
\*--------------------------------------------------------------------------------*/
void pcmroute_settimeslot(struct _slotconnection_list *pscl, unsigned char sinkslot, unsigned char Rx, unsigned char Rx2){
    struct _slotlistentry *pslotlist;
    struct _slotlistentry *newlist = NULL, *last; 
    if(sinkslot >= pscl->SlotTabEntries){
        return;
    }
    /*--- Wertebereich bereinigen ---*/
    if((Rx  >= pscl->SlotTabEntries) && (Rx  != PCMROUTE_OFF)) Rx  = PCMROUTE_NO_HANDLE;
    if((Rx2 >= pscl->SlotTabEntries) && (Rx2 != PCMROUTE_OFF)) Rx2 = PCMROUTE_NO_HANDLE; 

    DBG_TRC(("pcmroute_settimeslot: %x %x %x\n", sinkslot, Rx, Rx2));
    /*--- suche ob Senke schon vorhanden  ---*/
    pslotlist = pcmroute_findslot_by_sink(pscl, &last, sinkslot);
    if(pslotlist == NULL) {
        DBG_TRC(("pcmroute_settimeslot: sinkslot(%x) alloc\n", sinkslot));
        pslotlist = newlist = l_alloc_slotlistentry(pscl);
        if(pslotlist == NULL) {
            DBG_ERR(("pcmroute_settimeslot(%s): slot(%x) alloc-error\n", pscl->signalize ? "router" : "local", sinkslot));
            return;
        }
        pslotlist->SinkIdx = sinkslot;
    }
    if(l_pcmroute_fill(pscl, pslotlist, Rx, Rx2) == 0){
        /*--- es hat sich nichts geaendert: raus ---*/
        if(newlist) {
            /*--- falls neuer Eintrag: raus ---*/
            DBG_TRC(("pcmroute_settimeslot: new entry but nothing todo: %x %x %x\n", sinkslot, Rx, Rx2));
            l_adddremove_entry(pscl, pslotlist, last, 1);
        }
        return;
    }
    DBG_TRC(("pcmroute_settimeslot: %s: %x %x %x\n", newlist ? "new" :"change", sinkslot, Rx, Rx2));
    l_adddremove_entry(pscl, pslotlist, last, newlist ? 1 : 0);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_get_realsource_idx(struct _slotconnection_list *pscl, struct _slotlistentry *pslotlist, unsigned char idx) {
    if(pcmroute_ismultisrcslot(pscl, pslotlist->SourceIdx[idx])) {
        return pslotlist->SaveSourceIdx[idx];
    }
    return pslotlist->SourceIdx[idx];
}
/*--------------------------------------------------------------------------------*\
 * Teste ob es sich um eine reine Duplex-Verbindung handelt
 * ret: PCMROUTE_NO_HANDLE nicht gefunden bzw. mehrfach als Quelle
 *      sonst liefere Gegenpart
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_checkduplex_connection(struct _slotconnection_list *pscl, unsigned char slot){
    struct _slotlistentry *pslotlist;
    unsigned int found = 0;
    unsigned char rx1slot = PCMROUTE_NO_HANDLE, rx2slot = PCMROUTE_NO_HANDLE, sinkslot = PCMROUTE_NO_HANDLE;

    if(pcmroute_ismultisrcslot(pscl, slot)) {
        return PCMROUTE_NO_HANDLE;
    }
    pslotlist = pscl->Anker;
    while(pslotlist) {
        if(slot == pslotlist->SinkIdx) {
            rx1slot = pslotlist->SourceIdx[0];
            rx2slot = pslotlist->SourceIdx[1];
        } else if((slot == pslotlist->SourceIdx[0]) || (slot == pslotlist->SaveSourceIdx[0]) ||
                  (slot == pslotlist->SourceIdx[1]) || (slot == pslotlist->SaveSourceIdx[1])) {
            found++;
            if(found > 1) {
                /*--- mehr als einmal als Quelle genutzt  ---*/
                DBG_ERR(("%s: found to much src %x\n", __func__, slot));
                return PCMROUTE_NO_HANDLE;
            }
            sinkslot  = pslotlist->SinkIdx; /*--- hier haben wir den Slot als Quelle ---*/
            DBG_ERR(("%s(%s): sink_idx %x: %x %x(%x) %x(%x)\n", __func__, pscl->signalize ? "router" : "local", sinkslot, 
                                                                          pslotlist->SinkIdx, pslotlist->SourceIdx[0], pslotlist->SaveSourceIdx[0],     
                                                                          pslotlist->SourceIdx[1], pslotlist->SaveSourceIdx[1]
                        ));
        }
        pslotlist = pslotlist->next;
    }
    if(found == 0) {
        /*--- der Slot ist nirgendswo als Quelle eingetragen ---*/
        DBG_ERR(("%s: slot isn't src %x\n", __func__, slot));
        return PCMROUTE_NO_HANDLE;
    }
    if((rx1slot != PCMROUTE_NO_HANDLE) && (rx2slot != PCMROUTE_NO_HANDLE)) {
        /*--- der Slot bedient sich zweier Quellen ---*/
        DBG_ERR(("%s: slot %x has %x %x\n", __func__, slot, rx1slot, rx2slot));
        return PCMROUTE_NO_HANDLE;
    }
    if(rx1slot == PCMROUTE_NO_HANDLE) {
        rx1slot = rx2slot;
    }
    if(rx1slot == PCMROUTE_NO_HANDLE) {
        /*--- der Slot hat keine Quelle ---*/
        DBG_ERR(("%s: slot %x has no src\n", __func__, slot));
        return  PCMROUTE_NO_HANDLE;
    }
    if(rx1slot != sinkslot) {
        /*--- Missmatch Slot zu seinem Gegenpart ---*/
        DBG_ERR(("%s: slot %x isn't connected with %x\n", __func__, slot, sinkslot));
        return  PCMROUTE_NO_HANDLE;
    }
    return sinkslot;
}
/*--------------------------------------------------------------------------------*\
 * Suche ob sinkslot irgendwo als Quelle eingetragen und liefere dazugehoerige Senke
 * flag: 0 nur wenn einmalig - sonst ersten 
 * ret: PCMROUTE_NO_HANDLE nicht gefunden bzw. mehrfach als Quelle
 *      sonst liefere Senke
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_findslot_as_source(struct _slotconnection_list *pscl, unsigned char sinkslot, unsigned int flag){
    struct _slotlistentry *pslotlist;
    unsigned int found = 0;
    unsigned char Rx = PCMROUTE_NO_HANDLE;

    if(pcmroute_ismultisrcslot(pscl, sinkslot)) {
        return PCMROUTE_NO_HANDLE;
    }
    pslotlist = pscl->Anker;
    while(pslotlist) {
        if(sinkslot == pslotlist->SinkIdx) {
            /*--- es ist nur erlaubt mit sich "selbst" verbunden zu sein ---*/
            unsigned char rxslot = pcmroute_get_realsource_idx(pscl, pslotlist, 0);
            if((rxslot != PCMROUTE_NO_HANDLE) && (rxslot != sinkslot)) {
                found = 0;
                break;
            }
            rxslot = pcmroute_get_realsource_idx(pscl, pslotlist, 1);
            if((rxslot != PCMROUTE_NO_HANDLE) && (rxslot != sinkslot)) {
                found = 0;
                break;
            }
        /*--- suche ob slot irgendwo als Quelle eingetragen ---*/
        } else if((sinkslot == pslotlist->SourceIdx[0]) || (sinkslot == pslotlist->SaveSourceIdx[0]) ||
                  (sinkslot == pslotlist->SourceIdx[1]) || (sinkslot == pslotlist->SaveSourceIdx[1])) {
            found++;
            if(found > 1) {
                DBG_ERR(("%s: found more %x\n", __func__, sinkslot));
                break;
            }
            Rx  = pslotlist->SinkIdx; /*--- dies wird die neue Quelle ---*/
            if(flag) {
                break;
            }
            DBG_ERR(("%s(%s): sink_idx %x: %x %x(%x) %x(%x)\n", __func__, pscl->signalize ? "router" : "local", sinkslot, 
                                                                          pslotlist->SinkIdx, pslotlist->SourceIdx[0], pslotlist->SaveSourceIdx[0],     
                                                                          pslotlist->SourceIdx[1], pslotlist->SaveSourceIdx[1]     
                        ));
        }
        pslotlist = pslotlist->next;
    }
    return (found == 1) ? Rx : PCMROUTE_NO_HANDLE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_restoretimeslot_duplex(struct _slotconnection_list *pscl, unsigned char sinkslot){
    unsigned char Rx;
    if((Rx = pcmroute_findslot_as_source(pscl, sinkslot, 0)) != PCMROUTE_NO_HANDLE) {
        /*--- genau einen Eintrag gefunden ---*/
        DBG_WARN(("%s(%s): sink_idx %x with src_idx %x\n", __func__, pscl->signalize ? "router" : "local", sinkslot, Rx));
        /*--- STD_PRINTF(("l_pcmroute_restoretimeslot_duplex: sink_idx %x with src_idx %x\n", sinkslot, Rx)); ---*/
        pcmroute_settimeslot(pscl, sinkslot, Rx, PCMROUTE_NO_HANDLE);
    }
}
/*--------------------------------------------------------------------------------*\
 * falls keine Senke gefunden wird - trotzdem aufloesen
\*--------------------------------------------------------------------------------*/
void pcmroute_resetimeslot_duplex(struct _slotconnection_list *pscl, unsigned char slot){
    unsigned int i;
    unsigned int found = 0;
    struct _slotlistentry *pslotlist;
    struct _slotlistentry *pslotlist_src;
    unsigned char rx1, rx2, rxoff[2];

    pslotlist = pcmroute_findslot_by_sink(pscl, NULL, slot);
    if(pslotlist == NULL) {
        return;
    }
    DBG_TRC(("%s: %x %x(%x) %x(%x)\n", __func__ , slot, pslotlist->SourceIdx[0], pslotlist->SaveSourceIdx[0], pslotlist->SourceIdx[1], pslotlist->SaveSourceIdx[1]));
    rxoff[0] = PCMROUTE_NO_HANDLE;
    rxoff[1] = PCMROUTE_NO_HANDLE;
    for(i = 0; i < 2; i++) {
        unsigned char Rx = pslotlist->SourceIdx[i];
        if(pcmroute_ismultisrcslot(pscl, Rx)){
            /*--- die echte Quelle nehmen statt Multislot ---*/
            Rx = pslotlist->SaveSourceIdx[i];
        }
        if((Rx == PCMROUTE_NO_HANDLE) || (Rx == slot)) {
            continue;
        }
        pslotlist_src = pcmroute_findslot_by_sink(pscl, NULL, Rx);
        if(pslotlist_src == NULL) {
            continue;
        }
        DBG_TRC(("%s: src found: %x %x(%x) %x(%x)\n", __func__ , Rx, pslotlist_src->SourceIdx[0], pslotlist_src->SaveSourceIdx[0], pslotlist_src->SourceIdx[1], pslotlist_src->SaveSourceIdx[1]));
        /*--- Checke ob in dieser Quelle der slot enthalten ist: dann disconnect! ---*/
        if((pslotlist_src->SourceIdx[0] == slot) || (pslotlist_src->SaveSourceIdx[0] == slot))  {
            rx1      = PCMROUTE_OFF;
            rxoff[i] = PCMROUTE_OFF;
        } else {
            rx1 = PCMROUTE_NO_HANDLE;
        }
        if((pslotlist_src->SourceIdx[1] == slot) || (pslotlist_src->SaveSourceIdx[1] == slot))  {
            rx2      = PCMROUTE_OFF;
            rxoff[i] = PCMROUTE_OFF;
        } else {
            rx2 = PCMROUTE_NO_HANDLE;
        }
        DBG_TRC(("%s: src found: %x %x(%x) %x(%x) -> settimeslot: %x %x %x\n", __func__ , Rx, pslotlist_src->SourceIdx[0], pslotlist_src->SaveSourceIdx[0], pslotlist_src->SourceIdx[1], pslotlist_src->SaveSourceIdx[1], Rx, rx1, rx2));
        pcmroute_settimeslot(pscl, Rx, rx1, rx2);
        found = 1;
    }
    if(found == 0) {
        /*--- keine Quelle mehr gefunden: dann Senke komplett austragen ---*/
        DBG_WARN(("%s: no src for sink found  %x %x(%x) %x(%x)\n", __func__ , slot, pslotlist->SourceIdx[0], pslotlist->SaveSourceIdx[0], pslotlist->SourceIdx[1], pslotlist->SaveSourceIdx[1]));
        rxoff[0] = PCMROUTE_OFF;
        rxoff[1] = PCMROUTE_OFF;
    }
    /*--- nun erst Senke aufloesen, da oben ja Sourcen noch gebraucht wurden ---*/
    DBG_TRC(("%s: sink -> settimeslot: %x %x %x\n", __func__ , slot, rxoff[0], rxoff[1]));
    pcmroute_settimeslot(pscl, slot, rxoff[0], rxoff[1]);
}

/*--------------------------------------------------------------------------------*\
 * Ermittelt, wieviele Senken mit folgender Quelle verbunden sind - Slot[num]
 * num: 0 oder 1
 * Funktion kontextfest
 * ret: 0 ok (gefunden) sonst nicht gefunden
\*--------------------------------------------------------------------------------*/
unsigned int pcmroute_numconnectedwithsrc(struct _slotconnection_list *pscl, unsigned char src_idx, unsigned char num) {
    struct _slotlistentry *pslotlist;
    unsigned int ret = 0;

    if((src_idx >= pscl->SlotTabEntries) || (num > 1)) {
        return ret;
    }
    pslotlist = pscl->Anker;
    while(pslotlist) {
        if(pslotlist->SourceIdx[num] == src_idx) {
            ret++;
        }
        pslotlist = DSP_TO_MIPS_ADDR(pslotlist->next);
    }
    return ret;
}
