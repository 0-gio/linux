#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/jiffies.h>
#include <linux/pcmlink_ul.h>

#include "ulpcmlink.h"
#include "kernsock.h"

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

struct nla_session {
    rpc_sockdata_t     *rsock;
    void               *hslot;
    uint32_t            type;
    uint32_t            recvlen;
    lq_List             queue_send;
    lq_List             queue_ack;
    lq_List             queue_pool;
    lq_List             queue_recv;
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
    struct work_struct  workitem;
#else
    struct delayed_work workitem;
#endif
};

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

#if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
static void PCMLinkSendQueuedData (void *pRef) {
    struct nla_session *pSession = (struct nla_session *)pRef;
#else
static void PCMLinkSendQueuedData (struct work_struct *workptr) {
    struct nla_session *pSession = container_of(workptr, struct nla_session, workitem.work);
#endif
    datastruct_t       *pData;
    assert (pSession != 0);
    assert (pSession->rsock != 0);
    while ((pData = (datastruct_t *)lq_RemoveFirst (&pSession->queue_ack)) != 0) {
        rpc_send_ack (pSession->rsock, pData->Handle);
        DataStructFree (&pData);
    }
    while ((pData = (datastruct_t *)lq_RemoveFirst (&pSession->queue_recv)) != 0) {
        rpc_send_req (pSession->rsock, RPCID_PCMLINK_RECV, HU_NULL, pData->Len, pData->Pointer);
        pData->Len = 0;
        lq_AddLast (&pSession->queue_pool, &pData->ListItem);
    }
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

static void PCMLinkSlotCallback (void *ref, short slotentries, unsigned char *prxslottab[], unsigned char *ptxslottab[], size_t slotlen) {
    unsigned            signal   = 0;
    short               slot     = 0;
    size_t              pos      = 0;
    size_t              len      = 0;
    struct nla_session *pSession = (struct nla_session *)ref;
    datastruct_t       *pData    = lq_First (&pSession->queue_pool);
    assert (pSession != 0);
    // RX
    while (pData && (slot < slotentries)) {
        len = dsFreeLen (pData);
        if (len > slotlen - pos) {
            len = slotlen - pos;
            memcpy (dsLenPtr (pData), prxslottab[slot] + pos, len);
            pData->Len += len;
            pos = 0;
            slot++;
        } else {
            memcpy (dsLenPtr (pData), prxslottab[slot] + pos, len);
            pData->Len += len;
            lq_Remove (&pData->ListItem);
            lq_AddLast (&pSession->queue_recv, &pData->ListItem);
            pData  = lq_First (&pSession->queue_pool);
            signal = 1;
            pos   += len;
            if (pos >= slotlen) {
                pos = 0;
                slot++;
            }
        }
    }

    // TX
    pos   = 0;
    slot  = 0;
    pData = lq_First (&pSession->queue_send);
    while (slot < slotentries) {
        if (pData) {
            len = dsProcLen (pData);
            if (len > slotlen - pos) {
                len = slotlen - pos;
                memcpy (ptxslottab[slot] + pos, dsPosPtr (pData), len);
                pData->Pos += len;
                pos = 0;
                slot++;
            } else {
                memcpy (ptxslottab[slot] + pos, dsPosPtr (pData), len);
                lq_Remove (&pData->ListItem);
                lq_AddLast (&pSession->queue_ack, &pData->ListItem);
                pData  = lq_First (&pSession->queue_send);
                signal = 1;
                pos   += len;
                if (pos >= slotlen) {
                    pos = 0;
                    slot++;
                }
            }
        } else {
            //printk (KERN_INFO "##PL-ZERO!##(%x,%x,%x)\n", slot, slotlen, pos);
            memzero (ptxslottab[slot] + pos, slotlen - pos);
            pos = 0;
            slot++;
        }
    }
    //printk (KERN_INFO "PL(%x,%x):\n%*B\n", slotentries, slotlen, slotlen, ptxslottab[0]);
    if (signal) {
        #if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
            schedule_work (&pSession->workitem);
        #else
            schedule_delayed_work (&pSession->workitem, 0);
        #endif
    }
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

static sinfo_t nlaStartHandler (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, sinfo_t status, void *params) {
    datastruct_t       *pData;
    struct nla_session *pSession = (struct nla_session *)rpc_get_user_handle (rsock).ptr;
    sinfo_t             fret     = i_Okay;
    assert (rsock != 0);
    assert (status == i_Okay);
    assert (params != 0);
    //printk (KERN_INFO "##->StartHandler(%p,%x,%x,%x)\n", pSession, ((struct rpcparam_threedwordarray *)params)->dword1,
    //        ((struct rpcparam_threedwordarray *)params)->dword2, ((struct rpcparam_threedwordarray *)params)->dword3);
    if (!pSession) {
        pSession = calloc (1, sizeof (struct nla_session));
        if (!pSession) {
            assert (0);
            return iErr_NoMemory;
        }
        rpc_user_handle (rsock)->ptr = pSession;
    }
    if (pSession->rsock != 0) {
        // Start wurde schonmal aufgerufen!
        assert (0);
        return iErr_StateInvalid;
    }
    #if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
        INIT_WORK (&pSession->workitem, PCMLinkSendQueuedData, pSession);
    #else
        INIT_DELAYED_WORK (&pSession->workitem, PCMLinkSendQueuedData);
    #endif
    pSession->rsock   = rsock;
    pSession->type    = ((struct rpcparam_threedwordarray *)params)->dword1;
    pSession->recvlen = ((struct rpcparam_threedwordarray *)params)->dword3;
    if (pSession->recvlen) {
        unsigned i = 10;
        for (; i > 0; i--) {
            pData = DataStructAlloc (pSession->recvlen);
            if (!pData) {
                fret = iErr_NoMemory;
                break;
            }
            lq_AddLast (&pSession->queue_pool, &pData->ListItem);
        }
    }
    if (infoSuccess (fret)) {
        pSession->hslot = pcmlink_ul_openslots ((void *)(((struct rpcparam_threedwordarray *)params)->dword2), pSession, PCMLinkSlotCallback,
                                                (pSession->type == PCMLINK_TYPE_AUDIO) ? 0 : 1);
        if (!pSession->hslot) {
            fret = iErr_ResourceUnavail;
        }
    }
    if (infoError (fret)) {
        while ((pData = (datastruct_t *)lq_RemoveFirst (&pSession->queue_send)) != 0) {
            rpc_send_ack_err (rsock, iErr_ResourceUnavail, pData->Handle);
            DataStructFree (&pData);
        }
        while ((pData = (datastruct_t *)lq_RemoveFirst (&pSession->queue_pool)) != 0) {
            DataStructFree (&pData);
        }
        rpc_user_handle (rsock)->ptr = 0;
        free (pSession);
    }
    return fret;
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

static sinfo_t nlaSendHandler (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, sinfo_t status, void *params) {
    datastruct_t       *pData;
    struct nla_session *pSession = (struct nla_session *)rpc_get_user_handle (rsock).ptr;
    assert (rsock != 0);
    assert (status == i_Okay);
    assert (params != 0);
    //printk (KERN_INFO "##->SendHandler(%p,%p,%x)\n", pSession, ((struct rpcparam_array *)params)->array.ptr, ((struct rpcparam_array *)params)->array.count);
    if (!pSession) {
        pSession = calloc (1, sizeof (struct nla_session));
        if (!pSession) {
            return iErr_NoMemory;
        }
        rpc_user_handle (rsock)->ptr = pSession;
    }
    assert (((struct rpcparam_array *)params)->array.count > 0);
    pData = DataStructAlloc (((struct rpcparam_array *)params)->array.count);
    if (!pData) {
        return iErr_NoMemory;
    }
    pData->Handle = handle;
    pData->Len    = ((struct rpcparam_array *)params)->array.count;
    memcpy (pData->Pointer, ((struct rpcparam_array *)params)->array.ptr, pData->Len);
    lq_AddLast (&pSession->queue_send, &pData->ListItem);
    return i_Pending;
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

static sinfo_t nlaClosedHandler (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, sinfo_t status, void *params) {
    struct nla_session *pSession = (struct nla_session *)rpc_get_user_handle (rsock).ptr;
    //printk (KERN_INFO "##->ClosedHandler(%p)\n", pSession);
    if (pSession) {
        datastruct_t *pData;
        if (pSession->hslot) {
            pcmlink_ul_closeslots (pSession->hslot);
        }
        cancel_delayed_work (&pSession->workitem);
        while ((pData = (datastruct_t *)lq_RemoveFirst (&pSession->queue_send)) != 0) {
            DataStructFree (&pData);
        }
        while ((pData = (datastruct_t *)lq_RemoveFirst (&pSession->queue_ack)) != 0) {
            DataStructFree (&pData);
        }
        while ((pData = (datastruct_t *)lq_RemoveFirst (&pSession->queue_pool)) != 0) {
            DataStructFree (&pData);
        }
        while ((pData = (datastruct_t *)lq_RemoveFirst (&pSession->queue_recv)) != 0) {
            DataStructFree (&pData);
        }
        free (pSession);
    }
    return i_Okay;
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

static sinfo_t nlaErrorHandler (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, sinfo_t status, void *params) {
    assert (rsock != 0);
    assert (infoError (status));
    assert (params == 0);
    // TODO: Fehlerbehandlung verbessern
    rpc_close (rsock);
    return iErr_Unspecified;
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

static rpc_idcallback_t nlaudio_server_callbacks[] = {
    { RPCID_PCMLINK_START,       nlaStartHandler  },
    { RPCID_PCMLINK_SEND,        nlaSendHandler   },
    { RPCID_CONTROL_CLOSED,      nlaClosedHandler },
    { RPCID_CONTROL_EVERY_ERROR, nlaErrorHandler  },
    { RPCID_CONTROL_ENDOFLIST,   0                }
};

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

int __init nla_init(void) {
    printk (KERN_INFO "nla_init\n");
    if (  (infoError (rpc_addiface (&g_PCMLink_IfaceInfo, g_PCMLink_ParamsList, HU_NULL, nlaudio_server_callbacks)))
       || (infoError (rpc_general_init()))) {
        printk (KERN_INFO "nla_init-Failed\n");
        rpc_delifaces();
        return -EFAULT;
    }
    printk (KERN_INFO "nla_init-Success\n");
    return 0;
}

void __exit nla_exit(void) {
    //printk (KERN_INFO "nla_exit\n");
    rpc_general_deinit();
    rpc_delifaces();
    //printk (KERN_INFO "nla_exit-END\n");
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

module_init(nla_init);
module_exit(nla_exit);

MODULE_LICENSE("Proprietary");
MODULE_DESCRIPTION("AVM PCMLink Access Driver");
MODULE_AUTHOR("AVM GmbH, 2009");
