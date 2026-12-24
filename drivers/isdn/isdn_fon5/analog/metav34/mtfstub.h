/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: mtfstub.h                              */
/* Protocol: all                                */
/* Author: Andrew Dubovsky                      */
/* Comment: data flash debug service interface  */
/*                                              */
/************************************************/

#ifndef __MTFSTUB_H__
#define __MTFSTUB_H__

#ifdef MTF_ACTIVE

/*data flash procedure*/
#ifdef __cplusplus
extern "C" void mtOut(unsigned Type, void *Data, unsigned Size);
#else
extern     void mtOut(unsigned Type, void *Data, unsigned Size);
#endif

/*data flash channels assignment*/
#define   mtf_DataStart     0
#define   mtf_PassDataInp   (TxtChanNum<<4)+1
#define   mtf_PassDataOut   (TxtChanNum<<4)+2
#define   mtf_BaseDataInp   (TxtChanNum<<4)+3

#define		mtReset()             mtOut(mt_DataStart, 0, 0)

#else

#define		mtOut(x, y, z)
#define		mtReset()

#endif

#endif	/* __MTFSTUB_H__ */
