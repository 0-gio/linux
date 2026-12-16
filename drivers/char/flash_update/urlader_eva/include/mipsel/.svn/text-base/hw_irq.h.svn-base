/*------------------------------------------------------------------------------------------*\
 *
 *  $Id: hw_irq.h 1.2 2004/03/29 13:24:07Z mpommerenke Exp $
 *
 *  $Log: hw_irq.h $
 *  Revision 1.2  2004/03/29 13:24:07Z  mpommerenke
 *
\*------------------------------------------------------------------------------------------*/
#ifndef _hw_irq_h_
#define _hw_irq_h_


#define INTR            (*(volatile unsigned *)(INTR_BASE))
#define INTR_EXCR		(*(volatile unsigned *)(INTR_BASE + 0x088))

#if !defined(NO_TYPES)

struct _irq_hw {
    volatile unsigned int status_set_reg[2];
    unsigned int reserved1[(0x10 - 0x08)/sizeof(unsigned int)];
    volatile unsigned int status_clear_reg[2];
    unsigned int reserved2[(0x20 - 0x18)/sizeof(unsigned int)];
    volatile unsigned int enable_set_reg[2];
    unsigned int reserved3[(0x30 - 0x28)/sizeof(unsigned int)];
    volatile unsigned int enable_clear_reg[2];
    unsigned int reserved4[(0x40 - 0x38)/sizeof(unsigned int)];
    volatile unsigned int priority_index_reg;
    volatile unsigned int priority_mask_index_reg;
    unsigned int reserved5[(0x50 - 0x48)/sizeof(unsigned int)];
    volatile unsigned int polarity_reg[2];
    unsigned int reserved6[(0x60 - 0x58)/sizeof(unsigned int)];
    volatile unsigned int type_reg[2];
    unsigned int reserved7[(0x80 - 0x68)/sizeof(unsigned int)];
    volatile unsigned int exception_set_status_reg;
    unsigned int reserved8;
    volatile unsigned int exception_clear_status_reg;
    unsigned int reserved9;
    volatile unsigned int exception_enable_set_reg;
    unsigned int reserved10;
    volatile unsigned int exception_enable_clear_reg;
    unsigned int reserved11;
    volatile unsigned int pacing_prescale_reg;
    volatile unsigned int pacing_map_reg;
    volatile unsigned int pacing_max_reg;
    unsigned int reserved12[(0x200 - 0xAC)/sizeof(unsigned int)];
    volatile unsigned int channel_number_reg[40];
};


/*--- extern struct _irq_hw *Irq __attribute__ ((section(".bss"))); ---*/

#endif /*--- #if !defined(NO_TYPES) ---*/














#endif /*--- #ifndef _hw_irq_h_ ---*/
