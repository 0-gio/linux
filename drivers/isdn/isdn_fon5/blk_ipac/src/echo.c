#include "echo.h"

#if defined(ECHO_CANCEL)

#include "ecdebug.h"

#include "echok.h"
#include "intecho.h"

void Echo_Init(void)
{
	EC_Init();
}

void Echo_RestartChannel(int Chan, int Reset, int Delay)
    /*--- Reset = 0, alte Koeffizienten weiter nehmen ---*/
    /*--- Reset = 1, standart Koeffizienten für typisches Delay ---*/
    /*--- Reset = 2, TODO: SvenT beim Aufruf nach XDU's ---*/
{
	EC_Reset(Chan,Reset,Delay);
}

void Echo_DataFromAnalog(int Chan, unsigned char *Data, unsigned int Len)
    /*--- Chan := 0..3 ---*/
    /*--- Data := Pointer auf Len Byte Daten die das Echo enthalten, sollten(sonst kein EC) auch verändert werden ---*/
{
//	DebugPrintf("Echo_DFromA(%d, %d)\n",Chan,Len);
	EC_RxFromAnalog( Chan, (tSample*)Data, 1, (tSample*)Data, 1, Len );
}

void Echo_DataToAnalog(int Chan, const unsigned char *Data, unsigned int Len)
    /*--- Chan := 0..3 ---*/
    /*--- Data := Pointer auf Len Byte Daten die das Echo erzeugen, dürfen NICHT verändert werden ---*/
{
//	DebugPrintf("Echo_DToA(%d, %d)\n",Chan,Len);
	EC_TxToAnalog(Chan,(tSample*)Data,1,Len);
}

#endif /*--- #if defined(ECHO_CANCEL) ---*/
