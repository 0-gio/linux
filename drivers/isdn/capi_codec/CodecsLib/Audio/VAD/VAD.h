#ifndef VAD_INCLUDED
#define VAD_INCLUDED

#ifdef _MSC_VER
#if _MSC_VER > 1000
#pragma once
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

struct SVAD;

struct SVAD *VAD_new( unsigned initThresh );
void VAD_delete(struct SVAD *pThis);

/* Check if the samples in pData contain voice (return 0) or silence (return !0). */
int VAD_Decide(struct SVAD *pThis, const __int16 * pData, size_t nSamplesIn);

/* Get the CNG packet payload for the last packet that was checked as silence. */
unsigned char VAD_GetCNG(struct SVAD *pThis);

#ifdef __cplusplus
}
#endif

#endif /* VAD_INCLUDED */
