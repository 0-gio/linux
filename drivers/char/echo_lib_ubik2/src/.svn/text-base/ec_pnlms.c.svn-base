/*! --------------------------------------------------------------------*\
 * \file:   ec_pnlms.h
 * \author: mbrueggenwirth
 *
 *
 * \brief Echo Canceller: integer Version des PNLMS Algorithmus
 *
 * Created on 20. Juli 2010, 15:39
 \*---------------------------------------------------------------------*/

#include <stdint.h>
#include "ec_pnlms.h"

#define MIN_WEIGHTS 5
#define MAX_WEIGHTS 100
/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
int16_t PNLMS_Filter(PNLMS * p,int16_t tx)
{
    int i;
    int64_t erg;
    erg = 0;
    for(i=PNLMS_TAPS-1;i>=1;i--)
    {
        p->TDL[i] = p->TDL[i-1];  // schieben
        erg +=  ((int64_t)p->Koeffs[i]*(int64_t)p->TDL[i]);
    }
    p->TDL[0] = tx;
    erg +=  (p->Koeffs[0]*p->TDL[0]);

    return (int16_t) ((erg + (1<<19))>>20);
}

/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
void PNLMS_Adapt(PNLMS * p,int16_t err)
{
static int Cnt=0;
    int i;
    int32_t Mue = 5;
    int32_t gn[PNLMS_TAPS];

    int64_t SigmaX = 0;
    int32_t linf   = 0;
    int32_t Delta  = 1;
//    int32_t rho    = 300;
    int64_t MueEff ;
    int32_t min_gn;

    int64_t gden=0;
Cnt++;
    for(i=0;i<PNLMS_TAPS;i++)
    {

        if(p->Koeffs[i] < 0) gn[i] = -p->Koeffs[i]; else gn[i] = p->Koeffs[i];
        if(linf < gn[i]) linf = gn[i];
        SigmaX += p->TDL[i]* p->TDL[i];
        gden += gn[i];
    }
    SigmaX /= PNLMS_TAPS;
    if(linf<Delta) linf=Delta;
    min_gn = linf/80;
    MueEff = 0x7ffffffff/SigmaX;
    for(i=0;i<PNLMS_TAPS;i++)
    {
        int32_t weight;
        if(gn[i] < min_gn) gn[i] = min_gn;
        weight=(gn[i]*512)/(gden+1);
        weight = (weight*MueEff)/1024;
        if(weight < MIN_WEIGHTS) weight = MIN_WEIGHTS;
        if(weight > MAX_WEIGHTS) weight = MAX_WEIGHTS;
 //p->Koeffs[i] += Mue*err*p->TDL[i];
  //if(Cnt==80000) printf("i=%d linf=%d gn(i)=%d  weight=%d Sigmax=%d \n",i,linf,gn[i],weight,MueEff);
        p->Koeffs[i] += (((((int64_t)(weight * err)) * (int64_t)p->TDL[i]) + (1<<19))>>20);
    }
 
}

/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
void PNLMS_Init(PNLMS * p)
{
   memset (p,0,sizeof(PNLMS));
}

/*--------------------------------------------------------------------*\
\*--------------------------------------------------------------------*/
void PNLMS_Reset(PNLMS * p)
{
   memset (p,0,sizeof(PNLMS));
}

