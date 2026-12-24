
#define EXPORT_MODULE
#include "acsrpc.h"
#undef EXPORT_MODULE

#include "parser.h"
//#include <utillib.h>
//#include <assert.h>

#if !defined (NO_DEBUGMSG) || !defined (NDEBUG)
extern int gDbg_Connections;
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#define RPC_CBUF_SIZE                   1024

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

static uint32_t intern_calc_structlen (const char *params, const char **pendparam);
static sinfo_t  intern_recv_parser    (const char *params, datastruct_t *in_data, datastruct_t *master, uint8_t *out);
static int      intern_send_parser    (const char **pparams, struct cbuf *cbuf, uint8_t **pdata, uint32_t *pcount);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

__inline__ int cbuf_value1 (struct cbuf *cbp, uint8_t val) {
    return (cbuf_bwrite (cbp, &val, 1) != 1);
}

__inline__ int cbuf_value2 (struct cbuf *cbp, uint16_t val) {
    return (cbuf_bwrite (cbp, (uint8_t *)&val, 2) != 2);
}

__inline__ int cbuf_value4 (struct cbuf *cbp, uint32_t val) {
    return (cbuf_bwrite (cbp, (uint8_t *)&val, 4) != 4);
}

int cbuf_string (struct cbuf *cbp, const char *str) {
    if (str && *str) {
        int size = strlen (str) + 1;
        return cbuf_value4 (cbp, htobe32 (size)) || (cbuf_bwrite (cbp, (uint8_t *)str, size) != size);
    }
    return cbuf_value4 (cbp, 0);
}

int cbuf_datastruct (struct cbuf *cbp, datastruct_t *data) {
    if (!data || (data->MaxLen == 0)) {
        return cbuf_value4 (cbp, 0);
    }
    return (  cbuf_value4 (cbp, htobe32 (data->Len))
           || cbuf_value4 (cbp, htobe32 (data->Pos))
           || (cbuf_bwrite (cbp, data->Pointer, data->MaxLen) != (int)data->MaxLen));
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t rpc_parse (rpc_sockdata_t *rsock, const char *param_string, datastruct_t *in_data, rpc_callback_t callback, uint32_t id,
                   hunion_t handle) {
    sinfo_t               status   = i_Okay;
    rpc_parser_idparams_t idparams = { id, 0, { { 0, 0, param_string }, { 0, 0, 0 } } };
    return rpc_recv_parse (rsock, &idparams, callback, 0, handle, &status, in_data);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t rpc_cbuf_parse (struct cbuf **out_cbuf, const char *param_string, void *params) {
    rpc_parser_idparams_t idp;
    idp.d[RPC_DIRECTION_REQ].params = param_string;
    return rpc_send_parse_struct (&idp, RPC_DIRECTION_REQ, out_cbuf, params);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t rpc_recv_parse (rpc_sockdata_t *rsock, rpc_parser_idparams_t *idparams, rpc_callback_t callback,
                        uint32_t direction, hunion_t handle, sinfo_t *pstatus, datastruct_t *in_data) {
    uint8_t      mbuffer[800];
    uint8_t     *buffer = mbuffer;
    sinfo_t      fret   = i_Okay;
    datastruct_t master = { { 0, 0, 0 }, mbuffer, 0, idparams->d[direction].structlen, sizeof (mbuffer), sizeof (mbuffer), { 0 }, 0 };

    //assert (idparams != 0);
    assert (callback != 0);
    assert (pstatus != 0);
    assert (infoSuccess (*pstatus));
    assert (direction <= RPC_DIRECTION_ACK);
    if (idparams->d[direction].params == 0) {
        *pstatus = callback (rsock, idparams->id, handle, *pstatus, 0);
        return i_Okay;
    }
    assert (*idparams->d[direction].params != 0);
    if (idparams->d[direction].params[0] == 'v') {
        assert (0);
        return iErr_DataInvalid;
    }
    if (idparams->d[direction].structlen > sizeof (mbuffer)) {
        master.Len            = 0;
        master.ListItem.pNext = (lq_Item *)DataStructAlloc (idparams->d[direction].structlen);
        if (!master.ListItem.pNext) {
            return iErr_NoMemory;
        }
        ((datastruct_t *)master.ListItem.pNext)->Len = idparams->d[direction].structlen;
        buffer           = ((datastruct_t *)master.ListItem.pNext)->Pointer;
        assert (buffer != 0);
    }
    fret = intern_recv_parser (idparams->d[direction].params, in_data, &master, buffer);
    *pstatus = (infoSuccess (fret)) ? callback (rsock, idparams->id, handle, *pstatus, buffer) : fret;

    // Freigeben des temporären Speichers - recht einfach da als datastruct_t-Kette aufgebaut
    while (master.ListItem.pNext) {
        in_data               = (datastruct_t *)master.ListItem.pNext;
        master.ListItem.pNext = in_data->ListItem.pNext;
        switch (in_data->Handle.u) {
        case 0: // normaler datastruct_t
            DataStructFree (&in_data);
            break;
        case 2: // Zeiger auf lq_List
            assert (in_data->Pointer != 0);
            lq_RemoveList ((lq_List *)in_data->Pointer);
            free (in_data);
            break;
        default: // Harter Fehler!!
            assert (0);
            return iErr_NoMemory;
        }
    }
    return i_Okay;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

uint32_t rpc_send_parse_varg (rpc_parser_idparams_t *idparams, uint32_t direction, struct cbuf **pcbuf, va_list args) {
    struct cbuf *cbuf;
    const char  *aparams;
    uint8_t     *adata;
    uint32_t     count;
    int          fret   = 0;
    const char  *params;
    assert (pcbuf != 0);
    assert (*pcbuf == 0);
    assert (idparams != 0);
    assert (direction <= RPC_DIRECTION_ACK);
    params = idparams->d[direction].params;
    if (params == 0) {
        return direction;
    }
    assert (*params != 0);
    if (params[0] == 'v') {
        assert (direction == RPC_DIRECTION_ACK);
        // nothing to do!
        return RPC_DIRECTION_INTERNAL_NOTHING;
    }
    cbuf = cbuf_alloc (cbuf_type_output, -1, RPC_CBUF_SIZE, 0);
    if (!cbuf) {
        assert (0);
        return RPC_DIRECTION_INTERNAL_ERROR;
    }
    *pcbuf = cbuf;

    for (; *params != 0; params++) {
        //printk (KERN_INFO "rpc_send_parse_varg(%s)\n", params);
        switch (*params) {
        case '1':
            fret += cbuf_value1 (cbuf, (uint8_t)va_arg (args, uint32_t));
            break;
        case '2':
            fret += cbuf_value2 (cbuf, htobe16 ((uint16_t)va_arg (args, uint32_t)));
            break;
        case '4':
            fret += cbuf_value4 (cbuf, htobe32 (va_arg (args, uint32_t)));
            break;
        case 's':
            fret += cbuf_string (cbuf, va_arg (args, char *));
            break;
        case 'd':
        case 'D': // bei vargs gibt es zwischen den beiden keinen Unterschied!
            fret += cbuf_datastruct (cbuf, va_arg (args, datastruct_t *));
            break;
        case 'B':
            count  = va_arg (args, uint32_t);
            adata  = va_arg (args, uint8_t *);
            fret  += cbuf_value4 (cbuf, htobe32 (count));
            if (count > 0) {
                fret += (cbuf_bwrite (cbuf, adata, count) != count);
            }
            break;
        case 'A':
            assert (params[1] == '{');
            count   = va_arg (args, uint32_t);
            adata   = va_arg (args, uint8_t *);
            fret   += cbuf_value4 (cbuf, htobe32 (count));
            aparams = params + 2;
            do {
                params = aparams; // wieder zurück initialisieren
                fret += intern_send_parser (&params, cbuf, &adata, &count);
            } while ((count > 0) && (fret == 0));
            break;
        case 'L': {
            lq_Item *pItem;
            lq_List *pList = va_arg (args, lq_List *);
            if (!pList || (lq_Count (pList) == 0)) {
                fret += cbuf_value4 (cbuf, 0);
            } else {
                count   = lq_Count (pList);
                fret   += cbuf_value4 (cbuf, htobe32 (count));
                pItem   = lq_First (pList);
                adata   = (pItem) ? (uint8_t *)(pItem + 1) : 0;
                aparams = params + 2;
                for (;;) {
                    fret += intern_send_parser (&params, cbuf, &adata, &count);
                    if ((count == 0) || (fret != 0)) {
                        break;
                    }
                    params = aparams; // wieder zurück initialisieren
                    pItem  = lq_Next (pItem);
                    assert (pItem != 0);
                    adata  = (uint8_t *)(pItem + 1);
                }
            }
            break;
        }
        case '{':   // Klammern werden hier von L und A gehandhabt
        case '}':
        case 'v':
        default:
            assert (0);
            break;
        }
    }
    //printk (KERN_INFO "rpc_send_parse_varg-END(%x)\n", fret);
    return (fret == 0) ? direction : RPC_DIRECTION_INTERNAL_ERROR;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

uint32_t rpc_send_parse_struct (rpc_parser_idparams_t *idparams, uint32_t direction, struct cbuf **pcbuf, void *paramstruct) {
    uint32_t     count = 1;
    uint8_t     *dummy = (uint8_t *)paramstruct;
    struct cbuf *cbuf;
    const char  *params;
    assert (pcbuf != 0);
    assert (*pcbuf == 0);
    assert (idparams != 0);
    assert (direction <= RPC_DIRECTION_ACK);
    assert (pcbuf != 0);
    assert (*pcbuf == 0);
    assert (idparams != 0);
    assert (direction <= RPC_DIRECTION_ACK);
    params = idparams->d[direction].params;
    if (params == 0) {
        assert (paramstruct == 0);
        return direction;
    }
    assert (*params != 0);
    if (params[0] == 'v') {
        assert (direction == RPC_DIRECTION_ACK);
        assert (paramstruct == 0);
        // nothing to do!
        return RPC_DIRECTION_INTERNAL_NOTHING;
    }
    assert (paramstruct != 0);
    cbuf = cbuf_alloc (cbuf_type_output, -1, RPC_CBUF_SIZE, 0);
    if (!cbuf) {
        assert (0);
        return RPC_DIRECTION_INTERNAL_ERROR;
    }
    *pcbuf = cbuf;
    return (intern_send_parser (&params, cbuf, &dummy, &count) == 0) ? direction : RPC_DIRECTION_INTERNAL_ERROR;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void rpc_init_idparams (rpc_parser_idparams_t *parser, const rpc_idparams_t *api) {
    const char *dummy;
    assert (parser != 0);
    assert (api != 0);

    parser->id = api->id;
    parser->d[RPC_DIRECTION_REQ].flags = 0;
    parser->d[RPC_DIRECTION_ACK].flags = 0;
    if (api->params_req && *api->params_req) {
        parser->d[RPC_DIRECTION_REQ].params    = api->params_req;
        parser->d[RPC_DIRECTION_REQ].structlen = intern_calc_structlen (api->params_req, &dummy);
    } else {
        parser->d[RPC_DIRECTION_REQ].params    = 0;
        parser->d[RPC_DIRECTION_REQ].structlen = 0;
    }
    if (api->params_ack && *api->params_ack) {
        parser->d[RPC_DIRECTION_ACK].params    = api->params_ack;
        parser->d[RPC_DIRECTION_ACK].structlen = intern_calc_structlen (api->params_ack, &dummy);
        if (*api->params_ack == 'v') {
            parser->d[RPC_DIRECTION_ACK].flags |= RPC_PARAMSFLAG_VOID;
        }
    } else {
        parser->d[RPC_DIRECTION_ACK].params    = 0;
        parser->d[RPC_DIRECTION_ACK].structlen = 0;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

uint32_t intern_calc_structlen (const char *params, const char **pendparam) {
    unsigned len       = 0;
    int      isdynamic = 0;
    assert (params != 0);
    assert (pendparam != 0);
    if (params) {
        assert (*params != 0);
        for (; *params != 0; params++) {
            switch (*params) {
            case '}':
                // nicht zugehöriges '}' => Es wurde ein SubStruct geparsed => Ende
                *pendparam = params;
                return len;
            case '{': {
                unsigned lcount = 1;
                // überspringe SubStruct
                for (;;) {
                    params++;
                    assert (*params != '0');
                    if (*params == '}') {
                        assert (lcount > 0);
                        lcount--;
                        if (lcount == 0) {
                            break;
                        }
                    } else if (*params == '{') {
                        lcount++;
                    } else if (*params == 0) {
                        assert (0);
                        *pendparam = params;
                        return len;
                    }
                }
                break;
            }
            case '1':
            case '2':
            case '4':
                len += *params - '0';
                break;
            case 's':
            case 'd':
                len      += sizeof (void *);
                isdynamic = 1;
                break;
            case 'D':
                len      += sizeof (datastruct_t);
                isdynamic = 1;
                break;
            case 'L':
                len      += sizeof (lq_List);
                isdynamic = 1;
                break;
            case 'A':
            case 'B':
                len      += sizeof (rpc_array_t);
                isdynamic = 1;
                break;
            }
        }
        *pendparam = params;
    }
    return len;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t intern_recv_parser (const char *params, datastruct_t *in_data, datastruct_t *master, uint8_t *out) {
    datastruct_t *pdata;
    uint32_t      i;
    uint32_t      len;
    uint8_t      *aout;
    uint8_t      *in;
    sinfo_t       fret = i_Okay;
    assert (params != 0);
    assert (*params != 0);
    assert (in_data != 0);
    assert (in_data->Pointer != 0);
    assert (in_data->Len > 0);
    assert (in_data->Pos < in_data->Len);
    assert (master != 0);
    assert (master->Pointer != 0);
    assert (master->Len > 0);
    assert (master->Len <= in_data->MaxLen);
    assert (out != 0);
    in = dsPosPtr (in_data);
    //printk (KERN_INFO "intern_recv_parser(%s,%x,%x,%x,%x)\n", params, in_data->Pos, in_data->Len, master->Len, master->MaxLen);
    for (; (*params != 0); params++) {
        if (in_data->Pos + 4 > in_data->Len) {
            switch (*params) {
            case '}':
                return i_Okay;
            case '1':
                if (in_data->Pos >= in_data->Len) {
                    return iErr_DataInvalid;
                }
                *out++ = *in++;
                in_data->Pos++;
                break;
            case '2':
                if (in_data->Pos + 2 <= in_data->Len) {
                    set16 (out, be16toh_p (in));
                    out             += 2;
                    in              += 2;
                    in_data->Pos    += 2;
                    break;
                }
                // no break!
            default:
                return iErr_DataInvalid;
            }
        } else {
            switch (*params) {
            case '1':
                *out++ = *in++;
                in_data->Pos++;
                break;
            case '2':
                set16 (out, be16toh_p (in));
                out             += 2;
                in              += 2;
                in_data->Pos    += 2;
                break;
            case '4':
                set32 (out, be32toh_p (in));
                out             += 4;
                in              += 4;
                in_data->Pos    += 4;
                break;
            case 's':
                len           = be32toh_p (in);
                in           += 4;
                in_data->Pos += 4;
                if (in_data->Pos + len > in_data->Len)  {
                    return iErr_DataInvalid;
                }
                if (len > 0) {
                    if (in[len - 1] != 0) {
                        // String ended nicht auf NULL
                        return iErr_DataInvalid;
                    }
                    *(const char **)out = (const char *)in;
                } else {
                    *(const char **)out = "";
                }
                out                += sizeof (void *);
                in                 += len;
                in_data->Pos       += len;
                break;
            case 'd':
                len           = be32toh_p (in);
                in           += 4;
                in_data->Pos += 4;
                if (in_data->Pos + len + 4 > in_data->Len) {
                    return iErr_DataInvalid;
                }
                if (sizeof (datastruct_t) <= master->MaxLen - master->Len) {
                    *(datastruct_t **)out = (datastruct_t *)dsLenPtr (master);
                    master->Len += sizeof (datastruct_t);
                } else {
                    pdata = DataStructAlloc (sizeof (datastruct_t));
                    if (!pdata) {
                        return iErr_NoMemory;
                    }
                    pdata->Len             = sizeof (datastruct_t);
                    pdata->ListItem.pNext  = master->ListItem.pNext;
                    master->ListItem.pNext = (lq_Item *)pdata;
                    *(datastruct_t **)out  = (datastruct_t *)pdata->Pointer;
                }
                (*(datastruct_t **)out)->Len            = len;
                (*(datastruct_t **)out)->MaxLen         = (*(datastruct_t **)out)->BufLen = len;
                (*(datastruct_t **)out)->Pos            = be32toh_p (in);
                (*(datastruct_t **)out)->ListItem.pNext = 0;
                (*(datastruct_t **)out)->Handle.u       = 0;
                (*(datastruct_t **)out)->Pointer        = in + 4;
                in                                     += len + 4;
                in_data->Pos                           += len + 4;
                out                                    += sizeof (void *);
                break;
            case 'D':
                len           = be32toh_p (in);
                in           += 4;
                in_data->Pos += 4;
                if (in_data->Pos + len + 4 > in_data->Len) {
                    return iErr_DataInvalid;
                }
                if (len) {
                    ((datastruct_t *)out)->MaxLen         = ((datastruct_t *)out)->BufLen = ((datastruct_t *)out)->Len = len;
                    ((datastruct_t *)out)->Pos            = be32toh_p (in);
                    ((datastruct_t *)out)->ListItem.pNext = 0;
                    ((datastruct_t *)out)->Handle.u       = 0;
                    ((datastruct_t *)out)->Pointer        = in + 4;
                    in                                   += len + 4;
                    in_data->Pos                         += len + 4;
                }
                out += sizeof (datastruct_t);
                break;
            case 'B':
                len                         = be32toh_p (in);
                in                         += 4;
                in_data->Pos               += 4;
                ((rpc_array_t *)out)->count = len;
                ((rpc_array_t *)out)->ptr   = (len == 0) ? 0 : in;
                out                        += sizeof (rpc_array_t);
                in                         += len;
                in_data->Pos               += len;
                break;
            case 'A':
                assert (params[1] == '{');
                ((rpc_array_t *)out)->count = be32toh_p (in);
                params                     += 2;
                in                         += 4;
                in_data->Pos               += 4;
                if (((rpc_array_t *)out)->count == 0) {
                    ((rpc_array_t *)out)->ptr = 0;
                    // Überspringe SubStructs
                    intern_calc_structlen (params, &params);
                } else {
                    const char *aparams = params;
                    len = intern_calc_structlen (params, &params);
                    assert (len > 0);
                    i   = len * ((rpc_array_t *)out)->count;
                    if (i <= master->MaxLen - master->Len) {
                        ((rpc_array_t *)out)->ptr = dsLenPtr (master);
                        master->Len += i;
                    } else {
                        pdata = DataStructAlloc (i);
                        if (!pdata) {
                            return iErr_NoMemory;
                        }
                        pdata->Len                = len;
                        pdata->ListItem.pNext     = master->ListItem.pNext;
                        master->ListItem.pNext    = (lq_Item *)pdata;
                        ((rpc_array_t *)out)->ptr = pdata->Pointer;
                    }
                    aout = ((rpc_array_t *)out)->ptr;
                    i    = ((rpc_array_t *)out)->count;
                    do {
                        fret = intern_recv_parser (aparams, in_data, master, aout);
                        if (infoError (fret)) {
                            return fret;
                        }
                        aout += len;
                        i--;
                    } while (i > 0);
                }
                out += sizeof (rpc_array_t);
                in   = dsPosPtr (in_data);
                break;
            case 'L':
                assert (params[1] == '{');
                i             = be32toh_p (in);
                params       += 2;
                in           += 4;
                in_data->Pos += 4;
                if (i > 0) {
                    lq_Item    *pItem;
                    const char *aparams = params;
                    len = intern_calc_structlen (params, &params);
                    assert (len > 0);

                    pdata = calloc (1, sizeof (datastruct_t));
                    if (!pdata) {
                        return iErr_NoMemory;
                    }
                    pdata->Pointer         = out;
                    pdata->Handle.u        = 2;
                    pdata->ListItem.pNext  = master->ListItem.pNext;
                    master->ListItem.pNext = (lq_Item *)pdata;

                    do {
                        pItem = calloc (1, sizeof (lq_List) + len);
                        if (!pItem) {
                            return iErr_NoMemory;
                        }
                        lq_AddLast (((lq_List *)out), pItem);
                        fret = intern_recv_parser (aparams, in_data, master, (uint8_t *)(pItem + 1));
                        if (infoError (fret)) {
                            return fret;
                        }
                        i--;
                    } while (i > 0);
                } else {
                    // Überspringe SubStructs
                    intern_calc_structlen (params, &params);
                }
                out += sizeof (lq_List);
                in   = dsPosPtr (in_data);
                break;
            case '}':   // Klammer zu => Struct zu Ende gehe in den übergeordneten intern_recv_parser-Aufruf
                        // TODO: Prüfen ob das auch stimmt
                return i_Okay;
            case '{':   // Klammern auf werden von L und A gehandhabt
            case 'v':
            default:
                assert (0);
                break;
            }
        }
    }
    return i_Okay;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

int intern_send_parser (const char **pparams, struct cbuf *cbuf, uint8_t **pdata, uint32_t *pcount) {
    const char  *aparams;
    uint8_t     *adata;
    uint32_t     count;
    int          fret = 0;
    assert (pparams != 0);
    assert (*pparams != 0);
    assert (**pparams != 0);
    assert (**pparams != 'v');
    assert (**pparams != '{');
    assert (**pparams != '}');
    assert (cbuf != 0);
    assert (pcount != 0);
    //printk (KERN_INFO "intern_send_parser(%s,%x)\n", *pparams, *pcount);
    if (*pcount == 0) {
        // Überspringe SubStructs
        intern_calc_structlen (*pparams, pparams);
        return fret;
    }
    assert (pdata != 0);
    assert (*pdata != 0);
    (*pcount)--;
    for (; **pparams != 0; (*pparams)++) {
        //printk (KERN_INFO "intern_send_parser1(%s)\n", *pparams);
        switch (**pparams) {
        case '1':
            fret   += cbuf_value1 (cbuf, **pdata);
            *pdata += sizeof (uint8_t);
            break;
        case '2':
            fret   += cbuf_value2 (cbuf, htobe16 (get16 (*pdata)));
            *pdata += sizeof (uint16_t);
            break;
        case '4':
            fret   += cbuf_value4 (cbuf, htobe32 (get32 (*pdata)));
            *pdata += sizeof (uint32_t);
            break;
        case 's':
            fret   += cbuf_string (cbuf, *(const char **)*pdata);
            *pdata += sizeof (void *);
            break;
        case 'd':
            fret   += cbuf_datastruct (cbuf, *(datastruct_t **)*pdata);
            *pdata += sizeof (void *);
        case 'D':
            fret   += cbuf_datastruct (cbuf, (datastruct_t *)*pdata);
            *pdata += sizeof (datastruct_t);
            break;
        case 'B':
            count  = ((rpc_array_t *)*pdata)->count;
            adata  = ((rpc_array_t *)*pdata)->ptr;
            fret  += cbuf_value4 (cbuf, htobe32 (count));
            if (count > 0) {
                fret += (cbuf_bwrite (cbuf, adata, count) != count);
            }
            break;
        case 'A':
            assert ((*pparams)[1] == '{');
            count     = ((rpc_array_t *)*pdata)->count;
            adata     = ((rpc_array_t *)*pdata)->ptr;
            *pdata   += sizeof (rpc_array_t);
            fret     += cbuf_value4 (cbuf, htobe32 (count));
            *pparams += 2;
            aparams   = *pparams;
            do {
                *pparams = aparams; // wieder zurück initialisieren
                fret += intern_send_parser (pparams, cbuf, &adata, &count);
            } while ((count > 0) && (fret == 0));
            break;
        case 'L': {
            lq_Item *pItem;
            lq_List *pList = (lq_List *)*pdata;
            if (!pList || (lq_Count (pList) == 0)) {
                fret += cbuf_value4 (cbuf, 0);
            } else {
                count     = lq_Count (pList);
                fret     += cbuf_value4 (cbuf, htobe32 (count));
                *pparams += 2;
                aparams   = *pparams;
                pItem     = lq_First (pList);
                adata     = (pItem) ? (uint8_t *)(pItem + 1) : 0;
                for (;;) {
                    fret += intern_send_parser (pparams, cbuf, &adata, &count);
                    if ((count == 0) || (fret != 0)) {
                        break;
                    }
                    *pparams = aparams; // wieder zurück initialisieren
                    pItem    = lq_Next (pItem);
                    assert (pItem != 0);
                    adata    = (uint8_t *)(pItem + 1);
                }
            }
            break;
        }
        case '}':   // Klammer zu => s. intern_recv_parser
            return fret;
        case '{':   // Klammern auf werden hier von L und A gehandhabt
        case 'v':
        default:
            assert (0);
            break;
        }
    }
    //printk (KERN_INFO "intern_send_parser-END(%x)\n", fret);
    return fret;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
