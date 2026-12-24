/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#if !defined(AR9_MDIO_H)
#define AR9_MDIO_H

#define MDIO_DATA(data)     (((unsigned int)(data))<<16)
#define MDIO_BUSY   (1<<15)
#define MDIO_READ   (2<<10)
#define MDIO_WRITE  (1<<10)

#endif
