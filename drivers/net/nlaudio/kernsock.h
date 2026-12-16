#ifndef _KERNSOCK_H_
#define _KERNSOCK_H_

#include "datastruct.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#define RPC_CBUF_SIZE                   1024

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#define cbuf sk_buff_head

struct csock;
enum cbuf_type { cbuf_type_output = 0, cbuf_type_input };

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

extern sinfo_t rpc_general_init (void);
extern void    rpc_general_deinit (void);

extern int  kernel_csock_accepted  (struct csock *csock, void **pcallbackdata, datastruct_t **ppData);
extern void kernel_csock_closed    (struct csock *csock, void *callbackdata);
extern void kernel_csock_dataready (struct csock *csock, void *callbackdata);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

extern struct cbuf *cbuf_alloc(enum cbuf_type type, off_t pos, size_t default_size, size_t max_size);
extern int cbuf_bwrite(struct cbuf *cbp, unsigned char *buf, size_t size);
extern size_t cbuf_get_nbytes(struct cbuf *cbp);
extern void cbuf_free(struct cbuf *cbp);
extern void csock_close(struct csock *cp, int seconds);
extern int csock_write(struct csock *cp, void *buf, size_t size);
extern int csock_set_writecbuf(struct csock *cp, void *buf, size_t size, struct cbuf *cbp, unsigned len);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#endif
