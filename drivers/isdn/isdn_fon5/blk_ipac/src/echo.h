/*-------------------------------------------------------------------------------------*\

    $Id: echo.h 1.1 2005/02/28 13:45:09Z strevisany Exp $

    $Log: echo.h $
    Revision 1.1  2005/02/28 13:45:09Z  strevisany
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef _ECHO_H_
#define _ECHO_H_

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(ECHO_CANCEL)

void Echo_Init(void);

void Echo_RestartChannel(int Chan, int Reset, int Delay);
    /*--- Reset = 0, alte Koeffizienten weiter nehmen ---*/
    /*--- Reset = 1, standart Koeffizienten für typisches Delay ---*/

void Echo_DataFromAnalog(int Chan, unsigned char *Data, unsigned int Len);
    /*--- Chan := 0..3 ---*/
    /*--- Data := Pointer auf Len Byte Daten die das Echo enthalten, sollten(sonst kein EC) auch verändert werden ---*/

void Echo_DataToAnalog(int Chan, const unsigned char *Data, unsigned int Len);
    /*--- Chan := 0..3 ---*/
    /*--- Data := Pointer auf Len Byte Daten die das Echo erzeugen, dürfen NICHT verändert werden ---*/
#endif /*--- #if defined(ECHO_CANCEL) ---*/

#endif /*--- #ifndef _ECHO_H_ ---*/
