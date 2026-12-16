//#include <itpp/itbase.h>
//#include <itpp/itcomm.h>
//#include <itpp/itfixed.h>
//#include <itpp/itmex.h>
//#include <itpp/itoptim.h>
//#include <itpp/itprotocol.h>
//#include <itpp/itoptim.h>
//#include <itpp/itsignal.h>
//#include <itpp/itsrccode.h>
//#include <itpp/itstat.h>


#include <iomanip>
#include <iostream>
#include <fstream>

#include <stdio.h>

#include <math.h>
//#include "rxdtmf.h"


//using namespace itpp;
using namespace std;

#define pi 3.141528

short inbuf[32];
/*---------------------------------------------------------------------------*\
		    a-Law PCM Decoder - Coder
\*---------------------------------------------------------------------------*/

//#include "pcmcod.h"

static int	       revByte ( int val ) ;

/*=====================================================================*\

	A-LAW PCM Coder

	fuer ISDN BitOrder drehen und mit 0xaa XORen

\*=====================================================================*/

unsigned char	 PCMgen ( int iVal )

{

	int sign, seg, off;
/*---------------------------------------------------------------------*/
	if( iVal < 0 )
	{ sign = 0x80;
	  iVal = -iVal;
	} else sign = 0;
/*---------------------------------------------------------------------*/
	if( iVal >= 2048 )
	{ seg = 7; off = ( iVal >> 7 ) & 0x0f;
	} else if( iVal >= 1024 )
	{ seg = 6; off = ( iVal >> 6 ) & 0x0f;
	} else if( iVal >=  512 )
	{ seg = 5; off = ( iVal >> 5 ) & 0x0f;
	} else if( iVal >=  256 )
	{ seg = 4; off = ( iVal >> 4 ) & 0x0f;
	} else if( iVal >=  128 )
	{ seg = 3; off = ( iVal >> 3 ) & 0x0f;
	} else if( iVal >=   64 )
	{ seg = 2; off = ( iVal >> 2 ) & 0x0f;
	} else if( iVal >=  32 )
	{ seg = 1; off = ( iVal >> 1 ) & 0x0f;
	} else
	{ seg = 0; off = ( iVal >> 1 ) & 0x0f;
	}
	iVal = revByte ( sign | ( seg << 4 ) | off );
	return( ( unsigned char ) ( iVal ^ 0x0aa ));
}

/*=====================================================================*\

	A-LAW PCM Decoder

	fr ISDN BitOrder drehen und mit 0x55 XORen

\*=====================================================================*/

int	revPCM( int  val )
{
	int	sign, segm, offs;
	val  = revByte( val );
/*----- PSSSOOOO ------------------------------------------------------*/
	val ^= 0x55;
	sign = val & 0x80;
	segm = ( val >> 4 ) & 0x07;
	offs =	 val	    & 0x0f;
/*---------------------------------------------------------------------*/
	if( segm == 0 ) val = ( offs << 1 ) + 1;
	else		val = ( offs << segm ) + ( 33 << (segm - 1 ) );
	return( sign ? -val : val );
}

/*=====================================================================*\

\*=====================================================================*/

int	revByte( int val )
{
	int	i;
	char	ret;

	ret = 0;
	for( i = 0; i < 8; i++ )
	{ ret <<= 1;
	  if( val & 0x01 ) ret |= 0x01;
	  val >>= 1;
	}
	return( ( int )  ret );
}



/*----- reverse PCM Tabelle -------------------------------------------*/

long const revPCMtab[ 256 ] =
{
   688,   -688,     43,    -43,   2752,  -2752,    172,   -172,
   344,   -344,     11,    -11,   1376,  -1376,     86,    -86,
   944,   -944,     59,    -59,   3776,  -3776,    236,   -236,
   472,   -472,     27,    -27,   1888,  -1888,    118,   -118,
   560,   -560,     35,    -35,   2240,  -2240,    140,   -140,
   280,   -280,      3,     -3,   1120,  -1120,     70,    -70,
   816,   -816,     51,    -51,   3264,  -3264,    204,   -204,
   408,   -408,     19,    -19,   1632,  -1632,    102,   -102,
   752,   -752,     47,    -47,   3008,  -3008,    188,   -188,
   376,   -376,     15,    -15,   1504,  -1504,     94,    -94,
  1008,  -1008,     63,    -63,   4032,  -4032,    252,   -252,
   504,   -504,     31,    -31,   2016,  -2016,    126,   -126,
   624,   -624,     39,    -39,   2496,  -2496,    156,   -156,
   312,   -312,      7,     -7,   1248,  -1248,     78,    -78,
   880,   -880,     55,    -55,   3520,  -3520,    220,   -220,
   440,   -440,     23,    -23,   1760,  -1760,    110,   -110,
   656,   -656,     41,    -41,   2624,  -2624,    164,   -164,
   328,   -328,      9,     -9,   1312,  -1312,     82,    -82,
   912,   -912,     57,    -57,   3648,  -3648,    228,   -228,
   456,   -456,     25,    -25,   1824,  -1824,    114,   -114,
   528,   -528,     33,    -33,   2112,  -2112,    132,   -132,
   264,   -264,      1,     -1,   1056,  -1056,     66,    -66,
   784,   -784,     49,    -49,   3136,  -3136,    196,   -196,
   392,   -392,     17,    -17,   1568,  -1568,     98,    -98,
   720,   -720,     45,    -45,   2880,  -2880,    180,   -180,
   360,   -360,     13,    -13,   1440,  -1440,     90,    -90,
   976,   -976,     61,    -61,   3904,  -3904,    244,   -244,
   488,   -488,     29,    -29,   1952,  -1952,    122,   -122,
   592,   -592,     37,    -37,   2368,  -2368,    148,   -148,
   296,   -296,      5,     -5,   1184,  -1184,     74,    -74,
   848,   -848,     53,    -53,   3392,  -3392,    212,   -212,
   424,   -424,     21,    -21,   1696,  -1696,    106,   -106,
};
 
extern "C" {
#include "dtmf_decoder.h"
}

DTMF_DECODER work;

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void logit(std::iostream *pFile,DTMF_DECODER *p) 
{
//for(int i=0;i<16;i++)
int i = (p->BlockCnt -1)&15;

	(*pFile) << p->FL[i] << " "
		<< p->FH[i] << " "
		<< p->EL[i] << " "
		<< p->EH[i] << " "
		<< p->Energy << " "
		<< p->EL[i]+p->EH[i]<<" "
		<< p->DTMF_Energy << std::endl;
	i = (p->BlockCnt -2)&15;
	(*pFile) << p->FL[i] << " "
		<< p->FH[i] << " "
		<< p->EL[i] << " "
		<< p->EH[i] << " "
		<< p->Energy << " "
		<< p->EL[i]+p->EH[i]<<" "
		<< p->DTMF_Energy << std::endl;

	//for(int i=0;i<16;i++) cout << p->
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int main(int argc,char **argv)
{
//    logglobal.addSink("mb",std::cout,dslsdk::core::Log::L_DEBUG);
//    log_debug << "############## rxdtmf.exe ###########" << std::endl;
    
	//mario/orchidlr4620t_nmb_02217573701.pcm
	
//    FILE *fpIN = fopen("../../testdata/dtmf/telefon/ascom.cut","rb");
    FILE *fpIN=NULL;
	if(argc>=2) fpIN =  fopen((const char *)argv[1],"rb");
	else fpIN = fopen("ak.pcm","rb");
	if(fpIN==NULL) {cout << "No File!!!"<<endl; return 1;}

	std::fstream *pOut = new std::fstream;
	
	pOut->open("test_log.log",std::ios_base::out);
	if(pOut->bad()) {cout << "logfile could not be created\n"<<std::endl;}

	dtmf_decode_reset(&work);
        cout <<"Start"<<std::endl;
	
	if(fpIN==NULL) return 1;
	unsigned int Cnt=0,CntSamples=0;
	unsigned char in[32];
        int WavFile=1;
	int wert;
	double phi=0.;

	while(1) 
	{
		if(WavFile)
		{
			if(fread(&inbuf,2,32,fpIN) != 32) break;
#if 0		    
			for(int i= 0;i<32;i++) 
			{
				inbuf[i]>>=1;
				inbuf[i] += (short)(1000.*sin(phi));
				phi += 450./8000.*2.*pi;
				if(phi>2.*pi) phi -= 2.*pi;
			}
#endif	
		}
		else
		{
			if(fread(&in,1,32,fpIN) != 32) break;
			for(int i= 0;i<32;i++) 
			{
				inbuf[i]=4*revPCMtab[in[i]];
#if 0
				inbuf[i] = inbuf[i]/2 + (short)(1000.*sin(phi));
				phi += 450./8000.*2.*pi;
				if(phi>2.*pi) phi -= 2.*pi;
#endif	
			}
		}
		CntSamples+=32;
int ttt;
		wert=dtmf_decode_32_samples_8kHz(&work,inbuf,1,&ttt);
    
		//logit(pOut,&work);	

		if(wert > 0)
		{   Cnt++;
			//printf("OOO\n");
			//cout<<"["<<CntSamples<<"] ";
			cout <<"DTMF: "<<((unsigned char)wert)<<endl;
		}		
	}

	pOut->close();
	fclose(fpIN);	
//cout <<"Normal end "<<CntSamples<<" datapoints processed"<<std::endl;
	cout <<"Received: "<<Cnt<<" DTMFs\nNormal end "<<std::endl;
//getchar();

return 0;
};


