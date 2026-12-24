/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _HW_TIMER_H_
#define _HW_TIMER_H_

union timer_control {
    volatile unsigned int Register;
    struct __timer_control {
        volatile unsigned int reserved1  :16;
        volatile unsigned int enable     :1;
        volatile unsigned int reserved2  :9;
        volatile unsigned int divide     :4; 
        volatile unsigned int autoload   :1; 
        volatile unsigned int start      :1; 
    } Bits;
};

union timer_load {
    volatile unsigned int Register;
    struct __timer_load {
        volatile unsigned int reserved   :16;
        volatile unsigned int value      :16;
    } Bits;
};

union timer_irq {
    volatile unsigned int Register;
    struct __timer_irq {
        volatile unsigned int reserved   :16;
        volatile unsigned int reserved1  :15;
        volatile unsigned int active     :1;
    } Bits;
};

union timer_wdtcr {
    volatile unsigned int Register;
    struct __timer_wdtcr {
        volatile unsigned int reserved       :12;
        volatile unsigned int reservedzero   :2;
        volatile unsigned int wdt_enable     :1;
        volatile unsigned int wdt_flag       :1; 
        volatile unsigned int wdt_key        :16; 
    } Bits;
};

union timer_wdt_lock {
    volatile unsigned int Register;
    struct __timer_wdt_lock {
        volatile unsigned int reserved       :16;
        volatile unsigned int reserved1      :14;
        volatile unsigned int locked         :2; 
    } Bits;
};

union timer_wdt_value {
    volatile unsigned int Register;
    struct __timer_wdt_value {
        volatile unsigned int reserved       :16;
        volatile unsigned int value          :16; 
    } Bits;
};

union timer_wdt_disable {
    volatile unsigned int Register;
    struct __timer_wdt_disable {
        volatile unsigned int reserved       :16;
        volatile unsigned int reserved1      :15;
        volatile unsigned int reset          :1; 
    } Bits;
};

struct watchdog {
    union timer_wdt_lock        kicklock;
    union timer_wdt_value       kick;
    union timer_wdt_lock        changelock;
    union timer_wdt_value       change;
    union timer_wdt_lock        disablelock;
    union timer_wdt_disable     disable;
    union timer_wdt_lock        prescalelock;
    union timer_wdt_value       prescale;
};

struct timer {
    union timer_control     tctrl;
    union timer_load        tload;
    union timer_load        tvalue;
    union timer_irq         tirq;
};


#endif /*--- #ifndef _HW_TIMER_H_ ---*/
