#ifndef YURIHDX_H
#define	YURIHDX_H

#ifdef ARM_CC
#define __stdcall
#endif
#include "transmit.h"


#define RD_ReservedForV34  (31*1024)

/*---------------------------------------------------------------------------*\
        halb duplex interface (faxerei)
\*---------------------------------------------------------------------------*/
typedef struct {
  int bKanal;
  int MilliSec;
  int Calling;      /* Initiatior der Verbindung */
  int ControlChannnelMaster;    /* Richtung des (high speed)Transfers, --> wg. polling --*/   
  int v34v8_Status;  
  
  /*  Statusvar control channel YURI interface---*/
  int CountConsecOnes;
  int CtrCleardownRequest;
  int ForceCtrDown ;
  int RxCtrActive;  
  struct	csff sff;
  unsigned char Reserved[RD_ReservedForV34];
#ifdef FDEBUG
  int QueueBalanceCnt;
#endif    
} YuriV34Descr,*YuriV34Chan;


void __stdcall    v34initHighSpeed (int bKanal,int mode);

#endif
