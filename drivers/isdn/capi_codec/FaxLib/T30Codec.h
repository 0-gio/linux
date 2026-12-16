/*================================================================================*\
\*================================================================================*/
#ifndef T30CODEC_H
#define	T30CODEC_H

unsigned int 	T30_Rcv_RxFunc	( void *handle, unsigned char *inoutbuf, unsigned int inlen, unsigned int *param);
unsigned int 	T30_Rcv_TxFunk	( void *handle, unsigned char **inoutbuf, unsigned int *inoutlen, unsigned int *param);
void		 	T30_Init	( void );
void		 	T30_Release( void );
void			*T30_Rcv_Open	(struct _capicodec_openparam *param);
int				T30_Rcv_Close	( void *handle, unsigned int param );
unsigned int	T30_Rcv_NCPI	( void *handle );


unsigned int 	T30_Caller_RxFunc( void *handle, unsigned char *inoutbuf, unsigned int inlen, unsigned int *param);
unsigned int 	T30_Caller_TxFunc( void *handle, unsigned char **inoutbuf, unsigned int *inoutlen, unsigned int *param);
void			*T30_Caller_Open	(struct _capicodec_openparam *param);
int 			T30_Caller_Close	( void *handle, unsigned int param );
#endif
