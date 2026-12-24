#ifndef PCX_H
#define	PCX_H

typedef struct xPCX
{
	int	 next;
	unsigned char len;
	unsigned char color;
} CPCX;

extern	CPCX p[1152];

#endif
