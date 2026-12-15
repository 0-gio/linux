/*-------------------------------------------------------------------------*\

 * $Id: mbuf.c 1.4 2004/04/27 12:38:27Z klinde Exp $

 * $Log: mbuf.c $
 * Revision 1.4  2004/04/27 12:38:27Z  klinde
 * Änderungen für Linux-Umgebung
 * Revision 1.3  2002/04/29 08:35:26Z  MPlein
 * -MP: MemSub_Malloc/MemSub_Free in MBuf-Modul fest verankert
 * Revision 1.2  2001/05/09 13:07:03Z  mplein
 * -MP: Überflüssige Parameter weg
 * Revision 1.1  2001/05/08 15:39:42Z  mplein
 * Initial revision

\*-------------------------------------------------------------------------*/

#include "basetype.h"
#if defined(PPPoEther)

#include "mbuf.h"
#include "pppoe.h"
#include "mem_sub.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
MBUF *MbufMalloc (int size)
{
    MBUF *dest;
    int len;

    if (size < 128)
            len = 128;
    else
            len = size;
    len += (MBUF_ADD_START+MBUF_ADD_END);

    dest = (MBUF *) MEM_SubAlloc(NULL, sizeof(MBUF)+len);
    if (! dest) {
            return (MBUF *)0;
    }
    memset (dest->mb_header, 0, sizeof(dest->mb_header));
    dest->mb_next   = (MBUF *)0;
    dest->mb_len    = size;
    dest->mb_rlen   = MBUF_CONST_START+len;
    dest->mb_rptr   = &dest->mb_buf[0];
    dest->mb_ptr    = &dest->mb_buf[MBUF_CONST_START+MBUF_ADD_START];
    return dest;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void MbufFree (MBUF *dest)
{
    dest->mb_rptr = (unsigned char *)0;
    MEM_SubFree(NULL, dest);
}

/*---------------------------------------------------------------------------*\
 * ReSize gibt IMMER das gleiche Paket zurueck ausser wenn eine Grenze
 * ueberschritten wird.
\*---------------------------------------------------------------------------*/
MBUF *MbufReSize (MBUF *p, int frontoff, int backoff)
{
    if((frontoff<0) || ((frontoff>0) && (p->mb_rptr <= &p->mb_ptr[-frontoff]))) {
        p->mb_ptr -= frontoff;
        p->mb_len += frontoff;
        frontoff = 0;
    }

    if((backoff <0) || ((backoff >0) && (&p->mb_rptr[p->mb_rlen] >= &p->mb_ptr[p->mb_len+backoff]))) {
        p->mb_len += backoff;
        backoff  = 0;
    }
    if((frontoff==0) && (backoff==0))
        return p;

    if(frontoff + backoff + p->mb_len <= p->mb_rlen) { /* Passt noch. */
        int t;
        unsigned char *s, *d;
        if(&p->mb_ptr[-frontoff] < p->mb_rptr) {
            s = &p->mb_ptr[p->mb_len -1];
            d = &p->mb_rptr[p->mb_rlen -1 -backoff]; /* Gleich ganz nach hinten */
            for(t = p->mb_len;t>0;t--) {
                *d = *s;
                d--;
                s--;
            }
            p->mb_len += frontoff + backoff;
            p->mb_ptr  = &p->mb_rptr[p->mb_rlen - p->mb_len];

        } else {
            s = p->mb_ptr;
            d = &p->mb_rptr[frontoff]; /* Gleich ganz nach vorn */
            for(t = p->mb_len;t>0;t--) {
                *d = *s;
                d++;
                s++;
            }
            p->mb_len += frontoff + backoff;
            p->mb_ptr  = p->mb_rptr;
        }
        return p;

    } else {
        MBUF *n;
        n = Mbuf_MALLOC(p->mb_len + frontoff + backoff);
        if(! n)
        {   Mbuf_FREE(p);
            return 0;
        }
        memcpy (&n->mb_ptr[frontoff], p->mb_ptr, p->mb_len);
        Mbuf_FREE(p);
        return n;
    }
}

/*---------------------------------------------------------------------------*\
 * ReAlloc gibt IMMER das gleiche Paket zurueck ausser wenn eine Grenze
 * ueberschritten wird.
\*---------------------------------------------------------------------------*/
MBUF *MbufReAlloc (MBUF *p, unsigned int size) {
    int t;
    unsigned char *s, *d;
    MBUF *n;

    if(&p->mb_ptr[size] <= &p->mb_rptr[p->mb_rlen]) {
        p->mb_len = size;
        return p;

    } else if(size <= p->mb_rlen) {
        t = size;
        if(size > p->mb_len)
            t = p->mb_len;
        s = p->mb_ptr;
        d = p->mb_rptr;
        for(;t;t--) {
            *d = *s;
            d++;
            s++;
        }
        p->mb_len = size;
        p->mb_ptr = p->mb_rptr;
        return p;
    }

    n = Mbuf_MALLOC(size);
    if(! n) {
        Mbuf_FREE(p);
        return 0;
    }
    memcpy (&n->mb_ptr[0], p->mb_ptr, p->mb_len);
    Mbuf_FREE(p);
    return n;
}

#else /* defined(PPPoEther) */
extern int MBuf_NurFuerDenCompiler;
int MBuf_NurFuerDenCompiler = 0;
#endif /* defined(PPPoEther) */
