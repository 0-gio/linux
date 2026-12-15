#ifndef CODECWRAPPAR7_H_A1EF2DB1_7288_4FA0_B186_4863BC8F6CF2
#define CODECWRAPPAR7_H_A1EF2DB1_7288_4FA0_B186_4863BC8F6CF2

#ifdef __cplusplus
extern "C" {
#endif

SHLIB_LOCAL_SYMBOL struct SAudioEncoder * CodecWrapperAR7_CreateEncoder(enum e_Audio codec, int g726_via_rfc3551, int is_clearmode);
void SHLIB_LOCAL_SYMBOL CodecWrapperAR7_DeleteEncoder(struct SAudioEncoder *pCodec);
SHLIB_LOCAL_SYMBOL struct SAudioDecoder * CodecWrapperAR7_CreateDecoder(enum e_Audio codec, int codecg726_via_rfc3551, int is_clearmode);
void SHLIB_LOCAL_SYMBOL CodecWrapperAR7_DeleteDecoder(struct SAudioDecoder *pCodec);

#ifdef __cplusplus
}
#endif

#endif
