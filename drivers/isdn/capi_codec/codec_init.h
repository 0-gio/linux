/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __codec_init__
#define __codec_init__

/*--- Enladeschutz: mit jedem Open aufrufen:  ---*/
void capicodec_module_get(void);
/*--- Enladeschutz: mit jedem Close aufrufen:  ---*/
void capicodec_module_put(void);
#endif/*--- #ifndef __codec_init__ ---*/
