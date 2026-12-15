/*---------------------------------------------------------------------------*\
   File:  rxfilter.c
	  Empf„ngerfilter fr 2400 Baud (Schrittakt)
	  12.8.96(mb):	   case 2,-13 fr 2-fachen baudclocktick
\*---------------------------------------------------------------------------*/

#ifdef MARTINSBLOEDEDEBUGUMGEBUNG
 #include "rxv29a.h"
#else
 #include "transmit.h"
#endif

#include "rxv29.h"
#include "rxfilter.h"

/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/
/*----------------------  nuer filterversuch !!!!!!! -----*/


#if 0
/*-----------------------------------------------------------------------------*\
		Rxfilter:  201 Koeffs	Fg=0.013000  typ 6
  nicht mehr „ndern!!!!!   (case -12 , 1 handeditiert)
\*-----------------------------------------------------------------------------*/
void rxflt(long l,RXV29 *Var) {
	switch(l) {
		case -13:  Var->RECQ =
				   Var->IQArray[32]  +	/* TP10 */
				   Var->IQArray[31]  +	/* TP22 */
			   -17 * Var->IQArray[30]  +  /* TP34 */
			   -54 * Var->IQArray[29]  +  /* TP46 */
			   -35 * Var->IQArray[28]  +  /* TP58 */
			   162 * Var->IQArray[27]  +  /* TP70 */
			   537 * Var->IQArray[26]  +  /* TP82 */
			   857 * Var->IQArray[25]  +  /* TP94 */
			   872 * Var->IQArray[24]  +  /* TP95 */
			   570 * Var->IQArray[23]  +  /* TP83 */
			   189 * Var->IQArray[22]  +  /* TP71 */
			   -26 * Var->IQArray[21]  +  /* TP59 */
			   -56 * Var->IQArray[20]  +  /* TP47 */
			   -20 * Var->IQArray[19]    /* TP35 */
				   ;
		Var->RECI =
				   Var->IQArray[15]  +	/* TP10 */
				   Var->IQArray[14]  +	/* TP22 */
			   -17 * Var->IQArray[13]  +  /* TP34 */
			   -54 * Var->IQArray[12]  +  /* TP46 */
			   -35 * Var->IQArray[11]  +  /* TP58 */
			   162 * Var->IQArray[10]  +  /* TP70 */
			   537 * Var->IQArray[9]  +  /* TP82 */
			   857 * Var->IQArray[8]  +  /* TP94 */
			   872 * Var->IQArray[7]  +  /* TP95 */
			   570 * Var->IQArray[6]  +  /* TP83 */
			   189 * Var->IQArray[5]  +  /* TP71 */
			   -26 * Var->IQArray[4]  +  /* TP59 */
			   -56 * Var->IQArray[3]  +  /* TP47 */
			   -20 * Var->IQArray[2]  +  /* TP35 */
				   Var->IQArray[0]   /* TP11 */
				   ; /* TP1499 */
		break;

		case -12:  Var->RECQ =
				   Var->IQArray[32]  +	/* TP11 */
			   -20 * Var->IQArray[30]  +  /* TP47 */
			   -56 * Var->IQArray[29]  +  /* TP59 */
			   -26 * Var->IQArray[28]  +  /* TP71 */
			   189 * Var->IQArray[27]  +  /* TP83 */
			   570 * Var->IQArray[26]  +  /* TP95 */
			   872 * Var->IQArray[25]  +  /* TP94 */
			   857 * Var->IQArray[24]  +  /* TP82 */
			   537 * Var->IQArray[23]  +  /* TP70 */
			   162 * Var->IQArray[22]  +  /* TP58 */
			   -35 * Var->IQArray[21]  +  /* TP46 */
			   -54 * Var->IQArray[20]  +  /* TP34 */
			   -17 * Var->IQArray[19]  +  /* TP22 */
				  Var->IQArray[17]    /* TP10 */
				   ;
		Var->RECI =
				   Var->IQArray[15]  +	/* TP11 */
			    -20 *Var->IQArray[13]  +  /* TP47 */
			    -56 *Var->IQArray[12]  +  /* TP59 */
			    -26 *Var->IQArray[11]  +  /* TP71 */
			    189 *Var->IQArray[10]  +  /* TP83 */
			    570 *Var->IQArray[9]  +  /* TP95 */
			    872 *Var->IQArray[8]  +  /* TP94 */
			    857 *Var->IQArray[7]  +  /* TP82 */
			    537 *Var->IQArray[6]  +  /* TP70 */
			    162 *Var->IQArray[5]  +  /* TP58 */
			    -35 *Var->IQArray[4]  +  /* TP46 */
			    -54 *Var->IQArray[3]  +  /* TP34 */
			    -17 *Var->IQArray[2]  +  /* TP22 */
				   Var->IQArray[0]   /* TP10 */
				   ; /* TP1499 */
		break;


		case -11:  Var->RECQ =
				   0  +  /* TP0 */
				   Var->IQArray[32]  +	/* TP12 */
				   0  +  /* TP24 */
			   -23 * Var->IQArray[30]  +  /* TP36 */
			   -58 * Var->IQArray[29]  +  /* TP48 */
			   -17 * Var->IQArray[28]  +  /* TP60 */
			   216 * Var->IQArray[27]  +  /* TP72 */
			   603 * Var->IQArray[26]  +  /* TP84 */
			   884 * Var->IQArray[25]  +  /* TP96 */
			   840 * Var->IQArray[24]  +  /* TP93 */
			   503 * Var->IQArray[23]  +  /* TP81 */
			   137 * Var->IQArray[22]  +  /* TP69 */
			   -42 * Var->IQArray[21]  +  /* TP57 */
			   -51 * Var->IQArray[20]  +  /* TP45 */
			   -14 * Var->IQArray[19]  +  /* TP33 */
				   Var->IQArray[18]  +	/* TP21 */
				   Var->IQArray[17] ;
		Var->RECI =
				   Var->IQArray[15]  +	/* TP12 */
			   -23 * Var->IQArray[13]  +  /* TP36 */
			   -58 * Var->IQArray[12]  +  /* TP48 */
			   -17 * Var->IQArray[11]  +  /* TP60 */
			   216 * Var->IQArray[10]  +  /* TP72 */
			   603 * Var->IQArray[9]  +  /* TP84 */
			   884 * Var->IQArray[8]  +  /* TP96 */
			   840 * Var->IQArray[7]  +  /* TP93 */
			   503 * Var->IQArray[6]  +  /* TP81 */
			   137 * Var->IQArray[5]  +  /* TP69 */
			   -42 * Var->IQArray[4]  +  /* TP57 */
			   -51 * Var->IQArray[3]  +  /* TP45 */
			   -14 * Var->IQArray[2]  +  /* TP33 */
				   Var->IQArray[1]  +  /* TP21 */
				   Var->IQArray[0] ; /* TP9 */
		break;
		case -10:  Var->RECQ =
				   Var->IQArray[32]  +	/* TP13 */
			-Var->IQArray[31]  +  /* TP25 */
			   -26 * Var->IQArray[30]  +  /* TP37 */
			   -59 * Var->IQArray[29]  +  /* TP49 */
			    -6 * Var->IQArray[28]  +  /* TP61 */
			   245 * Var->IQArray[27]  +  /* TP73 */
			   635 * Var->IQArray[26]  +  /* TP85 */
			   893 * Var->IQArray[25]  +  /* TP97 */
			   821 * Var->IQArray[24]  +  /* TP92 */
			   470 * Var->IQArray[23]  +  /* TP80 */
			   114 * Var->IQArray[22]  +  /* TP68 */
			   -47 * Var->IQArray[21]  +  /* TP56 */
			   -48 * Var->IQArray[20]  +  /* TP44 */
			   -12 * Var->IQArray[19]  +  /* TP32 */
				   Var->IQArray[18]  +	/* TP20 */
				   Var->IQArray[17] ;
		Var->RECI =
				   Var->IQArray[15]  +	/* TP13 */
			-Var->IQArray[14]  +  /* TP25 */
			   -26 * Var->IQArray[13]  +  /* TP37 */
			   -59 * Var->IQArray[12]  +  /* TP49 */
			    -6 * Var->IQArray[11]  +  /* TP61 */
			   245 * Var->IQArray[10]  +  /* TP73 */
			   635 * Var->IQArray[9]  +  /* TP85 */
			   893 * Var->IQArray[8]  +  /* TP97 */
			   821 * Var->IQArray[7]  +  /* TP92 */
			   470 * Var->IQArray[6]  +  /* TP80 */
			   114 * Var->IQArray[5]  +  /* TP68 */
			   -47 * Var->IQArray[4]  +  /* TP56 */
			   -48 * Var->IQArray[3]  +  /* TP44 */
			   -12 * Var->IQArray[2]  +  /* TP32 */
				   Var->IQArray[1]  +  /* TP20 */
				   Var->IQArray[0] ; /* TP8 */
		break;
		case -9:  Var->RECQ =
			     2 * Var->IQArray[32]  +  /* TP14 */
			    -2 * Var->IQArray[31]  +  /* TP26 */
			   -29 * Var->IQArray[30]  +  /* TP38 */
			   -60 * Var->IQArray[29]  +  /* TP50 */
			     6 * Var->IQArray[28]  +  /* TP62 */
			   275 * Var->IQArray[27]  +  /* TP74 */
			   665 * Var->IQArray[26]  +  /* TP86 */
			   900 * Var->IQArray[25]  +  /* TP98 */
			   799 * Var->IQArray[24]  +  /* TP91 */
			   436 * Var->IQArray[23]  +  /* TP79 */
			    92 * Var->IQArray[22]  +  /* TP67 */
			   -52 * Var->IQArray[21]  +  /* TP55 */
			   -45 * Var->IQArray[20]  +  /* TP43 */
			   -10 * Var->IQArray[19]  +  /* TP31 */
			     2 * Var->IQArray[18]  +  /* TP19 */
				   Var->IQArray[17] ;
		Var->RECI =
			     2 * Var->IQArray[15]  +  /* TP14 */
			    -2 * Var->IQArray[14]  +  /* TP26 */
			   -29 * Var->IQArray[13]  +  /* TP38 */
			   -60 * Var->IQArray[12]  +  /* TP50 */
			     6 * Var->IQArray[11]  +  /* TP62 */
			   275 * Var->IQArray[10]  +  /* TP74 */
			   665 * Var->IQArray[9]  +  /* TP86 */
			   900 * Var->IQArray[8]  +  /* TP98 */
			   799 * Var->IQArray[7]  +  /* TP91 */
			   436 * Var->IQArray[6]  +  /* TP79 */
			    92 * Var->IQArray[5]  +  /* TP67 */
			   -52 * Var->IQArray[4]  +  /* TP55 */
			   -45 * Var->IQArray[3]  +  /* TP43 */
			   -10 * Var->IQArray[2]  +  /* TP31 */
			     2 * Var->IQArray[1]  +  /* TP19 */
				   Var->IQArray[0] ; /* TP7 */
		break;
		case -8:  Var->RECQ =
			     2 * Var->IQArray[32]  +  /* TP15 */
			    -3 * Var->IQArray[31]  +  /* TP27 */
			   -32 * Var->IQArray[30]  +  /* TP39 */
			   -60 * Var->IQArray[29]  +  /* TP51 */
			    20 * Var->IQArray[28]  +  /* TP63 */
			   306 * Var->IQArray[27]  +  /* TP75 */
			   695 * Var->IQArray[26]  +  /* TP87 */
			   904 * Var->IQArray[25]  +  /* TP99 */
			   776 * Var->IQArray[24]  +  /* TP90 */
			   403 * Var->IQArray[23]  +  /* TP78 */
			    72 * Var->IQArray[22]  +  /* TP66 */
			   -55 * Var->IQArray[21]  +  /* TP54 */
			   -42 * Var->IQArray[20]  +  /* TP42 */
			    -8 * Var->IQArray[19]  +  /* TP30 */
			     2 * Var->IQArray[18]    /* TP18 */
				;
		Var->RECI =
			     2 * Var->IQArray[15]  +  /* TP15 */
			    -3 * Var->IQArray[14]  +  /* TP27 */
			   -32 * Var->IQArray[13]  +  /* TP39 */
			   -60 * Var->IQArray[12]  +  /* TP51 */
			    20 * Var->IQArray[11]  +  /* TP63 */
			   306 * Var->IQArray[10]  +  /* TP75 */
			   695 * Var->IQArray[9]  +  /* TP87 */
			   904 * Var->IQArray[8]  +  /* TP99 */
			   776 * Var->IQArray[7]  +  /* TP90 */
			   403 * Var->IQArray[6]  +  /* TP78 */
			    72 * Var->IQArray[5]  +  /* TP66 */
			   -55 * Var->IQArray[4]  +  /* TP54 */
			   -42 * Var->IQArray[3]  +  /* TP42 */
			    -8 * Var->IQArray[2]  +  /* TP30 */
			     2 * Var->IQArray[1]    /* TP18 */
				   ; /* TP6 */
		break;
		case -7:  Var->RECQ =
			     2 * Var->IQArray[32]  +  /* TP16 */
			    -4 * Var->IQArray[31]  +  /* TP28 */
			   -35 * Var->IQArray[30]  +  /* TP40 */
			   -59 * Var->IQArray[29]  +  /* TP52 */
			    36 * Var->IQArray[28]  +  /* TP64 */
			   337 * Var->IQArray[27]  +  /* TP76 */
			   724 * Var->IQArray[26]  +  /* TP88 */
			   904 * Var->IQArray[25]  +  /* TP100 */
			   751 * Var->IQArray[24]  +  /* TP89 */
			   370 * Var->IQArray[23]  +  /* TP77 */
			    53 * Var->IQArray[22]  +  /* TP65 */
			   -58 * Var->IQArray[21]  +  /* TP53 */
			   -39 * Var->IQArray[20]  +  /* TP41 */
			    -6 * Var->IQArray[19]  +  /* TP29 */
			     2 * Var->IQArray[18]  +  /* TP17 */
				   0 ;
		Var->RECI =
			     2 * Var->IQArray[15]  +  /* TP16 */
			    -4 * Var->IQArray[14]  +  /* TP28 */
			   -35 * Var->IQArray[13]  +  /* TP40 */
			   -59 * Var->IQArray[12]  +  /* TP52 */
			    36 * Var->IQArray[11]  +  /* TP64 */
			   337 * Var->IQArray[10]  +  /* TP76 */
			   724 * Var->IQArray[9]  +  /* TP88 */
			   904 * Var->IQArray[8]  +  /* TP100 */
			   751 * Var->IQArray[7]  +  /* TP89 */
			   370 * Var->IQArray[6]  +  /* TP77 */
			    53 * Var->IQArray[5]  +  /* TP65 */
			   -58 * Var->IQArray[4]  +  /* TP53 */
			   -39 * Var->IQArray[3]  +  /* TP41 */
			    -6 * Var->IQArray[2]  +  /* TP29 */
			     2 * Var->IQArray[1]  +  /* TP17 */
				  0 ; /* TP5 */
		break;
		case -6:  Var->RECQ =
			     2 * Var->IQArray[32]  +  /* TP17 */
			    -6 * Var->IQArray[31]  +  /* TP29 */
			   -39 * Var->IQArray[30]  +  /* TP41 */
			   -58 * Var->IQArray[29]  +  /* TP53 */
			    53 * Var->IQArray[28]  +  /* TP65 */
			   370 * Var->IQArray[27]  +  /* TP77 */
			   751 * Var->IQArray[26]  +  /* TP89 */
			   904 * Var->IQArray[25]  +  /* TP100 */
			   724 * Var->IQArray[24]  +  /* TP88 */
			   337 * Var->IQArray[23]  +  /* TP76 */
			    36 * Var->IQArray[22]  +  /* TP64 */
			   -59 * Var->IQArray[21]  +  /* TP52 */
			   -35 * Var->IQArray[20]  +  /* TP40 */
			    -4 * Var->IQArray[19]  +  /* TP28 */
			     2 * Var->IQArray[18]  +  /* TP16 */
				   0 ;
		Var->RECI =
			     2 * Var->IQArray[15]  +  /* TP17 */
			    -6 * Var->IQArray[14]  +  /* TP29 */
			   -39 * Var->IQArray[13]  +  /* TP41 */
			   -58 * Var->IQArray[12]  +  /* TP53 */
			    53 * Var->IQArray[11]  +  /* TP65 */
			   370 * Var->IQArray[10]  +  /* TP77 */
			   751 * Var->IQArray[9]  +  /* TP89 */
			   904 * Var->IQArray[8]  +  /* TP100 */
			   724 * Var->IQArray[7]  +  /* TP88 */
			   337 * Var->IQArray[6]  +  /* TP76 */
			    36 * Var->IQArray[5]  +  /* TP64 */
			   -59 * Var->IQArray[4]  +  /* TP52 */
			   -35 * Var->IQArray[3]  +  /* TP40 */
			    -4 * Var->IQArray[2]  +  /* TP28 */
			     2 * Var->IQArray[1]  +  /* TP16 */
				  0 ; /* TP4 */
		break;
		case -5:  Var->RECQ =
			     2 * Var->IQArray[32]  +  /* TP18 */
			    -8 * Var->IQArray[31]  +  /* TP30 */
			   -42 * Var->IQArray[30]  +  /* TP42 */
			   -55 * Var->IQArray[29]  +  /* TP54 */
			    72 * Var->IQArray[28]  +  /* TP66 */
			   403 * Var->IQArray[27]  +  /* TP78 */
			   776 * Var->IQArray[26]  +  /* TP90 */
			   904 * Var->IQArray[25]  +  /* TP99 */
			   695 * Var->IQArray[24]  +  /* TP87 */
			   306 * Var->IQArray[23]  +  /* TP75 */
			    20 * Var->IQArray[22]  +  /* TP63 */
			   -60 * Var->IQArray[21]  +  /* TP51 */
			   -32 * Var->IQArray[20]  +  /* TP39 */
			    -3 * Var->IQArray[19]  +  /* TP27 */
			     2 * Var->IQArray[18]    /* TP15 */
				   ;
		Var->RECI =
			     2 * Var->IQArray[15]  +  /* TP18 */
			    -8 * Var->IQArray[14]  +  /* TP30 */
			   -42 * Var->IQArray[13]  +  /* TP42 */
			   -55 * Var->IQArray[12]  +  /* TP54 */
			    72 * Var->IQArray[11]  +  /* TP66 */
			   403 * Var->IQArray[10]  +  /* TP78 */
			   776 * Var->IQArray[9]  +  /* TP90 */
			   904 * Var->IQArray[8]  +  /* TP99 */
			   695 * Var->IQArray[7]  +  /* TP87 */
			   306 * Var->IQArray[6]  +  /* TP75 */
			    20 * Var->IQArray[5]  +  /* TP63 */
			   -60 * Var->IQArray[4]  +  /* TP51 */
			   -32 * Var->IQArray[3]  +  /* TP39 */
			    -3 * Var->IQArray[2]  +  /* TP27 */
			     2 * Var->IQArray[1]    /* TP15 */
				   ; /* TP3 */
		break;
		case -4:  Var->RECQ =
				   Var->IQArray[33]  +	/* TP7 */
			     2 * Var->IQArray[32]  +  /* TP19 */
			   -10 * Var->IQArray[31]  +  /* TP31 */
			   -45 * Var->IQArray[30]  +  /* TP43 */
			   -52 * Var->IQArray[29]  +  /* TP55 */
			    92 * Var->IQArray[28]  +  /* TP67 */
			   436 * Var->IQArray[27]  +  /* TP79 */
			   799 * Var->IQArray[26]  +  /* TP91 */
			   900 * Var->IQArray[25]  +  /* TP98 */
			   665 * Var->IQArray[24]  +  /* TP86 */
			   275 * Var->IQArray[23]  +  /* TP74 */
			     6 * Var->IQArray[22]  +  /* TP62 */
			   -60 * Var->IQArray[21]  +  /* TP50 */
			   -29 * Var->IQArray[20]  +  /* TP38 */
			    -2 * Var->IQArray[19]  +  /* TP26 */
			     2 * Var->IQArray[18]    /* TP14 */
				    ;
		Var->RECI =
				   Var->IQArray[16]  +	/* TP7 */
			     2 * Var->IQArray[15]  +  /* TP19 */
			   -10 * Var->IQArray[14]  +  /* TP31 */
			   -45 * Var->IQArray[13]  +  /* TP43 */
			   -52 * Var->IQArray[12]  +  /* TP55 */
			    92 * Var->IQArray[11]  +  /* TP67 */
			   436 * Var->IQArray[10]  +  /* TP79 */
			   799 * Var->IQArray[9]  +  /* TP91 */
			   900 * Var->IQArray[8]  +  /* TP98 */
			   665 * Var->IQArray[7]  +  /* TP86 */
			   275 * Var->IQArray[6]  +  /* TP74 */
			     6 * Var->IQArray[5]  +  /* TP62 */
			   -60 * Var->IQArray[4]  +  /* TP50 */
			   -29 * Var->IQArray[3]  +  /* TP38 */
			    -2 * Var->IQArray[2]  +  /* TP26 */
			     2 * Var->IQArray[1]    /* TP14 */
				  ; /* TP2 */
		break;
		case -3:  Var->RECQ =
				   Var->IQArray[33]  +	/* TP8 */
				   Var->IQArray[32]  +	/* TP20 */
			   -12 * Var->IQArray[31]  +  /* TP32 */
			   -48 * Var->IQArray[30]  +  /* TP44 */
			   -47 * Var->IQArray[29]  +  /* TP56 */
			   114 * Var->IQArray[28]  +  /* TP68 */
			   470 * Var->IQArray[27]  +  /* TP80 */
			   821 * Var->IQArray[26]  +  /* TP92 */
			   893 * Var->IQArray[25]  +  /* TP97 */
			   635 * Var->IQArray[24]  +  /* TP85 */
			   245 * Var->IQArray[23]  +  /* TP73 */
			    -6 * Var->IQArray[22]  +  /* TP61 */
			   -59 * Var->IQArray[21]  +  /* TP49 */
			   -26 * Var->IQArray[20]  +  /* TP37 */
			-Var->IQArray[19]  +  /* TP25 */
				   Var->IQArray[18]    /* TP13 */
				    ;
		Var->RECI =
				   Var->IQArray[16]  +	/* TP8 */
				   Var->IQArray[15]  +	/* TP20 */
			   -12 * Var->IQArray[14]  +  /* TP32 */
			   -48 * Var->IQArray[13]  +  /* TP44 */
			   -47 * Var->IQArray[12]  +  /* TP56 */
			   114 * Var->IQArray[11]  +  /* TP68 */
			   470 * Var->IQArray[10]  +  /* TP80 */
			   821 * Var->IQArray[9]  +  /* TP92 */
			   893 * Var->IQArray[8]  +  /* TP97 */
			   635 * Var->IQArray[7]  +  /* TP85 */
			   245 * Var->IQArray[6]  +  /* TP73 */
			    -6 * Var->IQArray[5]  +  /* TP61 */
			   -59 * Var->IQArray[4]  +  /* TP49 */
			   -26 * Var->IQArray[3]  +  /* TP37 */
			-Var->IQArray[2]  +  /* TP25 */
				   Var->IQArray[1]    /* TP13 */
				   ; /* TP1 */
		break;
		case -2:  Var->RECQ =
				   Var->IQArray[33]  +	/* TP9 */
				   Var->IQArray[32]  +	/* TP21 */
			   -14 * Var->IQArray[31]  +  /* TP33 */
			   -51 * Var->IQArray[30]  +  /* TP45 */
			   -42 * Var->IQArray[29]  +  /* TP57 */
			   137 * Var->IQArray[28]  +  /* TP69 */
			   503 * Var->IQArray[27]  +  /* TP81 */
			   840 * Var->IQArray[26]  +  /* TP93 */
			   884 * Var->IQArray[25]  +  /* TP96 */
			   603 * Var->IQArray[24]  +  /* TP84 */
			   216 * Var->IQArray[23]  +  /* TP72 */
			   -17 * Var->IQArray[22]  +  /* TP60 */
			   -58 * Var->IQArray[21]  +  /* TP48 */
			   -23 * Var->IQArray[20]  +  /* TP36 */
				   Var->IQArray[18]    /* TP12 */
				    ;
		Var->RECI =
				   Var->IQArray[16]  +	/* TP9 */
				   Var->IQArray[15]  +	/* TP21 */
			   -14 * Var->IQArray[14]  +  /* TP33 */
			   -51 * Var->IQArray[13]  +  /* TP45 */
			   -42 * Var->IQArray[12]  +  /* TP57 */
			   137 * Var->IQArray[11]  +  /* TP69 */
			   503 * Var->IQArray[10]  +  /* TP81 */
			   840 * Var->IQArray[9]  +  /* TP93 */
			   884 * Var->IQArray[8]  +  /* TP96 */
			   603 * Var->IQArray[7]  +  /* TP84 */
			   216 * Var->IQArray[6]  +  /* TP72 */
			   -17 * Var->IQArray[5]  +  /* TP60 */
			   -58 * Var->IQArray[4]  +  /* TP48 */
			   -23 * Var->IQArray[3]  +  /* TP36 */
				   Var->IQArray[1]    /* TP12 */
				   ; /* TP0 */
		break;
		case -1:  Var->RECQ =
				   Var->IQArray[33]  +	/* TP10 */
				   Var->IQArray[32]  +	/* TP22 */
			   -17 * Var->IQArray[31]  +  /* TP34 */
			   -54 * Var->IQArray[30]  +  /* TP46 */
			   -35 * Var->IQArray[29]  +  /* TP58 */
			   162 * Var->IQArray[28]  +  /* TP70 */
			   537 * Var->IQArray[27]  +  /* TP82 */
			   857 * Var->IQArray[26]  +  /* TP94 */
			   872 * Var->IQArray[25]  +  /* TP95 */
			   570 * Var->IQArray[24]  +  /* TP83 */
			   189 * Var->IQArray[23]  +  /* TP71 */
			   -26 * Var->IQArray[22]  +  /* TP59 */
			   -56 * Var->IQArray[21]  +  /* TP47 */
			   -20 * Var->IQArray[20]    /* TP35 */
				   ;
		Var->RECI =
				   Var->IQArray[16]  +	/* TP10 */
				   Var->IQArray[15]  +	/* TP22 */
			   -17 * Var->IQArray[14]  +  /* TP34 */
			   -54 * Var->IQArray[13]  +  /* TP46 */
			   -35 * Var->IQArray[12]  +  /* TP58 */
			   162 * Var->IQArray[11]  +  /* TP70 */
			   537 * Var->IQArray[10]  +  /* TP82 */
			   857 * Var->IQArray[9]  +  /* TP94 */
			   872 * Var->IQArray[8]  +  /* TP95 */
			   570 * Var->IQArray[7]  +  /* TP83 */
			   189 * Var->IQArray[6]  +  /* TP71 */
			   -26 * Var->IQArray[5]  +  /* TP59 */
			   -56 * Var->IQArray[4]  +  /* TP47 */
			   -20 * Var->IQArray[3]  +  /* TP35 */
				   Var->IQArray[1]   /* TP11 */
				   ; /* TP1499 */
		break;
		case 0:  Var->RECQ =
				   Var->IQArray[33]  +	/* TP11 */
			   -20 * Var->IQArray[31]  +  /* TP35 */
			   -56 * Var->IQArray[30]  +  /* TP47 */
			   -26 * Var->IQArray[29]  +  /* TP59 */
			   189 * Var->IQArray[28]  +  /* TP71 */
			   570 * Var->IQArray[27]  +  /* TP83 */
			   872 * Var->IQArray[26]  +  /* TP95 */
			   857 * Var->IQArray[25]  +  /* TP94 */
			   537 * Var->IQArray[24]  +  /* TP82 */
			   162 * Var->IQArray[23]  +  /* TP70 */
			   -35 * Var->IQArray[22]  +  /* TP58 */
			   -54 * Var->IQArray[21]  +  /* TP46 */
			   -17 * Var->IQArray[20]  +  /* TP34 */
				   Var->IQArray[19]  +	/* TP22 */
				   Var->IQArray[18]    /* TP10 */
				    ;
		Var->RECI =
				   Var->IQArray[16]  +	/* TP11 */
			   -20 * Var->IQArray[14]  +  /* TP35 */
			   -56 * Var->IQArray[13]  +  /* TP47 */
			   -26 * Var->IQArray[12]  +  /* TP59 */
			   189 * Var->IQArray[11]  +  /* TP71 */
			   570 * Var->IQArray[10]  +  /* TP83 */
			   872 * Var->IQArray[9]  +  /* TP95 */
			   857 * Var->IQArray[8]  +  /* TP94 */
			   537 * Var->IQArray[7]  +  /* TP82 */
			   162 * Var->IQArray[6]  +  /* TP70 */
			   -35 * Var->IQArray[5]  +  /* TP58 */
			   -54 * Var->IQArray[4]  +  /* TP46 */
			   -17 * Var->IQArray[3]  +  /* TP34 */
				   Var->IQArray[2]  +  /* TP22 */
				   Var->IQArray[1]    /* TP10 */
				   ; /* TP1499 */

		break;
		/*----- handeditierte koeffs -----*/
		case 1:  Var->RECQ =
			  -23 *  Var->IQArray[31]  +
			  -58 *  Var->IQArray[30]  +  /* TP36 */
			  -17 *  Var->IQArray[29]  +  /* TP48 */
			  216 *  Var->IQArray[28]  +  /* TP60 */
			  603 *  Var->IQArray[27]  +  /* TP72 */
			  884 *  Var->IQArray[26]  +  /* TP84 */
			  840 *  Var->IQArray[25]  +  /* TP96 */
			  503 *  Var->IQArray[24]  +  /* TP93 */
			  137 *  Var->IQArray[23]  +  /* TP81 */
			  -42 *  Var->IQArray[22]  +  /* TP69 */
			  -51 *  Var->IQArray[21]  +  /* TP57 */
			  -14 *  Var->IQArray[20]  +  /* TP45 */
				 Var->IQArray[18]    /* TP21 */
				  ;
		Var->RECI =
			 -23	* Var->IQArray[14] +
			 -58	* Var->IQArray[13]  +  /* TP36 */
			 -17   * Var->IQArray[12]  +  /* TP48 */
			 216   * Var->IQArray[11]  +  /* TP60 */
			 603   * Var->IQArray[10]  +  /* TP72 */
			 884   * Var->IQArray[9]  +  /* TP84 */
			 840   * Var->IQArray[8]  +  /* TP96 */
			 503   * Var->IQArray[7]  +  /* TP93 */
			 137   * Var->IQArray[6]  +  /* TP81 */
			 -42   * Var->IQArray[5]  +  /* TP69 */
			 -51   * Var->IQArray[4]  +  /* TP57 */
			 -14   * Var->IQArray[3]  +  /* TP45 */
				Var->IQArray[1]
				  ; /* TP9 */
		break;

		case 2:  Var->RECQ =
				   Var->IQArray[33]  +	/* TP13 */
			-Var->IQArray[32]  +  /* TP25 */
			   -26 * Var->IQArray[31]  +  /* TP37 */
			   -59 * Var->IQArray[30]  +  /* TP49 */
			    -6 * Var->IQArray[29]  +  /* TP61 */
			   245 * Var->IQArray[28]  +  /* TP73 */
			   635 * Var->IQArray[27]  +  /* TP85 */
			   893 * Var->IQArray[26]  +  /* TP97 */
			   821 * Var->IQArray[25]  +  /* TP92 */
			   470 * Var->IQArray[24]  +  /* TP80 */
			   114 * Var->IQArray[23]  +  /* TP68 */
			   -47 * Var->IQArray[22]  +  /* TP56 */
			   -48 * Var->IQArray[21]  +  /* TP44 */
			   -12 * Var->IQArray[20]  +  /* TP32 */
				   Var->IQArray[19]  +	/* TP20 */
				   Var->IQArray[18] ;
		Var->RECI =
				   Var->IQArray[16]  +	/* TP13 */
			-Var->IQArray[15]  +  /* TP25 */
			   -26 * Var->IQArray[14]  +  /* TP37 */
			   -59 * Var->IQArray[13]  +  /* TP49 */
			    -6 * Var->IQArray[12]  +  /* TP61 */
			   245 * Var->IQArray[11]  +  /* TP73 */
			   635 * Var->IQArray[10]  +  /* TP85 */
			   893 * Var->IQArray[9]  +  /* TP97 */
			   821 * Var->IQArray[8]  +  /* TP92 */
			   470 * Var->IQArray[7]  +  /* TP80 */
			   114 * Var->IQArray[6]  +  /* TP68 */
			   -47 * Var->IQArray[5]  +  /* TP56 */
			   -48 * Var->IQArray[4]  +  /* TP44 */
			   -12 * Var->IQArray[3]  +  /* TP32 */
				   Var->IQArray[2]  +  /* TP20 */
				   Var->IQArray[1] ; /* TP8 */
		break;








	    default:
		break;
		}
}

#else

/*-----------------------------------------------------------------------------*\
                Rxfilter:  155 Koeffs   Fg=0.000000  typ 0
\*-----------------------------------------------------------------------------*/
void rxflt(long l,RXV29 *Var) {
	switch(l) {
        case -13:
		case -12:  Var->RECQ =
			    -3 * Var->IQArray[24]  +  /* TP11 */
			  -132 * Var->IQArray[23]  +  /* TP23 */
			  -115 * Var->IQArray[22]  +  /* TP35 */
			   164 * Var->IQArray[21]  +  /* TP47 */
			   602 * Var->IQArray[20]  +  /* TP59 */
			   933 * Var->IQArray[19]  +  /* TP71 */
			   947 * Var->IQArray[18]  +  /* TP72 */
			   638 * Var->IQArray[17]  +  /* TP60 */
			   198 * Var->IQArray[16]  +  /* TP48 */
			  -101 * Var->IQArray[15]  +  /* TP36 */
			  -139 * Var->IQArray[14]  +  /* TP24 */
			   -15 * Var->IQArray[13] ;  /* TP12 */
			    /*65 * Var->IQArray[13] ;*/
		Var->RECI =
			    -3 * Var->IQArray[11]  +  /* TP11 */
			  -132 * Var->IQArray[10]  +  /* TP23 */
			  -115 * Var->IQArray[9]  +  /* TP35 */
			   164 * Var->IQArray[8]  +  /* TP47 */
			   602 * Var->IQArray[7]  +  /* TP59 */
			   933 * Var->IQArray[6]  +  /* TP71 */
			   947 * Var->IQArray[5]  +  /* TP72 */
			   638 * Var->IQArray[4]  +  /* TP60 */
			   198 * Var->IQArray[3]  +  /* TP48 */
			  -101 * Var->IQArray[2]  +  /* TP36 */
			  -139 * Var->IQArray[1]  +  /* TP24 */
			   -15 * Var->IQArray[0] ;  /* TP12 */
			   /* 65 * Var->IQArray[0] ; *//* TP0 */
		break;
		

		case -11:  Var->RECQ =
			    65 * Var->IQArray[25]  +  /* TP0 */
			   -15 * Var->IQArray[24]  +  /* TP12 */
			  -139 * Var->IQArray[23]  +  /* TP24 */
			  -101 * Var->IQArray[22]  +  /* TP36 */
			   198 * Var->IQArray[21]  +  /* TP48 */
			   638 * Var->IQArray[20]  +  /* TP60 */
			   947 * Var->IQArray[19]  +  /* TP72 */
			   933 * Var->IQArray[18]  +  /* TP71 */
			   602 * Var->IQArray[17]  +  /* TP59 */
			   164 * Var->IQArray[16]  +  /* TP47 */
			  -115 * Var->IQArray[15]  +  /* TP35 */
			  -132 * Var->IQArray[14]  +  /* TP23 */
			    -3 * Var->IQArray[13] ;
		Var->RECI =
			    65 * Var->IQArray[12]  +  /* TP0 */
			   -15 * Var->IQArray[11]  +  /* TP12 */
			  -139 * Var->IQArray[10]  +  /* TP24 */
			  -101 * Var->IQArray[9]  +  /* TP36 */
			   198 * Var->IQArray[8]  +  /* TP48 */
			   638 * Var->IQArray[7]  +  /* TP60 */
			   947 * Var->IQArray[6]  +  /* TP72 */
			   933 * Var->IQArray[5]  +  /* TP71 */
			   602 * Var->IQArray[4]  +  /* TP59 */
			   164 * Var->IQArray[3]  +  /* TP47 */
			  -115 * Var->IQArray[2]  +  /* TP35 */
			  -132 * Var->IQArray[1]  +  /* TP23 */
			    -3 * Var->IQArray[0] ; /* TP11 */
		break;
		case -10:  Var->RECQ =
			    64 * Var->IQArray[25]  +  /* TP1 */
			   -26 * Var->IQArray[24]  +  /* TP13 */
			  -145 * Var->IQArray[23]  +  /* TP25 */
			   -86 * Var->IQArray[22]  +  /* TP37 */
			   232 * Var->IQArray[21]  +  /* TP49 */
			   673 * Var->IQArray[20]  +  /* TP61 */
			   959 * Var->IQArray[19]  +  /* TP73 */
			   916 * Var->IQArray[18]  +  /* TP70 */
			   566 * Var->IQArray[17]  +  /* TP58 */
			   132 * Var->IQArray[16]  +  /* TP46 */
			  -126 * Var->IQArray[15]  +  /* TP34 */
			  -124 * Var->IQArray[14]  +  /* TP22 */
			     6 * Var->IQArray[13] ;
		Var->RECI =
			    64 * Var->IQArray[12]  +  /* TP1 */
			   -26 * Var->IQArray[11]  +  /* TP13 */
			  -145 * Var->IQArray[10]  +  /* TP25 */
			   -86 * Var->IQArray[9]  +  /* TP37 */
			   232 * Var->IQArray[8]  +  /* TP49 */
			   673 * Var->IQArray[7]  +  /* TP61 */
			   959 * Var->IQArray[6]  +  /* TP73 */
			   916 * Var->IQArray[5]  +  /* TP70 */
			   566 * Var->IQArray[4]  +  /* TP58 */
			   132 * Var->IQArray[3]  +  /* TP46 */
			  -126 * Var->IQArray[2]  +  /* TP34 */
			  -124 * Var->IQArray[1]  +  /* TP22 */
			     6 * Var->IQArray[0] ; /* TP10 */
		break;
		case -9:  Var->RECQ =
			    62 * Var->IQArray[25]  +  /* TP2 */
			   -38 * Var->IQArray[24]  +  /* TP14 */
			  -149 * Var->IQArray[23]  +  /* TP26 */
			   -69 * Var->IQArray[22]  +  /* TP38 */
			   268 * Var->IQArray[21]  +  /* TP50 */
			   706 * Var->IQArray[20]  +  /* TP62 */
			   968 * Var->IQArray[19]  +  /* TP74 */
			   897 * Var->IQArray[18]  +  /* TP69 */
			   529 * Var->IQArray[17]  +  /* TP57 */
			   101 * Var->IQArray[16]  +  /* TP45 */
			  -135 * Var->IQArray[15]  +  /* TP33 */
			  -115 * Var->IQArray[14]  +  /* TP21 */
			    16 * Var->IQArray[13] ;
		Var->RECI =
			    62 * Var->IQArray[12]  +  /* TP2 */
			   -38 * Var->IQArray[11]  +  /* TP14 */
			  -149 * Var->IQArray[10]  +  /* TP26 */
			   -69 * Var->IQArray[9]  +  /* TP38 */
			   268 * Var->IQArray[8]  +  /* TP50 */
			   706 * Var->IQArray[7]  +  /* TP62 */
			   968 * Var->IQArray[6]  +  /* TP74 */
			   897 * Var->IQArray[5]  +  /* TP69 */
			   529 * Var->IQArray[4]  +  /* TP57 */
			   101 * Var->IQArray[3]  +  /* TP45 */
			  -135 * Var->IQArray[2]  +  /* TP33 */
			  -115 * Var->IQArray[1]  +  /* TP21 */
			    16 * Var->IQArray[0] ; /* TP9 */
		break;
		case -8:  Var->RECQ =
			    58 * Var->IQArray[25]  +  /* TP3 */
			   -49 * Var->IQArray[24]  +  /* TP15 */
			  -152 * Var->IQArray[23]  +  /* TP27 */
			   -50 * Var->IQArray[22]  +  /* TP39 */
			   304 * Var->IQArray[21]  +  /* TP51 */
			   739 * Var->IQArray[20]  +  /* TP63 */
			   975 * Var->IQArray[19]  +  /* TP75 */
			   875 * Var->IQArray[18]  +  /* TP68 */
			   492 * Var->IQArray[17]  +  /* TP56 */
			    71 * Var->IQArray[16]  +  /* TP44 */
			  -142 * Var->IQArray[15]  +  /* TP32 */
			  -105 * Var->IQArray[14]  +  /* TP20 */
			    25 * Var->IQArray[13] ;
		Var->RECI =
			    58 * Var->IQArray[12]  +  /* TP3 */
			   -49 * Var->IQArray[11]  +  /* TP15 */
			  -152 * Var->IQArray[10]  +  /* TP27 */
			   -50 * Var->IQArray[9]  +  /* TP39 */
			   304 * Var->IQArray[8]  +  /* TP51 */
			   739 * Var->IQArray[7]  +  /* TP63 */
			   975 * Var->IQArray[6]  +  /* TP75 */
			   875 * Var->IQArray[5]  +  /* TP68 */
			   492 * Var->IQArray[4]  +  /* TP56 */
			    71 * Var->IQArray[3]  +  /* TP44 */
			  -142 * Var->IQArray[2]  +  /* TP32 */
			  -105 * Var->IQArray[1]  +  /* TP20 */
			    25 * Var->IQArray[0] ; /* TP8 */
		break;
		case -7:  Var->RECQ =
			    54 * Var->IQArray[25]  +  /* TP4 */
			   -61 * Var->IQArray[24]  +  /* TP16 */
			  -153 * Var->IQArray[23]  +  /* TP28 */
			   -29 * Var->IQArray[22]  +  /* TP40 */
			   341 * Var->IQArray[21]  +  /* TP52 */
			   770 * Var->IQArray[20]  +  /* TP64 */
			   979 * Var->IQArray[19]  +  /* TP76 */
			   852 * Var->IQArray[18]  +  /* TP67 */
			   454 * Var->IQArray[17]  +  /* TP55 */
			    43 * Var->IQArray[16]  +  /* TP43 */
			  -148 * Var->IQArray[15]  +  /* TP31 */
			   -95 * Var->IQArray[14]  +  /* TP19 */
			    34 * Var->IQArray[13] ;
		Var->RECI =
			    54 * Var->IQArray[12]  +  /* TP4 */
			   -61 * Var->IQArray[11]  +  /* TP16 */
			  -153 * Var->IQArray[10]  +  /* TP28 */
			   -29 * Var->IQArray[9]  +  /* TP40 */
			   341 * Var->IQArray[8]  +  /* TP52 */
			   770 * Var->IQArray[7]  +  /* TP64 */
			   979 * Var->IQArray[6]  +  /* TP76 */
			   852 * Var->IQArray[5]  +  /* TP67 */
			   454 * Var->IQArray[4]  +  /* TP55 */
			    43 * Var->IQArray[3]  +  /* TP43 */
			  -148 * Var->IQArray[2]  +  /* TP31 */
			   -95 * Var->IQArray[1]  +  /* TP19 */
			    34 * Var->IQArray[0] ; /* TP7 */
		break;
		case -6:  Var->RECQ =
			    48 * Var->IQArray[25]  +  /* TP5 */
			   -73 * Var->IQArray[24]  +  /* TP17 */
			  -153 * Var->IQArray[23]  +  /* TP29 */
			    -6 * Var->IQArray[22]  +  /* TP41 */
			   378 * Var->IQArray[21]  +  /* TP53 */
			   799 * Var->IQArray[20]  +  /* TP65 */
			   980 * Var->IQArray[19]  +  /* TP77 */
			   826 * Var->IQArray[18]  +  /* TP66 */
			   416 * Var->IQArray[17]  +  /* TP54 */
			    17 * Var->IQArray[16]  +  /* TP42 */
			  -151 * Var->IQArray[15]  +  /* TP30 */
			   -84 * Var->IQArray[14]  +  /* TP18 */
			    41 * Var->IQArray[13] ;
		Var->RECI =
			    48 * Var->IQArray[12]  +  /* TP5 */
			   -73 * Var->IQArray[11]  +  /* TP17 */
			  -153 * Var->IQArray[10]  +  /* TP29 */
			    -6 * Var->IQArray[9]  +  /* TP41 */
			   378 * Var->IQArray[8]  +  /* TP53 */
			   799 * Var->IQArray[7]  +  /* TP65 */
			   980 * Var->IQArray[6]  +  /* TP77 */
			   826 * Var->IQArray[5]  +  /* TP66 */
			   416 * Var->IQArray[4]  +  /* TP54 */
			    17 * Var->IQArray[3]  +  /* TP42 */
			  -151 * Var->IQArray[2]  +  /* TP30 */
			   -84 * Var->IQArray[1]  +  /* TP18 */
			    41 * Var->IQArray[0] ; /* TP6 */
		break;
		case -5:  Var->RECQ =
			    41 * Var->IQArray[25]  +  /* TP6 */
			   -84 * Var->IQArray[24]  +  /* TP18 */
			  -151 * Var->IQArray[23]  +  /* TP30 */
			    17 * Var->IQArray[22]  +  /* TP42 */
			   416 * Var->IQArray[21]  +  /* TP54 */
			   826 * Var->IQArray[20]  +  /* TP66 */
			   980 * Var->IQArray[19]  +  /* TP77 */
			   799 * Var->IQArray[18]  +  /* TP65 */
			   378 * Var->IQArray[17]  +  /* TP53 */
			    -6 * Var->IQArray[16]  +  /* TP41 */
			  -153 * Var->IQArray[15]  +  /* TP29 */
			   -73 * Var->IQArray[14]  +  /* TP17 */
			    48 * Var->IQArray[13] ;
		Var->RECI =
			    41 * Var->IQArray[12]  +  /* TP6 */
			   -84 * Var->IQArray[11]  +  /* TP18 */
			  -151 * Var->IQArray[10]  +  /* TP30 */
			    17 * Var->IQArray[9]  +  /* TP42 */
			   416 * Var->IQArray[8]  +  /* TP54 */
			   826 * Var->IQArray[7]  +  /* TP66 */
			   980 * Var->IQArray[6]  +  /* TP77 */
			   799 * Var->IQArray[5]  +  /* TP65 */
			   378 * Var->IQArray[4]  +  /* TP53 */
			    -6 * Var->IQArray[3]  +  /* TP41 */
			  -153 * Var->IQArray[2]  +  /* TP29 */
			   -73 * Var->IQArray[1]  +  /* TP17 */
			    48 * Var->IQArray[0] ; /* TP5 */
		break;
		case -4:  Var->RECQ =
			    34 * Var->IQArray[25]  +  /* TP7 */
			   -95 * Var->IQArray[24]  +  /* TP19 */
			  -148 * Var->IQArray[23]  +  /* TP31 */
			    43 * Var->IQArray[22]  +  /* TP43 */
			   454 * Var->IQArray[21]  +  /* TP55 */
			   852 * Var->IQArray[20]  +  /* TP67 */
			   979 * Var->IQArray[19]  +  /* TP76 */
			   770 * Var->IQArray[18]  +  /* TP64 */
			   341 * Var->IQArray[17]  +  /* TP52 */
			   -29 * Var->IQArray[16]  +  /* TP40 */
			  -153 * Var->IQArray[15]  +  /* TP28 */
			   -61 * Var->IQArray[14]  +  /* TP16 */
			    54 * Var->IQArray[13] ;
		Var->RECI =
			    34 * Var->IQArray[12]  +  /* TP7 */
			   -95 * Var->IQArray[11]  +  /* TP19 */
			  -148 * Var->IQArray[10]  +  /* TP31 */
			    43 * Var->IQArray[9]  +  /* TP43 */
			   454 * Var->IQArray[8]  +  /* TP55 */
			   852 * Var->IQArray[7]  +  /* TP67 */
			   979 * Var->IQArray[6]  +  /* TP76 */
			   770 * Var->IQArray[5]  +  /* TP64 */
			   341 * Var->IQArray[4]  +  /* TP52 */
			   -29 * Var->IQArray[3]  +  /* TP40 */
			  -153 * Var->IQArray[2]  +  /* TP28 */
			   -61 * Var->IQArray[1]  +  /* TP16 */
			    54 * Var->IQArray[0] ; /* TP4 */
		break;
		case -3:  Var->RECQ =
			    25 * Var->IQArray[25]  +  /* TP8 */
			  -105 * Var->IQArray[24]  +  /* TP20 */
			  -142 * Var->IQArray[23]  +  /* TP32 */
			    71 * Var->IQArray[22]  +  /* TP44 */
			   492 * Var->IQArray[21]  +  /* TP56 */
			   875 * Var->IQArray[20]  +  /* TP68 */
			   975 * Var->IQArray[19]  +  /* TP75 */
			   739 * Var->IQArray[18]  +  /* TP63 */
			   304 * Var->IQArray[17]  +  /* TP51 */
			   -50 * Var->IQArray[16]  +  /* TP39 */
			  -152 * Var->IQArray[15]  +  /* TP27 */
			   -49 * Var->IQArray[14]  +  /* TP15 */
			    58 * Var->IQArray[13] ;
		Var->RECI =
			    25 * Var->IQArray[12]  +  /* TP8 */
			  -105 * Var->IQArray[11]  +  /* TP20 */
			  -142 * Var->IQArray[10]  +  /* TP32 */
			    71 * Var->IQArray[9]  +  /* TP44 */
			   492 * Var->IQArray[8]  +  /* TP56 */
			   875 * Var->IQArray[7]  +  /* TP68 */
			   975 * Var->IQArray[6]  +  /* TP75 */
			   739 * Var->IQArray[5]  +  /* TP63 */
			   304 * Var->IQArray[4]  +  /* TP51 */
			   -50 * Var->IQArray[3]  +  /* TP39 */
			  -152 * Var->IQArray[2]  +  /* TP27 */
			   -49 * Var->IQArray[1]  +  /* TP15 */
			    58 * Var->IQArray[0] ; /* TP3 */
		break;
		case -2:  Var->RECQ =
			    16 * Var->IQArray[25]  +  /* TP9 */
			  -115 * Var->IQArray[24]  +  /* TP21 */
			  -135 * Var->IQArray[23]  +  /* TP33 */
			   101 * Var->IQArray[22]  +  /* TP45 */
			   529 * Var->IQArray[21]  +  /* TP57 */
			   897 * Var->IQArray[20]  +  /* TP69 */
			   968 * Var->IQArray[19]  +  /* TP74 */
			   706 * Var->IQArray[18]  +  /* TP62 */
			   268 * Var->IQArray[17]  +  /* TP50 */
			   -69 * Var->IQArray[16]  +  /* TP38 */
			  -149 * Var->IQArray[15]  +  /* TP26 */
			   -38 * Var->IQArray[14]  +  /* TP14 */
			    62 * Var->IQArray[13] ;
		Var->RECI =
			    16 * Var->IQArray[12]  +  /* TP9 */
			  -115 * Var->IQArray[11]  +  /* TP21 */
			  -135 * Var->IQArray[10]  +  /* TP33 */
			   101 * Var->IQArray[9]  +  /* TP45 */
			   529 * Var->IQArray[8]  +  /* TP57 */
			   897 * Var->IQArray[7]  +  /* TP69 */
			   968 * Var->IQArray[6]  +  /* TP74 */
			   706 * Var->IQArray[5]  +  /* TP62 */
			   268 * Var->IQArray[4]  +  /* TP50 */
			   -69 * Var->IQArray[3]  +  /* TP38 */
			  -149 * Var->IQArray[2]  +  /* TP26 */
			   -38 * Var->IQArray[1]  +  /* TP14 */
			    62 * Var->IQArray[0] ; /* TP2 */
		break;
		case -1:  Var->RECQ =
			     6 * Var->IQArray[25]  +  /* TP10 */
			  -124 * Var->IQArray[24]  +  /* TP22 */
			  -126 * Var->IQArray[23]  +  /* TP34 */
			   132 * Var->IQArray[22]  +  /* TP46 */
			   566 * Var->IQArray[21]  +  /* TP58 */
			   916 * Var->IQArray[20]  +  /* TP70 */
			   959 * Var->IQArray[19]  +  /* TP73 */
			   673 * Var->IQArray[18]  +  /* TP61 */
			   232 * Var->IQArray[17]  +  /* TP49 */
			   -86 * Var->IQArray[16]  +  /* TP37 */
			  -145 * Var->IQArray[15]  +  /* TP25 */
			   -26 * Var->IQArray[14]  +  /* TP13 */
			    64 * Var->IQArray[13] ;
		Var->RECI =
			     6 * Var->IQArray[12]  +  /* TP10 */
			  -124 * Var->IQArray[11]  +  /* TP22 */
			  -126 * Var->IQArray[10]  +  /* TP34 */
			   132 * Var->IQArray[9]  +  /* TP46 */
			   566 * Var->IQArray[8]  +  /* TP58 */
			   916 * Var->IQArray[7]  +  /* TP70 */
			   959 * Var->IQArray[6]  +  /* TP73 */
			   673 * Var->IQArray[5]  +  /* TP61 */
			   232 * Var->IQArray[4]  +  /* TP49 */
			   -86 * Var->IQArray[3]  +  /* TP37 */
			  -145 * Var->IQArray[2]  +  /* TP25 */
			   -26 * Var->IQArray[1]  +  /* TP13 */
			    64 * Var->IQArray[0] ; /* TP1 */
		break;
		case 0:  Var->RECQ =
			    -3 * Var->IQArray[25]  +  /* TP11 */
			  -132 * Var->IQArray[24]  +  /* TP23 */
			  -115 * Var->IQArray[23]  +  /* TP35 */
			   164 * Var->IQArray[22]  +  /* TP47 */
			   602 * Var->IQArray[21]  +  /* TP59 */
			   933 * Var->IQArray[20]  +  /* TP71 */
			   947 * Var->IQArray[19]  +  /* TP72 */
			   638 * Var->IQArray[18]  +  /* TP60 */
			   198 * Var->IQArray[17]  +  /* TP48 */
			  -101 * Var->IQArray[16]  +  /* TP36 */
			  -139 * Var->IQArray[15]  +  /* TP24 */
			   -15 * Var->IQArray[14]  +  /* TP12 */
			    65 * Var->IQArray[13] ;
		Var->RECI =
			    -3 * Var->IQArray[12]  +  /* TP11 */
			  -132 * Var->IQArray[11]  +  /* TP23 */
			  -115 * Var->IQArray[10]  +  /* TP35 */
			   164 * Var->IQArray[9]  +  /* TP47 */
			   602 * Var->IQArray[8]  +  /* TP59 */
			   933 * Var->IQArray[7]  +  /* TP71 */
			   947 * Var->IQArray[6]  +  /* TP72 */
			   638 * Var->IQArray[5]  +  /* TP60 */
			   198 * Var->IQArray[4]  +  /* TP48 */
			  -101 * Var->IQArray[3]  +  /* TP36 */
			  -139 * Var->IQArray[2]  +  /* TP24 */
			   -15 * Var->IQArray[1]  +  /* TP12 */
			    65 * Var->IQArray[0] ; /* TP0 */
		break;
		case 1:  Var->RECQ =
			    /*65 * Var->IQArray[25]  +  /* TP0 */
			   -15 * Var->IQArray[25]  +  /* TP12 */
			  -139 * Var->IQArray[24]  +  /* TP24 */
			  -101 * Var->IQArray[23]  +  /* TP36 */
			   198 * Var->IQArray[22]  +  /* TP48 */
			   638 * Var->IQArray[21]  +  /* TP60 */
			   947 * Var->IQArray[20]  +  /* TP72 */
			   933 * Var->IQArray[19]  +  /* TP71 */
			   602 * Var->IQArray[18]  +  /* TP59 */
			   164 * Var->IQArray[17]  +  /* TP47 */
			  -115 * Var->IQArray[16]  +  /* TP35 */
			  -132 * Var->IQArray[15]  +  /* TP23 */
			    -3 * Var->IQArray[14] ;
		Var->RECI =
			  /*  65 * Var->IQArray[11]  +  /* TP0 */
			   -15 * Var->IQArray[12]  +  /* TP12 */
			  -139 * Var->IQArray[11]  +  /* TP24 */
			  -101 * Var->IQArray[10]  +  /* TP36 */
			   198 * Var->IQArray[9]  +  /* TP48 */
			   638 * Var->IQArray[8]  +  /* TP60 */
			   947 * Var->IQArray[7]  +  /* TP72 */
			   933 * Var->IQArray[6]  +  /* TP71 */
			   602 * Var->IQArray[5]  +  /* TP59 */
			   164 * Var->IQArray[4]  +  /* TP47 */
			  -115 * Var->IQArray[3]  +  /* TP35 */
			  -132 * Var->IQArray[2]  +  /* TP23 */
			    -3 * Var->IQArray[1] ; /* TP11 */
		break;

		}
}

#endif

