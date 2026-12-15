#ifndef _ATM_BONDING_H
#define _ATM_BONDING_H

void ASMInit(void);
void ASMTimeOut(void);
/*is_intrlv: 0=fast, 1:interleaved*/
void ASMRxHandler(unsigned char *pcell, unsigned char is_intrlv);
/*intrlv: 0=fast, 1:interleaved*/
int ASMTxHandler(unsigned char *pCell, unsigned char intrlv, unsigned char atmport);
int ASMTx(unsigned char *pCell, unsigned char intrlv, unsigned char atmport);
int ActivePortOAM(void);

#endif	/* _ATM_BONDING_H */
