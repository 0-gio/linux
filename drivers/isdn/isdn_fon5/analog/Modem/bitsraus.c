#include "modems.h"
#include "fdebug.h"

#include "rxdebug.h"


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void BitsRaus(MODEMS *ax,int wert) {
int mask;
int i;
mask = 1<<ax->nRxBits;

#ifdef _SOLO
fprintf(fpBIT," ");
#endif
       /*--------------------------------------- Daten raus -----*/
       for(i=0;i<ax->nRxBits;i++)	       /*----- bits ausgeben -----*/
	   {
	   wert = wert << 1 ;
#ifdef _SOLO
if(wert&mask) fprintf(fpBIT,"1");
else	   fprintf(fpBIT,"0");
#endif
	   switch(ax->outBits)
	       {
	       case -1:  if( (wert & mask) == 0) ax->outBits=0;    /*----- Startbit -----*/
			 ax->outByte = 0;
			 break;
	       case 0:	 if( wert & mask ) ax->outByte += 1;
			 ax->outBits++; break;
	       case 1:	 if( wert & mask ) ax->outByte += 2;
			 ax->outBits++; break;
	       case 2:	 if(wert & mask) ax->outByte += 4;
			 ax->outBits++; break;
	       case 3:	 if(wert & mask) ax->outByte += 8;
			 ax->outBits++; break;
	       case 4:	 if(wert & mask) ax->outByte += 16;
			 ax->outBits++; break;
	       case 5:	 if(wert & mask) ax->outByte += 32;
			 ax->outBits++; break;
	       case 6:	 if(wert & mask) ax->outByte += 64;
			 if(ax->DataBits == 7) {
			    ax->outBits++;
			    if(!ax->Parity) ax->outBits++;
			    }
			 ax->outBits++; break;
	       case 7:	 if(wert & mask) ax->outByte += 128;
			 if(!ax->Parity) ax->outBits++;
			 ax->outBits++; break;
	       case 8:	 ax->outBits++;   /*----- check parity ??? !!! -----*/
			 break;
	       case 9:
			MODEMrxDataENQ1( ax,  ax->outByte );
			if(wert & mask) {
			    ax->outBits=-1;
			    }
			 else {
			    ax->outBits = 0;
			    ax->outByte = 0;
			    }
			 break;
	       default:  if(wert & mask)  ax->outBits=-1; /*----- warte auf stopbit nach framing error -----*/
			 break;
	       }
	 }
}
