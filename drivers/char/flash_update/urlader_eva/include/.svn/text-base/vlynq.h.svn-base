/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _ohio_vlynq_h_
#define _ohio_vlynq_h_

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#include "hw_vlynq.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MAX_VLYNQ_DEVICES       1
#define MAX_VLYNQ_INT_VECTORS   8           /*--- mehr Interruptvektoren sind nicht erlaubt ---*/
#define VLYNQ_NUM_INT_BITS		32			/* Maximale Anzahl von Pins auf die ein Interrupt gemappt werden darf */

#define OHIO_VLYNQ_INIT_RETRY   25

#define OHIO_VLYNQ_INT_SHIFT        7
#define OHIO_VLYNQ_TYPE_SHIFT       6
#define OHIO_VLYNQ_POLARITY_SHIFT   5

enum _vlynq_vector_typ {
    VLYNQ_VECTOR_LEVEL = 0,
    VLYNQ_VECTOR_PULSE
};

enum _vlynq_vector_polarity {
    VLYNQ_VECTOR_ACTIVE_HIGH = 0,
    VLYNQ_VECTOR_ACTIVE_LOW
};

/*------------------------------------------------------------------------------------------*\
 * forwand decl. 
\*------------------------------------------------------------------------------------------*/
struct _vlynq_registers;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _vlynq_memory_windows {
    struct ___vlynq_Rx_Address Windows[4];
    unsigned int WindowCount;
    unsigned int Tx_Address;
};

enum _vlynq_interrupt_types {
    VLYNQ_INT_OFF = 0,
    VLYNQ_INT_LOCAL,
    VLYNQ_INT_REMOTE,
    VLYNQ_INT_ROOT_ISR
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _vlynq_interrupts {
    enum _vlynq_interrupt_types LocalEnable;
    enum _vlynq_interrupt_types RemoteEnable;
    unsigned int vector : 5;
    unsigned int irq;   /*--- wird von vlynq_init_link() gefuellt ---*/
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _vlynq_context {
    unsigned int is_active;
    volatile struct _vlynq_registers *vlynq;
    unsigned int data_base;

    struct _vlynq_memory_windows Local2Remote;
    struct _vlynq_memory_windows Remote2Local;
    struct _vlynq_interrupts LocalIrq;
    struct _vlynq_interrupts RemoteIrq;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern struct _vlynq_context vlynq_config;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int vlynq_init(void);
unsigned int vlynq_init_link(void);
unsigned int vlynq_free_context(unsigned int instance);
void vlynq_boot_cpu2(void);


#endif /*--- #ifndef _ohio_vlynq_h_ ---*/
