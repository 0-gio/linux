/*================================================================================*\
\*================================================================================*/
#ifndef CODECSMOD_H
#define	CODECSMOD_H



unsigned int Codecs_Decode	( void *handle, unsigned char **inoutbuf, unsigned int *inoutlen, unsigned int *outparam);
unsigned int Codecs_Encode ( void *handle, unsigned char *inoutbuf, unsigned int inlen, unsigned int *inparam);
unsigned int Codecs_Support( void );
void		 Codecs_Init	( void );
void		 Codecs_Release( void );
void        *Codecs_Open	(struct _capicodec_openparam *param);
int		     Codecs_Close	( void *handle, unsigned int param );
unsigned int Codecs_ActualCodec( void *handle );
void         Codecs_PostProcess(enum _capicodec_id codec_id, unsigned int param);
void         Codecs_Statistic(void *handle, struct _capicodec_statistic *pstat);
#endif // #ifndef CODECSMOD_H

