

#include "d3n_facility.h"
#include "asn1.h"
#include "address.h"
#include "d3n_send.h"
#include "d3n_handler.h"
#include "d3n_fac_mwi.h"


#if defined(MWI_NT)

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned char *MWI_Indicate_Inv(BYTE  *TxBuffer,
                     int    InvokeID,
                     BYTE  *ControllingUserNumber,
                     _cword BasicService,
                     long   NumberOfMessages,
                     BYTE  *ControllingUserProvidedNumber,
                     BYTE  *GeneralizedTime,
                     _cword MessageReference,
                     _cword MessageStatus)
{
    BYTE                *p, *dummy;
    BYTE                *SequenceLen;
    int                 len;

    p = CodeInvokeComponentHeader(TxBuffer, InvokeID, D3N_FAC_MWI, MWI_OP_Indicate);
    /*----- Argument -----*/
    *(p++) = (ASN1_SEQUENCE | ASN1_CONSTRUCTED);  /*----- Sequence -----*/
    SequenceLen = p++;
    /* MWI ist EXPLICIT zu kodieren, deshalb doppelt verpacken */
    if ( (len = ADDR_ConvertFacilityPartyNumber(ControllingUserNumber, p + 2)) != 0 ) {
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 1);
        p[1] = (BYTE)len;
        p += len + 2;
    }
    if (BasicService != 0xffff) {
        len = ASN1_CodeInteger(p + 2, (unsigned long)BasicService, ASN1_ENUMERATED);
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 2);
        p[1] = (BYTE)len;
        p += len + 2;
    }
    if (NumberOfMessages != (long)0xffffffff) {
        len = ASN1_CodeInteger(p + 2, NumberOfMessages, ASN1_INTEGER);
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 3);
        p[1] = (BYTE)len;
        p += len + 2;
    }
    if ( (len = ADDR_ConvertFacilityPartyNumber(ControllingUserProvidedNumber, p + 2)) != 0 ) {
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 4);
        p[1] = (BYTE)len;
        p += len + 2;
    }
    if ((GeneralizedTime != 0) && (GeneralizedTime[0] != 0)) {
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 5);
        p[1] = (BYTE)(GeneralizedTime[0] + 2);
        /* ab  hier Kodierung der Generalized Time */
        p[2] = (BYTE)(ASN1_UNIVERSAL | 24);
        memcpy(&p[3], GeneralizedTime, GeneralizedTime[0] + 1);
        p += GeneralizedTime[0] + 4;
    }
    if ( ((MessageStatus & 0xffff)!= 0xffff)) {
        dummy = p;
        p[0] = (BYTE)(ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 6);
        /* Länge wird später eingetragen */
        p[2] = (BYTE)(ASN1_SEQUENCE | ASN1_CONSTRUCTED);
        /* Länge wird später eingetragen */
        p += 4;
        p += ASN1_CodeInteger(p, (unsigned long)(MessageReference & 0x0000ffffU), ASN1_INTEGER);
        p += ASN1_CodeInteger(p, (unsigned long)(MessageStatus & 0x0000ffffU), ASN1_ENUMERATED);
        dummy[3] = (BYTE)(p - dummy - 4);
        dummy[1] = (BYTE)(dummy[3] + 2);
    }
    /*----- Längenberechnungen -----*/
    *SequenceLen = (BYTE)(p - SequenceLen - 1);
    CodeComponentLength(TxBuffer, p);

#   if defined(DEBUG)
    CA_PRINTF("(send) Invoke Component   Invoke ID %d\n", InvokeID);
    CA_PRINTF("MWI Indicate\n");
    CA_PRINTF("BasicService %u\n", BasicService);
    CA_PRINTF("Number of Messages %ld (0x%08lx)\n", NumberOfMessages, NumberOfMessages);
    CA_PRINTF("Message Reference %d (0x%04x)\n", MessageReference, MessageReference);
    CA_PRINTF("Message Status %d (0x%04x)\n", MessageStatus, MessageStatus);
#   endif
    return p;
}


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned Send_MWI_Indicate_Inv(unsigned Controller, 
                                 BYTE  *ReceivingUserNumber,
                                 BYTE  *ControllingUserNumber,
                                 _cword BasicService,
                                 long   NumberOfMessages,
                                 BYTE  *ControllingUserProvidedNumber,
                                 BYTE  *GeneralizedTime,
                                 _cword MessageReference,
                                 _cword MessageStatus)
{
    D3N_MSGDATA *d3msgdata = alloc_d3msgdata();

    if (d3msgdata == 0) return 1;
    MWI_Indicate_Inv(d3msgdata->FAC,
                     D3N_NextInvokeID(),
                     ControllingUserNumber,
                     BasicService,
                     NumberOfMessages,
                     ControllingUserProvidedNumber,
                     GeneralizedTime,
                     MessageReference,
                     MessageStatus);

    Convert_FacilityPartyNumber_to_CalledPartyNumber(ReceivingUserNumber, d3msgdata->CALLED);
    Send_D3N_MSG_FACILITY(D3N_DUMMY_CALL_REFERENCE, EncodeBroadcastD2handle(Controller), d3msgdata);
    free_d3msgdata(d3msgdata);
    return 0;
}

#endif /* #if defined(MWI_NT) */
