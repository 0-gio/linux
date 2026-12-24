/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#if !defined(_AR9_MAC_H_)
#define _AR9_MAC_H_

unsigned short Cpmac_Rnd(void);
unsigned int Cpmac_Init (void);
int cpmac_Poll(void);

void amazon_s_switch_halt(void);
void cpmac_link_timer(void);

#endif
