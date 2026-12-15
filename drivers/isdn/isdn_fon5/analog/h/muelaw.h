#ifndef MUELAW_H
#define MUELAW_H

/*----- a-Law -> æ-LAW Tabelle ( für SendeIRQ ) -----------------------*/
extern unsigned char a2yPCMtab[ 256 ];
/*----- æ-Law -> a-LAW Tabelle ( für EmpfangsIRQ ) --------------------*/
extern unsigned char y2aPCMtab[ 256 ];


#endif
