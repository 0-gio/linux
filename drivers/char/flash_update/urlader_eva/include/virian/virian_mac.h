/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#if !defined(_AR7240_MAC_H_)
#define _AR7240_MAC_H_

unsigned short Cpmac_Rnd(void);
unsigned int Cpmac_Init (void);
void Cpmac_Exit(void);
int cpmac_Poll(void);

void cpmac_link_timer(void);

#endif
