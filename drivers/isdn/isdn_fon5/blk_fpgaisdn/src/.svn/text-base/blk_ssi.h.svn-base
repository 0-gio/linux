/*---------------------------------------------------------------------------*\
 *
 * SSI defines
 *
\*---------------------------------------------------------------------------*/
#ifndef _BLK_SSI_H_
#define _BLK_SSI_H_


#define CS_SLI0 0x01
#define CS_SLI1 0x02
#define CS_SLI2 0x04

#define PORTINIT (0xFFFF)

#define PORTWORD unsigned int 
#define ReadPort() PORTINIT 
#define SwitchToInput(a)
#define SwitchToOutput()
#define SelectSSI(out) gpio_ssi_select(out, 1)
#define DeselectSSI(out) gpio_ssi_select(out, 0) 

#define DataOnly_Test() gpio_dataonly_test()
#define InitSSI() gpio_ssi_init()
#define WriteSSIByte(out, byte) gpio_ssi_write((unsigned int) byte)
#define ReadSSIByte(out) (unsigned char)(gpio_ssi_read())
#define Detect0ReadSSIByte(buff) (unsigned char)(gpio_ssi_detect0_and_read(buff))

#endif /*#ifndef _BLK_SSI_H_*/
