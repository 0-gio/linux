 /*-------------------------------------------------------------------------------------*\
    16 BIT linear (signed) ->  8 BIT PCM
     8 BIT PCM  -> 16 BIT linear (signed)
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * dest und src können identisch sein!
 * RetVal: BufferLen in Bytes
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_PCM16to8(unsigned char *dest, signed short *src, unsigned int BufferLen);

/*-------------------------------------------------------------------------------------------------------------------*\
 * dest dürfen nicht identisch sein, dest muss Elements * sizeof(short) Bytes gross sein
 * RetVal: BufferLen in Bytes
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_PCM8to16(signed short *dest, unsigned char *src, unsigned int BufferLen);

/*-------------------------------------------------------------------------------------------------------------------*\
 * srcdest muss so gross sein, das Elements * sizeof(short) reinpassen
 * RetVal: BufferLen in Bytes
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int Block_PCM8to16OneBuffer(unsigned char *srcdest, unsigned int BufferLen);


extern const signed short convpcm_8to16[256];
/*-------------------------------------------------------------------------------------------------------------------*\
 * convert PCM8 to linear PCM16 by a table lookup
\*-------------------------------------------------------------------------------------------------------------------*/
#ifdef WIN32
static __inline short PCM8toLinPCM16( unsigned int pcm8 ){
#else
#define PCM8toLinPCM16(pcm8) convpcm_8to16[pcm8]
#endif
