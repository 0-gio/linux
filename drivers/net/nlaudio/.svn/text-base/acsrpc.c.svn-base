
#define EXPORT_MODULE
#include "acsrpc.h"
#undef EXPORT_MODULE

#include "parser.h"
//#include <utillib.h>
//#include <timercb.h>
//#include <assert.h>

//#ifdef NDEBUG
#define debugmsg(b,a...)
//#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#define RPC_MAX_IFACES_PER_SOCKET       10

#define RPC_CONTROL_POS_UNHAND_ID       0
#define RPC_CONTROL_POS_CLOSE           1
#define RPC_CONTROL_POS_CONNECTED       2
#define RPC_CONTROL_POS_AUTHENTICATED   3
#define RPC_CONTROL_POS_EVERY_ERROR     4
#define RPC_CONTROL_POS_UNHAND_ERROR    5
#define RPC_CONTROL_POS_COUNT           6

#define RPC_RSOCK_LISTEN                0
#define RPC_RSOCK_CONTROL               1
#define RPC_RSOCK_SERVER                2
#define RPC_RSOCK_CLIENT                3
#define RPC_RSOCK_CHECK                 4

#define RPC_STATE_CLOSED                0
#define RPC_STATE_WAIT_RECONNECT        1
#define RPC_STATE_CLOSEING              2
#define RPC_STATE_LISTEN                3
#define RPC_STATE_CONNECTING            4
#define RPC_STATE_CONNECTED             5

#define RPCID_CONTROL_INIT              rpc_id_cntl (0xFF00)
#define RPCID_CONTROL_INIT_HANDSHAKE    rpc_id_cntl (0xFF01)
#define RPCID_CONTROL_AUTH_INIT         rpc_id_cntl (0xFF02)
#define RPCID_CONTROL_AUTH_SEND         rpc_id_cntl (0xFF03)
#define RPCID_CONTROL_REGISTER          rpc_id_cntl (0xFF10)
#define RPCID_CONTROL_RELEASE           rpc_id_cntl (0xFF11)

#define RPC_OPTION_AUTH_INTERN_BLOCK    0x80000000
#define RPC_OPTION_AUTH_INTERN_ACTIVE   0x40000000
#define RPC_OPTION_AUTH_INTERN_ALL      0xF0000000

#define RPC_SALT_STRSIZE                100

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

typedef struct {
    lq_Item                 list;
    datastruct_t            recvdata;
    uint32_t                state;
    uint32_t                count_rsocks;
    struct csock           *csock;
    rpc_sockdata_t         *rsocks[RPC_MAX_IFACES_PER_SOCKET];
} intern_csock_t;

typedef struct {
    lq_Item                 list;
    const rpc_ifaceinfo_t  *info;
    const rpc_idcallback_t *callbacks;
    hunion_t                handle;
    uint32_t                options;
    uint32_t                count_ids;
    rpc_parser_idparams_t   idparams[0];
} intern_iface_info_t;

typedef struct {
    uint32_t                id;
    time_t                  timeout;
    rpc_parser_idparams_t  *idparams;
    rpc_callback_t          callback;
} intern_idcallback_t;

typedef struct {
    lq_Item                 list;
    uint32_t                msgnr;
    struct timer_list       timer;
    intern_idcallback_t    *idcallback;
    rpc_sockdata_t         *rsock;
    hunion_t                handle;
} intern_msginfo_t;

struct rpc_sockdata_t {
    intern_csock_t         *master;
    uint32_t                sendid;
    uint32_t                recvid;
    uint32_t                type;
    uint32_t                options;
    intern_iface_info_t    *iface;
    hunion_t                handle;
    lq_List                 sendmsglist;
    lq_List                 recvmsglist;
    uint32_t                cur_msgnr;
    uint32_t                count_callbacks;
    intern_idcallback_t     callbacks[0];
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#if !defined (NO_DEBUGMSG) || !defined (NDEBUG)
int gDbg_Connections = -2;
#endif

static lq_List g_intern_list_iface          = { 0, 0, 0 };
static lq_List g_intern_list_sock           = { 0, 0, 0 };

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

static sinfo_t              intern_find_ifaceinfo     (const char *iface_name, uint32_t version, intern_iface_info_t **ppIface);
static intern_csock_t      *intern_new_csock          (rpc_callback_t callback);
static sinfo_t              intern_new_rsock          (rpc_sockdata_t **prsock, const char *iface_name, uint32_t version, uint32_t type,
                                                       const rpc_idcallback_t *callbacks);
static void                 intern_rsock_initcallback (rpc_sockdata_t *rsock, uint32_t pos, uint32_t id,
                                                       rpc_parser_idparams_t *idparams, const rpc_idcallback_t *cbarray);
static sinfo_t              intern_add_rsock_2_csock  (rpc_sockdata_t *rsock, intern_csock_t *pCSock);

static intern_msginfo_t    *intern_get_msginfo        (lq_List *pList, uint32_t msgnr);
static intern_msginfo_t    *intern_new_msginfo_send   (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle);
static intern_msginfo_t    *intern_new_msginfo        (rpc_sockdata_t *rsock, uint32_t msgnr, uint32_t id);

static void                 intern_callback_pos       (rpc_sockdata_t *rsock, uint32_t pos, sinfo_t status, hunion_t handle);
static rpc_callback_t       intern_get_callback2use   (rpc_sockdata_t *rsock, intern_msginfo_t *pInfo, sinfo_t status);
static void                 intern_handle_send_error  (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, sinfo_t status);
static void                 intern_rsock_closed       (rpc_sockdata_t *rsock, sinfo_t status);

static void                 intern_send_cbuf          (rpc_sockdata_t *rsock, intern_msginfo_t *pInfo, sinfo_t status,
                                                       struct cbuf *cbuf, uint32_t direction);

static sinfo_t              intern_callback_unhand_id (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, sinfo_t status,
                                                       void *params);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t rpc_addiface (const rpc_ifaceinfo_t *iface_info, const rpc_idparams_t *iface_params, const hunion_t iface_handle,
                      const rpc_idcallback_t *srv_callbacks) {
    uint32_t             i     = 0;
    intern_iface_info_t *pInfo = 0;
    if (lq_Empty (&g_intern_list_iface)) {
        if (iface_info) {
            sinfo_t fret = rpc_addiface (0, 0, HU_NULL, 0);
            if (infoError (fret)) {
                return fret;
            }
        } else {
            static const rpc_idparams_t local_control_paramlist[] = {
                { RPCID_CONTROL_REGISTER,  "44s",   "444A{4}" }, // recvid, version, name | null, sendid, options, Array{IDs}
                { RPCID_CONTROL_RELEASE,   "4",     0         }, // recvid
                { RPCID_CONTROL_AUTH_INIT, "44ss",  "s"       }, // srvid, option, cln_salt, user | srv_salt
                { RPCID_CONTROL_AUTH_SEND, "44sss", 0         }, // srvid, option, cln_salt, user, password
                { RPCID_CONTROL_ENDOFLIST, 0,       0         }
            };
            static const rpc_ifaceinfo_t local_control_inface_info = { "#", 0 };
            iface_info   = &local_control_inface_info;
            iface_params = local_control_paramlist;
        }
    }
    assert (iface_info != 0);
    assert (iface_info->name != 0);
    assert (*iface_info->name != 0);
    assert (iface_params != 0);
    if (infoSuccess (intern_find_ifaceinfo (iface_info->name, iface_info->version, &pInfo))) {
        assert (pInfo != 0);
        if (srv_callbacks != 0) {
            if (pInfo->callbacks != 0) {
                assert (0); // Mehrfache Nutzung des selben Server-Iface im selben Prozess geht momentan nicht!!
                return iErr_ResourceBusy;
            }
            pInfo->callbacks = srv_callbacks;
        }
        return i_Okay;
    }
    while (iface_params[i].id != RPCID_CONTROL_ENDOFLIST) {
        i++;
    }
    if (i > 0) {
        pInfo = calloc (1, sizeof (intern_iface_info_t) + i * sizeof (rpc_parser_idparams_t));
        if (!pInfo) {
            return iErr_NoMemory;
        }
        pInfo->info      = iface_info;
        pInfo->handle    = iface_handle;
        pInfo->callbacks = srv_callbacks;
        pInfo->count_ids = i;
        do {
            i--;
            rpc_init_idparams (pInfo->idparams + i, iface_params + i);
        } while (i > 0);
        lq_AddLast (&g_intern_list_iface, &pInfo->list);
        return i_Okay;
    }
    assert (0);
    return iErr_DataInvalid;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_delifaces (void) {
    intern_iface_info_t *pIface;
    assert (lq_Empty (&g_intern_list_sock));
    while ((pIface = (intern_iface_info_t *)lq_RemoveLast (&g_intern_list_iface)) != 0) {
        free (pIface);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_close (rpc_sockdata_t *rsock) {
    assert (rsock != 0);
    if (rsock->master && (rsock->master->state > RPC_STATE_CLOSEING)) {
        assert (rsock->master->count_rsocks > 0);
        assert (rsock->recvid < RPC_MAX_IFACES_PER_SOCKET);
        assert (rsock->master->rsocks[rsock->recvid] == rsock);
        if (rsock->master->count_rsocks <= 2) {
            // rsocks[0] ist der Control-Kanal und darf hier nicht mitgezählt werden
            if (rsock->master->state > RPC_STATE_CLOSEING) {
                rsock->master->state = RPC_STATE_CLOSEING;
                assert (rsock->master->csock != 0);
                csock_close (rsock->master->csock, 0);
            } else {
                kernel_csock_closed (0, rsock->master);
            }
        } else {
            rpc_send_req (rsock->master->rsocks[0], RPCID_CONTROL_RELEASE, HU_CAST(rsock), rsock->recvid);
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_close_all (void) {
    intern_csock_t *pCSock = lq_First (&g_intern_list_sock);
    for (; pCSock != 0; pCSock = lq_Next (&pCSock->list)) {
        if (pCSock->state > RPC_STATE_CLOSEING) {
            pCSock->state = RPC_STATE_CLOSEING;
            csock_close (pCSock->csock, 0);
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

int rpc_isempty (void) {
    return lq_Empty (&g_intern_list_sock);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

int rpc_isidle (rpc_sockdata_t *rsock) {
    assert (rsock != 0);
    return lq_Empty (&rsock->sendmsglist);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

rpc_sockdata_t *rpc_find_iface (const rpc_ifaceinfo_t *iface_info, rpc_sockdata_t *last_rsock) {
    intern_csock_t *pCSock;
    uint32_t        pos;
    assert (iface_info != 0);
    if (last_rsock == 0) {
        pCSock = lq_First (&g_intern_list_sock);
        pos    = 1;
    } else {
        pCSock = last_rsock->master;
        pos    = last_rsock->recvid + 1;
    }
    for (; pCSock != 0; pCSock = lq_Next (&pCSock->list)) {
        for (; pos < RPC_MAX_IFACES_PER_SOCKET; pos++) {
            if ((pCSock->rsocks[pos]) && (pCSock->rsocks[pos]->iface->info == iface_info)) {
                // TODO?: iface_info-Inhalt und nicht die Pointer vergleichen?
                return pCSock->rsocks[pos];
            }
        }
        pos = 1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

const char *rpc_get_iface_name (rpc_sockdata_t *rsock) {
    assert (rsock != 0);
    assert (rsock->iface != 0);
    assert (rsock->iface->info != 0);
    assert (rsock->iface->info->name != 0);
    assert (*rsock->iface->info->name != 0);
    return rsock->iface->info->name;
}

uint32_t rpc_get_iface_version (rpc_sockdata_t *rsock) {
    assert (rsock != 0);
    assert (rsock->iface != 0);
    assert (rsock->iface->info != 0);
    return rsock->iface->info->version;
}

hunion_t rpc_get_iface_handle (rpc_sockdata_t *rsock) {
    assert (rsock != 0);
    assert (rsock->iface != 0);
    return rsock->iface->handle;
}

hunion_t rpc_get_user_handle (rpc_sockdata_t *rsock) {
    assert (rsock != 0);
    return rsock->handle;
}

hunion_t *rpc_user_handle (rpc_sockdata_t *rsock) {
    assert (rsock != 0);
    return &rsock->handle;
}

hunion_t *rpc_iface_handle (const rpc_ifaceinfo_t *iface_info) {
    intern_iface_info_t *pIface = lq_First (&g_intern_list_iface);
    assert (iface_info != 0);
    for (; pIface != 0; pIface = lq_Next (&pIface->list)) {
        if (strcmp (pIface->info->name, iface_info->name) == 0) {
            return &pIface->handle;
        }
    }
    assert (0);
    return 0;
}

void rpc_change_callback (rpc_sockdata_t *rsock, uint32_t id, const rpc_callback_t callback) {
    uint32_t i = rsock->count_callbacks;
    assert (i > 0);
    do {
        i--;
        if (rsock->callbacks[i].id == id) {
            rsock->callbacks[i].callback = callback;
            return;
        }
    } while (i > 0);
    assert (0);
}

void rpc_change_callbacks  (rpc_sockdata_t *rsock, const rpc_idcallback_t *callbacks) {
    assert (rsock != 0);
    assert (callbacks != 0);
    assert (callbacks->id != RPCID_CONTROL_ENDOFLIST);
    do {
        rpc_change_callback (rsock, callbacks->id, callbacks->callback);
        callbacks++;
    } while (callbacks->id != RPCID_CONTROL_ENDOFLIST);

}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_req (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, ...) {
    va_list args;
    va_start (args, handle);
    rpc_send_req_v (rsock, id, handle, args);
    va_end (args);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_req_v (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, va_list args) {
    intern_msginfo_t *pInfo;
    assert (rsock != 0);
    assert (rsock->master != 0);
    pInfo = intern_new_msginfo_send (rsock, id, handle);
    if (pInfo) {
        struct cbuf *cbuf      = 0;
        uint32_t     direction = rpc_send_parse_varg (pInfo->idcallback->idparams, RPC_DIRECTION_REQ, &cbuf, args);
        intern_send_cbuf (rsock, pInfo, i_Okay, cbuf, direction);
    } else {
        intern_handle_send_error (rsock, id, handle, iErr_NoMemory);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_req_s (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, void *params) {
    intern_msginfo_t *pInfo;
    assert (rsock != 0);
    assert (rsock->master != 0);
    pInfo = intern_new_msginfo_send (rsock, id, handle);
    if (pInfo) {
        struct cbuf *cbuf      = 0;
        uint32_t     direction = rpc_send_parse_struct (pInfo->idcallback->idparams, RPC_DIRECTION_REQ, &cbuf, params);
        intern_send_cbuf (rsock, pInfo, i_Okay, cbuf, direction);
    } else {
        intern_handle_send_error (rsock, id, handle, iErr_NoMemory);
    }

}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_ack (rpc_sockdata_t *rsock, hunion_t handle, ...) {
    va_list args;
    va_start (args, handle);
    rpc_send_ack_wrn_v (rsock, i_Okay, handle, args);
    va_end (args);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_ack_v (rpc_sockdata_t *rsock, hunion_t handle, va_list args) {
    rpc_send_ack_wrn_v (rsock, i_Okay, handle, args);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_ack_s (rpc_sockdata_t *rsock, hunion_t handle, void *params) {
    rpc_send_ack_wrn_s (rsock, i_Okay, handle, params);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_ack_wrn (rpc_sockdata_t *rsock, sinfo_t status, hunion_t handle, ...) {
    va_list args;
    va_start (args, handle);
    rpc_send_ack_wrn_v (rsock, status, handle, args);
    va_end (args);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_ack_wrn_v (rpc_sockdata_t *rsock, sinfo_t status, hunion_t handle, va_list args) {
    uint32_t          direction;
    struct cbuf      *cbuf  = 0;
    intern_msginfo_t *pInfo = (intern_msginfo_t *)handle.ptr;
    assert (rsock != 0);
    assert (rsock->master != 0);
    assert (pInfo != 0);
    direction = rpc_send_parse_varg (pInfo->idcallback->idparams, RPC_DIRECTION_ACK, &cbuf, args);
    intern_send_cbuf (rsock, pInfo, status, cbuf, direction);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_ack_wrn_s (rpc_sockdata_t *rsock, sinfo_t status, hunion_t handle, void *params) {
    uint32_t          direction;
    struct cbuf      *cbuf  = 0;
    intern_msginfo_t *pInfo = (intern_msginfo_t *)handle.ptr;
    assert (rsock != 0);
    assert (rsock->master != 0);
    assert (pInfo != 0);
    direction = rpc_send_parse_struct (pInfo->idcallback->idparams, RPC_DIRECTION_ACK, &cbuf, params);
    intern_send_cbuf (rsock, pInfo, status, cbuf, direction);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_send_ack_err (rpc_sockdata_t *rsock, sinfo_t status, hunion_t handle) {
    intern_msginfo_t *pInfo = (intern_msginfo_t *)handle.ptr;
    assert (rsock != 0);
    assert (rsock->master != 0);
    assert (pInfo != 0);
    assert (infoError (status));
    intern_send_cbuf (rsock, pInfo, status, 0, (pInfo->idcallback->idparams->d[RPC_DIRECTION_ACK].flags & RPC_PARAMSFLAG_VOID) ?
                      RPC_DIRECTION_INTERNAL_NOTHING : RPC_DIRECTION_ACK);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_timeout (rpc_sockdata_t *rsock, uint32_t secs, ...) {
    va_list  args;
    uint32_t id;
    uint32_t i;
    assert (rsock != 0);
    va_start (args, secs);
    while ((id = va_arg (args, uint32_t)) !=  RPCID_CONTROL_ENDOFLIST) {
        i = rsock->count_callbacks;
        assert (i > 0);
        do {
            i--;
            if (rsock->callbacks[i].id == id) {
                rsock->callbacks[i].timeout = secs;
                assert ((rsock->type != RPC_RSOCK_CONTROL) || (id == RPCID_CONTROL_REGISTER) || (id == RPCID_CONTROL_RELEASE));
                assert ((rsock->type != RPC_RSOCK_SERVER) || (id >= rpc_id_2cln(0)));
                assert ((rsock->type != RPC_RSOCK_CLIENT) || ((id >= rpc_id_2srv(0)) && (id < rpc_id_2cln(0))));
                assert ((rsock->type == RPC_RSOCK_SERVER) || (rsock->type == RPC_RSOCK_CLIENT) ||
                        (rsock->type == RPC_RSOCK_CONTROL));
                break;
            }
        } while (i > 0);
        assert (i != 0);
    }
    va_end (args);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t rpc_csock_write (struct csock *csock, datastruct_t *pData) {
    int fret;
    assert (pData != 0);
    assert (pData->Pos < pData->Len);
    assert (pData->Len <= pData->MaxLen);
    fret = csock_write (csock, dsPosPtr (pData), dsProcLen (pData));
    if (fret > 0) {
        assert (fret <= dsProcLen (pData));
        pData->Pos += fret;
        return (pData->Pos == pData->Len) ? i_Full : i_Okay;
    }
    return (fret == 0) ? iWrn_NothingToDo : iErr_Unspecified;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t intern_find_ifaceinfo (const char *iface_name, uint32_t version, intern_iface_info_t **ppIface) {
    sinfo_t fret   = iErr_NotFound;
    assert (iface_name != 0);
    assert (*iface_name != 0);
    assert (ppIface != 0);
    if (!iface_name || !*iface_name) {
        fret = iErr_ParameterInvalid;
    } else {
        intern_iface_info_t *pIface = lq_First (&g_intern_list_iface);
        for (; pIface != 0; pIface = lq_Next (&pIface->list)) {
            if (strcmp (pIface->info->name, iface_name) == 0) {
                if (pIface->info->version == version) {
                    *ppIface = pIface;
                    fret     = i_Okay;
                    break;
                }
                fret = iErr_WrongVersion;
            }
        }
    }
    assert (infoError (fret) || (*ppIface != 0));
    assert (infoSuccess (fret) || (*ppIface == 0));
    return fret;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

intern_csock_t *intern_new_csock (rpc_callback_t callback) {
    intern_csock_t *pCSock = calloc (1, sizeof (intern_csock_t));
    if (pCSock) {
        if (infoSuccess (DataStructInitAlloc (&pCSock->recvdata, sizeof (rpc_dataheader_t)))) {
            rpc_idcallback_t idcallback[] = {
                { RPCID_CONTROL_UNHAND_ID, (callback) ? callback : intern_callback_unhand_id },
                { RPCID_CONTROL_ENDOFLIST, 0 }
            };
            rpc_sockdata_t *rsock;
            if (  infoSuccess (intern_new_rsock (&rsock, "#", 0, (callback) ? RPC_RSOCK_LISTEN : RPC_RSOCK_CONTROL, idcallback))
               && infoSuccess (intern_add_rsock_2_csock (rsock, pCSock))) {
                assert (pCSock->count_rsocks == 1);
                assert (pCSock->rsocks[0] != 0);
                rpc_timeout (pCSock->rsocks[0], 30, RPCID_CONTROL_REGISTER, RPCID_CONTROL_RELEASE, RPCID_CONTROL_ENDOFLIST);
                return pCSock;
            }
            DataStructFreePointer (&pCSock->recvdata);
        }
        free (pCSock);
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t intern_new_rsock (rpc_sockdata_t **prsock, const char *iface_name, uint32_t version, uint32_t type, const rpc_idcallback_t *callbacks) {
    // TODO: handle version!
    intern_iface_info_t *pIface = 0;
    sinfo_t              fret   = intern_find_ifaceinfo (iface_name, version, &pIface);
    assert (prsock != 0);
    *prsock = 0;
    assert (infoError (fret) || (pIface != 0));
    assert (infoSuccess (fret) || (pIface == 0));
    if (infoSuccess (fret)) {
        if (!strcmp (iface_name, "#") && (type != RPC_RSOCK_LISTEN) && (type != RPC_RSOCK_CONTROL) && (type != RPC_RSOCK_CHECK)) {
            fret = iErr_ParameterInvalid;
        } else {
            uint32_t i = pIface->count_ids;
            if (!callbacks) {
                callbacks = pIface->callbacks;
            }
            if (callbacks) {
                *prsock = calloc (1, sizeof (rpc_sockdata_t) + (i + RPC_CONTROL_POS_COUNT) * sizeof (intern_idcallback_t));
                if (*prsock) {
                    (*prsock)->iface           = pIface;
                    (*prsock)->type            = type;
                    (*prsock)->count_callbacks = i + RPC_CONTROL_POS_COUNT;
                    intern_rsock_initcallback (*prsock, RPC_CONTROL_POS_CLOSE, RPCID_CONTROL_CLOSED, 0, callbacks);
                    intern_rsock_initcallback (*prsock, RPC_CONTROL_POS_CONNECTED, RPCID_CONTROL_CONNECTED, 0, callbacks);
                    intern_rsock_initcallback (*prsock, RPC_CONTROL_POS_AUTHENTICATED, RPCID_CONTROL_AUTHENTICATED, 0, callbacks);
                    intern_rsock_initcallback (*prsock, RPC_CONTROL_POS_EVERY_ERROR, RPCID_CONTROL_EVERY_ERROR, 0, callbacks);
                    intern_rsock_initcallback (*prsock, RPC_CONTROL_POS_UNHAND_ERROR, RPCID_CONTROL_UNHAND_ERROR, 0, callbacks);
                    intern_rsock_initcallback (*prsock, RPC_CONTROL_POS_UNHAND_ID, RPCID_CONTROL_UNHAND_ID, 0, callbacks);
                    do {
                        i--;
                        intern_rsock_initcallback (*prsock, RPC_CONTROL_POS_COUNT + i, pIface->idparams[i].id, &pIface->idparams[i], callbacks);
                    } while (i > 0);
                } else {
                    fret = iErr_NoMemory;
                }
            } else {
                fret = iErr_NotFound;
            }
        }
    }
    assert (infoError (fret) || (*prsock != 0));
    assert (infoSuccess (fret) || (*prsock == 0));
    return fret;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void intern_rsock_initcallback (rpc_sockdata_t *rsock, uint32_t pos, uint32_t id, rpc_parser_idparams_t *idparams,
                                const rpc_idcallback_t *cbarray) {
    assert (rsock != 0);
    rsock->callbacks[pos].id       = id;
    rsock->callbacks[pos].idparams = idparams;
    assert (rsock->callbacks[pos].callback == 0);
    if (cbarray) {
        for (; cbarray->id != RPCID_CONTROL_ENDOFLIST; cbarray++) {
            if (cbarray->id == id) {
                rsock->callbacks[pos].callback = cbarray->callback;
                break;
            }
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t intern_add_rsock_2_csock (rpc_sockdata_t *rsock, intern_csock_t *pCSock) {
    assert (pCSock != 0);
    if (rsock) {
        uint32_t i = 0;
        if (pCSock->count_rsocks < RPC_MAX_IFACES_PER_SOCKET) {
            for (; i < RPC_MAX_IFACES_PER_SOCKET; i++) {
                if (pCSock->rsocks[i] == 0) {
                    pCSock->count_rsocks++;
                    pCSock->rsocks[i] = rsock;
                    rsock->recvid     = i;
                    rsock->master     = pCSock;
                    return i_Okay;
                }
            }
            assert (0);
        }
        assert (0);
        free (rsock);
    }
    return iErr_OutOfResource;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

static void intern_msginfo_timeout (unsigned long data) {
    rpc_callback_t    callback;
    intern_msginfo_t *pInfo = (intern_msginfo_t *)data;
    //printk (KERN_INFO "intern_msginfo_timeout(%p)\n", pInfo);
    assert (pInfo != 0);
    assert (pInfo->idcallback != 0);
    assert (pInfo->rsock != 0);
    lq_Remove (&pInfo->list);
    del_timer (&pInfo->timer);
    callback = intern_get_callback2use (pInfo->rsock, pInfo, iErr_Timeout);
    if (callback) {
        callback (pInfo->rsock, pInfo->idcallback->id, pInfo->handle, iErr_Timeout, 0);
    }
    free (pInfo);
}

intern_msginfo_t *intern_new_msginfo_send (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle) {
    intern_msginfo_t *pInfo = intern_new_msginfo (rsock, rsock->cur_msgnr++, id);
    if (pInfo) {
        assert (pInfo->idcallback != 0);
        if (pInfo->idcallback->timeout > 0) {
            init_timer (&pInfo->timer);
            pInfo->rsock          = rsock;
            pInfo->timer.function = intern_msginfo_timeout;
            pInfo->timer.expires  = jiffies + (pInfo->idcallback->timeout * HZ);
            pInfo->timer.data     = (unsigned long)pInfo;
            add_timer (&pInfo->timer);
            //printk (KERN_INFO "intern_new_msginfo_send(%x,%p,%p)\n", (uint32_t)pInfo->idcallback->timeout, rsock, pInfo);
        }
        pInfo->handle = handle;
        lq_AddLast (&rsock->sendmsglist, &pInfo->list);
    }
    return pInfo;
}

intern_msginfo_t *intern_new_msginfo (rpc_sockdata_t *rsock, uint32_t msgnr, uint32_t id) {
    uint32_t i = rsock->count_callbacks;
    while (i > RPC_CONTROL_POS_COUNT) {
        i--;
        if (rsock->callbacks[i].id == id) {
            intern_msginfo_t *pInfo = calloc (1, sizeof (intern_msginfo_t));
            if (pInfo) {
                pInfo->idcallback = &rsock->callbacks[i];
                pInfo->msgnr      = msgnr;
                return pInfo;
            }
            break;
        }
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

intern_msginfo_t *intern_get_msginfo (lq_List *pList, uint32_t msgnr) {
    intern_msginfo_t *pInfo = lq_First (pList);
    for (; pInfo != 0; pInfo = lq_Next (&pInfo->list)) {
        if (pInfo->msgnr == msgnr) {
            if (timer_pending (&pInfo->timer)) {
                del_timer (&pInfo->timer);
            }
            break;
        }
    }
    return pInfo;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void intern_callback_pos (rpc_sockdata_t *rsock, uint32_t pos, sinfo_t status, hunion_t handle) {
    assert (rsock != 0);
    if (pos < rsock->count_callbacks) {
        rpc_callback_t callback = rsock->callbacks[pos].callback;
        if (!callback) callback = rsock->callbacks[RPC_CONTROL_POS_UNHAND_ID].callback;
        if (callback) {
            callback (rsock, rsock->callbacks[pos].id, handle, status, 0);
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

rpc_callback_t intern_get_callback2use (rpc_sockdata_t *rsock, intern_msginfo_t *pInfo, sinfo_t status) {
    assert (rsock != 0);
    assert (pInfo != 0);
    assert (pInfo->idcallback != 0);
    if (infoError (status)) {
        if (!pInfo->idcallback->callback && rsock->callbacks[RPC_CONTROL_POS_UNHAND_ERROR].callback) {
            return rsock->callbacks[RPC_CONTROL_POS_UNHAND_ERROR].callback;
        }
        if (rsock->callbacks[RPC_CONTROL_POS_EVERY_ERROR].callback) {
            return rsock->callbacks[RPC_CONTROL_POS_EVERY_ERROR].callback;
        }
    }
    return (pInfo->idcallback->callback) ? pInfo->idcallback->callback : rsock->callbacks[RPC_CONTROL_POS_UNHAND_ID].callback;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void intern_handle_send_error (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, sinfo_t status) {
    rpc_callback_t callback = rsock->callbacks[RPC_CONTROL_POS_EVERY_ERROR].callback;
    //printk (KERN_INFO "intern_handle_send_error(%x,%x)\n", id, status);
    assert (infoError (status));
    if (!callback) {
        uint32_t i = rsock->count_callbacks;
        while (i > RPC_CONTROL_POS_COUNT) {
            i--;
            if (rsock->callbacks[i].id == id) {
                callback = rsock->callbacks[i].callback;
                break;
            }
        }
        if (!callback) {
            callback = rsock->callbacks[RPC_CONTROL_POS_UNHAND_ERROR].callback;
        }
    }
    if (callback) {
        callback (rsock, id, handle, status, 0);
    }
    // Eigentlich dürfen wir hier nie landen => Verbindung abbauen
    rpc_close (rsock);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void intern_rsock_closed (rpc_sockdata_t *rsock, sinfo_t status) {
    rpc_callback_t    callback;
    intern_msginfo_t *pInfo;
    intern_csock_t   *master;
    assert (rsock != 0);
    assert (rsock->master != 0);
    assert (rsock->recvid < RPC_MAX_IFACES_PER_SOCKET);
    assert (rsock->master->rsocks[rsock->recvid] == rsock);
    assert (rsock->master->count_rsocks > 0);
    master = rsock->master;
    if ((master->count_rsocks <= 2) && (master->state > RPC_STATE_CLOSEING)) {
        // rsocks[0] ist der Control-Kanal und darf hier nicht mitgezählt werden
        master->state = RPC_STATE_CLOSEING;
        csock_close (master->csock, 0);
        return;
    }
    rsock->master->rsocks[rsock->recvid] = 0;
    rsock->master->count_rsocks--;
    rsock->master = 0;
    while ((pInfo = (intern_msginfo_t *)lq_RemoveFirst (&rsock->sendmsglist)) != 0) {
        if (timer_pending (&pInfo->timer)) {
            del_timer (&pInfo->timer);
        }
        if (rsock->recvid > 0) {
            // Der interne Conntrol-Rsock brauch hier nichts benachrichtigen!
            assert (pInfo->idcallback != 0);
            callback = intern_get_callback2use (rsock, pInfo, iErr_Closed);
            if (callback) {
                callback (rsock, pInfo->idcallback->id, pInfo->handle, iErr_Closed, 0);
            }
        }
        free (pInfo);
    }
    intern_callback_pos (rsock, RPC_CONTROL_POS_CLOSE, status, HU_NULL);
    // TODO: Warnung das nicht alle Recvs beantwortet wurden
    while ((pInfo = (intern_msginfo_t *)lq_RemoveFirst (&rsock->recvmsglist)) != 0) {
        free (pInfo);
    }
    free (rsock);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void intern_send_cbuf (rpc_sockdata_t *rsock, intern_msginfo_t *pInfo, sinfo_t status, struct cbuf *cbuf, uint32_t direction) {
    struct csock    *csock  = rsock->master->csock;
    rpc_dataheader_t header = { 0, htobe32 (rsock->sendid), htobe32 (direction), htobe32 (pInfo->msgnr), htobe32 (status),
                                htobe32 (pInfo->idcallback->id) };
    assert (csock != 0);
    if (!csock) {
        return;
    }
    switch (direction) {
    case RPC_DIRECTION_REQ:
        if (!(pInfo->idcallback->idparams->d[RPC_DIRECTION_ACK].flags & RPC_PARAMSFLAG_VOID)) {
            // pInfo nicht löschen!
            goto senditnow;
        }
        // no break!
    default:
        lq_Remove (&pInfo->list);
        free (pInfo);

senditnow:
        if (cbuf) {
            unsigned size = cbuf_get_nbytes (cbuf) + sizeof (rpc_dataheader_t);
            header.len    = htobe32 (size);
            if (csock_set_writecbuf (csock, &header, sizeof (rpc_dataheader_t), cbuf, size) == 0) {
                //cbuf_close (cbuf);
                return;
            }
        } else {
            header.len = htobe32 (sizeof (rpc_dataheader_t));
            if (csock_write (csock, &header, sizeof (rpc_dataheader_t)) == sizeof (rpc_dataheader_t)) {
                return;
            }
        }
        break;
    case RPC_DIRECTION_INTERNAL_NOTHING:
        assert (cbuf == 0);
        lq_Remove (&pInfo->list);
        free (pInfo);
        return;
    case RPC_DIRECTION_INTERNAL_ERROR:
        // Fehlerbehandlung ist weiter unten
        break;
    }
    assert (0);
    if (cbuf) {
        cbuf_free (cbuf);
    }
    assert (rsock->master != 0);
    if (rsock->master->state > RPC_STATE_CLOSEING) {
        rsock->master->state = RPC_STATE_CLOSEING;
    }
    csock_close (csock, 0);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void kernel_csock_closed (struct csock *csock, void *callbackdata) {
    intern_csock_t *pCSock = (intern_csock_t *)callbackdata;
    uint32_t        i      = RPC_MAX_IFACES_PER_SOCKET;
    assert (pCSock != 0);
    //printk (KERN_INFO "Closed(%p,%x,%x)\n", pCSock, pCSock->state, pCSock->count_rsocks);
    pCSock->state = RPC_STATE_CLOSED;
    lq_Remove (&pCSock->list);
    do {
        i--;
        if (pCSock->rsocks[i]) {
            intern_rsock_closed (pCSock->rsocks[i], i_Okay);
        }
    } while (i > 0);
    DataStructFreePointer (&pCSock->recvdata);
    free (pCSock);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

int kernel_csock_accepted (struct csock *csock, void **pcallbackdata, datastruct_t **ppData) {
    intern_csock_t *pCSock = intern_new_csock (0);
    if (!pCSock) {
        return -1;
    }
    //printk (KERN_INFO "Accepted(%p,%x,%x)\n", pCSock, pCSock->state, pCSock->count_rsocks);
    pCSock->csock = csock;
    pCSock->state = RPC_STATE_CONNECTED;
    lq_AddLast (&g_intern_list_sock, &pCSock->list);
    *pcallbackdata = pCSock;
    *ppData        = &pCSock->recvdata;
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void kernel_csock_dataready (struct csock *csock, void *callbackdata) {
    sinfo_t           fret;
    rpc_callback_t    callback;
    rpc_sockdata_t   *rsock;
    intern_msginfo_t *pInfo;
    rpc_dataheader_t *pHeader;
    intern_csock_t   *pCSock = (intern_csock_t *)callbackdata;
    assert (pCSock != 0);
    assert (pCSock->recvdata.Pointer != 0);
    assert (pCSock->recvdata.BufLen >= pCSock->recvdata.MaxLen);
    assert (pCSock->recvdata.BufLen >= sizeof (rpc_dataheader_t));
    assert (pCSock->recvdata.MaxLen >= sizeof (rpc_dataheader_t));
    assert (pCSock->recvdata.MaxLen > pCSock->recvdata.Len);
    for (;;) {
        if (dsFreeLen (&pCSock->recvdata) > 0) {
            return;
        }
        pHeader = (rpc_dataheader_t *)pCSock->recvdata.Pointer;
        if (pCSock->recvdata.Len == sizeof (rpc_dataheader_t)) {
            pCSock->recvdata.MaxLen = be32toh (pHeader->len);
            assert (pCSock->recvdata.MaxLen >= sizeof (rpc_dataheader_t));
            if (pCSock->recvdata.MaxLen > sizeof (rpc_dataheader_t)) {
                if (  (pCSock->recvdata.MaxLen > pCSock->recvdata.BufLen)
                   && (infoError (DataStructResize (&pCSock->recvdata, pCSock->recvdata.MaxLen)))) {
                    break;
                }
                return;
            } else if (pCSock->recvdata.MaxLen < sizeof (rpc_dataheader_t)) {
                assert (0);
                break;
            }
        }

        //printk (KERN_INFO "Dataready(%x,%x,%x,%x,%x,%x)\n", pCSock->recvdata.MaxLen, be32toh (pHeader->channel),
        //        be32toh (pHeader->flags), be32toh (pHeader->msgnr), be32toh (pHeader->status), be32toh (pHeader->id));
        assert (be32toh (pHeader->channel) < RPC_MAX_IFACES_PER_SOCKET);
        pHeader->channel = be32toh (pHeader->channel);
        pHeader->flags   = be32toh (pHeader->flags);
        pHeader->msgnr   = be32toh (pHeader->msgnr);
        pHeader->id      = be32toh (pHeader->id);
        if (pHeader->channel >= RPC_MAX_IFACES_PER_SOCKET) {
            break;
        }
        rsock = pCSock->rsocks[pHeader->channel];
        assert (rsock != 0);
        if (rsock) {
            if (pHeader->flags & RPC_DIRECTION_ERR) {
                assert (0); // TODO!
                pCSock->recvdata.MaxLen = sizeof (rpc_dataheader_t);
                pCSock->recvdata.Len    = 0;
                return;
            } else if (pHeader->flags & RPC_DIRECTION_ACK) {
                fret  = be32toh (pHeader->status);
                pInfo = intern_get_msginfo (&rsock->sendmsglist, pHeader->msgnr);
                assert (pInfo != 0);
                if (!pInfo) {
                    rpc_dataheader_t header = { htobe32 (sizeof (rpc_dataheader_t)), htobe32 (rsock->sendid),
                                                htobe32 (RPC_DIRECTION_ACK | RPC_DIRECTION_ERR), htobe32 (pHeader->msgnr),
                                                htobe32 (iErr_NotFound),
                                                htobe32 (pHeader->id) };
                    if (csock_write (csock, &header, sizeof (rpc_dataheader_t)) != sizeof (rpc_dataheader_t)) {
                        break;
                    }
                    pCSock->recvdata.MaxLen = sizeof (rpc_dataheader_t);
                    pCSock->recvdata.Len    = 0;
                    return;
                }
                assert (pInfo->idcallback != 0);
                if (pInfo->idcallback->id != pHeader->id) {
                    // Äußerst Schwere Protokoll-Verletzung => Baue Verbindung ab!
                    // TODO? Vielleicht vorher noch eine Fehlermeldung schicken?
                    //printk (KERN_INFO "ERROR:Dataready-MsgNr for wrong RPCID(i=%x,e=%x)\n", pInfo->idcallback->id, pHeader->id);
                    assert (0);
                    break;
                }
                lq_Remove (&pInfo->list);
            } else {
                uint32_t test_type    = 0;
                uint32_t test_channel = 0;
                uint32_t options      = 0;
                fret = i_Okay;
                switch (pHeader->id & 0xF0000000) {
                case 0:
                    test_type    = RPC_RSOCK_CONTROL;
                    test_channel = 0;
                    break;
                case 0x10000000:
                    test_type    = RPC_RSOCK_SERVER;
                    test_channel = 1;
                    options      = rsock->options;
                    break;
                case 0x20000000:
                    test_type    = RPC_RSOCK_CLIENT;
                    test_channel = 1;
                    break;
                default:
                    assert (0);
                    break;
                }
                if ((rsock->type != test_type) || ((!pHeader->channel) == test_channel)) {
                    // Äußerst Schwere Protokoll-Verletzung => Baue Verbindung ab!
                    // TODO? Vielleicht vorher noch eine Fehlermeldung schicken?
                    //printk (KERN_INFO "ERROR:Dataready-RPCID for wrong direction(c=%x,i=%x,t=%x)\n", pHeader->channel, pHeader->id, rsock->type);
                    assert (0);
                    break;
                }
                pInfo = intern_new_msginfo (rsock, pHeader->msgnr, pHeader->id);
                assert (pInfo != 0);
                if (pInfo == 0) {
                    rpc_dataheader_t header = { htobe32 (sizeof (rpc_dataheader_t)), htobe32 (rsock->sendid),
                                                htobe32 (RPC_DIRECTION_ACK), htobe32 (pHeader->msgnr),
                                                htobe32 ((pInfo) ? iErr_AuthRequired : iErr_NoMemory),
                                                htobe32 (pHeader->id) };
                    if (pInfo) {
                        free (pInfo);
                        pInfo = 0;
                    }
                    if (csock_write (csock, &header, sizeof (rpc_dataheader_t)) != sizeof (rpc_dataheader_t)) {
                        break;
                    }
                    pCSock->recvdata.MaxLen = sizeof (rpc_dataheader_t);
                    pCSock->recvdata.Len    = 0;
                    return;
                }
                assert (pInfo != 0);
                pInfo->handle.ptr = pInfo;
                lq_AddLast (&rsock->recvmsglist, &pInfo->list);
            }
            assert (pInfo != 0);
            assert (pInfo->idcallback != 0);
            assert (pInfo->idcallback->idparams != 0);
            callback = intern_get_callback2use (rsock, pInfo, fret);
            if (callback) {
                pCSock->recvdata.Pos = sizeof (rpc_dataheader_t);
                if (infoError (fret)) {
                    fret = callback (rsock, pHeader->id, pInfo->handle, fret, 0);
                } else if (infoError (rpc_recv_parse (rsock, pInfo->idcallback->idparams, callback,
                                                      pHeader->flags & RPC_DIRECTION_ACK, pInfo->handle, &fret,
                                                      &pCSock->recvdata))) {
                    assert (infoError (fret));
                    if (  (pHeader->flags & RPC_DIRECTION_ACK)
                       || (  (pInfo->idcallback->idparams->d[RPC_DIRECTION_ACK].params != 0)
                          && (pInfo->idcallback->idparams->d[RPC_DIRECTION_ACK].params[0] == 'v'))) {
                        rpc_dataheader_t header = { htobe32 (sizeof (rpc_dataheader_t)), htobe32 (rsock->sendid),
                                                    htobe32 (pHeader->flags | RPC_DIRECTION_ERR), htobe32 (pHeader->msgnr),
                                                    htobe32 (fret),
                                                    htobe32 (pHeader->id) };
                        if (csock_write (csock, &header, sizeof (rpc_dataheader_t)) != sizeof (rpc_dataheader_t)) {
                            lq_Remove (&pInfo->list);
                            free (pInfo);
                            break;
                        }
                    }
                    assert (0);
                }
            } else {
                fret = iErr_FeatureUnavail;
            }
            if (pHeader->flags & RPC_DIRECTION_ACK) {
                free (pInfo);
            } else if (fret != i_Pending) {
                intern_send_cbuf (rsock, pInfo, fret, 0, (pInfo->idcallback->idparams->d[RPC_DIRECTION_ACK].flags & RPC_PARAMSFLAG_VOID) ?
                                  RPC_DIRECTION_INTERNAL_NOTHING : RPC_DIRECTION_ACK);
            }
        }
        pCSock->recvdata.MaxLen = sizeof (rpc_dataheader_t);
        pCSock->recvdata.Len    = 0;
        return;
    }
    // hier kommen wir nur im Fehlerfall hin!
    pCSock->recvdata.MaxLen = sizeof (rpc_dataheader_t);
    pCSock->recvdata.Len    = 0;
    if (pCSock->state > RPC_STATE_CLOSEING) {
        pCSock->state = RPC_STATE_CLOSEING;
    }
    csock_close (csock, 0);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t intern_callback_unhand_id (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, sinfo_t status, void *params) {
    assert (rsock != 0);
    //printk (KERN_INFO "intern_callback_unhand_id(%x,%x)\n", id, status);
    switch (id) {
    default:
        assert (0);
        break;
    case RPCID_CONTROL_REGISTER:
        if (infoSuccess (status)) {
            struct rpcparam_twodwordstring *regparams = (struct rpcparam_twodwordstring *)params;
            assert (handle.ptr != 0);
            assert (regparams != 0);
            if (regparams->dword1 != 0) {
                // REQ
                rpc_sockdata_t *new_rsock;
                sinfo_t         fret;
                assert (infoSuccess (status));
                assert (regparams->string != 0);
                fret = intern_new_rsock (&new_rsock, regparams->string, regparams->dword2, RPC_RSOCK_SERVER, 0);
                if (infoError (fret)) {
                    return fret;
                }
                assert (new_rsock->iface != 0);
                fret = intern_add_rsock_2_csock (new_rsock, rsock->master);
                if (infoError (fret)) {
                    return fret;
                }
                assert (regparams->dword1 > 0);
                assert (regparams->dword1 < RPC_MAX_IFACES_PER_SOCKET);
                new_rsock->sendid = regparams->dword1;
                // TODO: Fülle das Array der RPCIDs
                rpc_send_ack (rsock, handle, 0, new_rsock->recvid, new_rsock->options, 0, 0);
                // TODO: Timeout für Authentifizierung bei RPC_OPTION_AUTH_IFACE
                //       sowie Verzögerung des RPC_CONTROL_POS_CONNECTED bis zur Authentifizierung
                intern_callback_pos (new_rsock, RPC_CONTROL_POS_CONNECTED, i_Okay, HU_NULL);
                return i_Pending;
            }
            // Success-ACK
            assert (regparams->dword2 > 0);
            assert (regparams->dword2 < RPC_MAX_IFACES_PER_SOCKET);
            handle.rsock->sendid  = regparams->dword2;
            handle.rsock->options = ((struct rpcparam_threedwordarray *)params)->dword3;
            // TODO: Werte das Array der RPCIDs aus
            intern_callback_pos (handle.rsock, RPC_CONTROL_POS_CONNECTED, i_Okay, HU_NULL);
        } else {
            // Error-ACK
            intern_rsock_closed (handle.rsock, status);
        }
        break;
    case RPCID_CONTROL_RELEASE:
        assert (handle.ptr != 0);
        assert (infoSuccess (status));
        if (status == iErr_Timeout) {
            // REQ mit Timeout schief gegangen => Harter Fehler => Baue csock ab
            csock_close (rsock->master->csock, 0);
        } else if (infoSuccess (status) && (params != 0)) {
            // REQ
            uint32_t i = 1;
            struct rpcparam_dword *relparams = (struct rpcparam_dword *)params;
            assert (relparams != 0);
            assert (relparams->dword > 0);
            assert (relparams->dword < RPC_MAX_IFACES_PER_SOCKET);
            for (; i < RPC_MAX_IFACES_PER_SOCKET; i++) {
                if (rsock->master->rsocks[i] && (rsock->master->rsocks[i]->sendid == relparams->dword)) {
                    intern_rsock_closed (rsock->master->rsocks[i], i_Okay);
                    break;
                }
            }
        }
        // ACK wird ignoriert
        break;
    case RPCID_CONTROL_CLOSED:
        // Nothing to do!
        break;
    }
    return i_Okay;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
