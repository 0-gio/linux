#ifndef _AUDIONL_H_
#define _AUDIONL_H_

#include "acsrpc.h"

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/

#define KERNEL_RPC_UNIX_PATH            "/var/rpc/kernel"

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/

#define PCMLINK_TYPE_AUDIO              0
#define PCMLINK_TYPE_TRANSPARENT        1

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/

#define RPCID_PCMLINK_START               rpc_id_2srv(0)
#define RPCID_PCMLINK_SEND                rpc_id_2srv(1)
#define RPCID_PCMLINK_RECV                rpc_id_2cln(1)

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
#ifdef RPC_INCLUDE_IFACE_EXTERN

extern const rpc_ifaceinfo_t g_PCMLink_IfaceInfo;
extern const rpc_idparams_t  g_PCMLink_ParamsList[];

#else
/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/

const rpc_ifaceinfo_t g_PCMLink_IfaceInfo = {
    "pcmlink", 1
};

/*----------------------------------------------------------------------------*\
    Hinweise:
        Sollen beim Start schon Daten geschickt werden müssen sie per Send
        vor dem Start übergeben werden. Die Send-Daten bleiben dann bis zu
        einem erfolgreichen Start eingequed.
\*----------------------------------------------------------------------------*/

const rpc_idparams_t g_PCMLink_ParamsList[] = {
    { RPCID_PCMLINK_START,     "444", 0 },  // Type, ChannelMask, RecvBufSize
    { RPCID_PCMLINK_SEND,      "B",   0 },
    { RPCID_PCMLINK_RECV,      "B",   0 },
    { RPCID_CONTROL_ENDOFLIST, 0,     0 }
};

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
#endif

#endif
