
// Header is for internal RPC use only! Don't include elsewhere!

#include "kernsock.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#define RPC_DIRECTION_REQ               0
#define RPC_DIRECTION_ACK               1
#define RPC_DIRECTION_ERR               2
#define RPC_DIRECTION_INTERNAL_NOTHING  3
#define RPC_DIRECTION_INTERNAL_ERROR    4

#define RPC_PARAMSFLAG_VOID             1

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#pragma pack(1)

typedef struct {
    uint32_t len;
    uint32_t channel;
    uint32_t flags;
    uint32_t msgnr;
    sinfo_t  status;
    uint32_t id;
    uint8_t  data[0];
} rpc_dataheader_t;

#pragma pack()
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

typedef struct {
    uint32_t id;
    uint32_t options;
    struct {
        uint32_t    flags;
        uint32_t    structlen;
        const char *params;
    } d[2];
} rpc_parser_idparams_t;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t     rpc_recv_parse        (rpc_sockdata_t *rsock, rpc_parser_idparams_t *idparams, rpc_callback_t callback,
                                   uint32_t direction, hunion_t handle, sinfo_t *pstatus, datastruct_t *in_data);

uint32_t    rpc_send_parse_varg   (rpc_parser_idparams_t *idparams, uint32_t direction, struct cbuf **pcbuf, va_list args);

uint32_t    rpc_send_parse_struct (rpc_parser_idparams_t *idparams, uint32_t direction, struct cbuf **pcbuf, void *paramstruct);

void        rpc_init_idparams     (rpc_parser_idparams_t *parser, const rpc_idparams_t *api);


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
