/*--------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#ifndef _LED_H_
#define _LED_H_

#define LED_OFF     0
#define LED_ON      1
#define LED_TOGGLE  2

void led_set(unsigned int leds, unsigned int on_off);
void led_toggle(unsigned int leds);
void led_error(unsigned int error);


#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(ARM1176)

#define GPIO_PIN_9       9
#define GPIO_PIN_10     10
#define GPIO_PIN_12     12
#define GPIO_PIN_13     13

union led_shift_register_bits {
    struct _shift_data {
        volatile unsigned int reserved : GPIO_PIN_9;
        volatile unsigned int bit : 1;
    } shift_data ;
    struct _store_clock {
        volatile unsigned int reserved : GPIO_PIN_10;
        volatile unsigned int bit : 1;
    } store_clock ;
    struct _master_reset {
        volatile unsigned int reserved : GPIO_PIN_12;
        volatile unsigned int bit : 1;
    } master_reset;
    struct _shift_clock {
        volatile unsigned int reserved : GPIO_PIN_13;
        volatile unsigned int bit : 1;
    } shift_clock ;
    volatile unsigned int Reg;
};

#define LED_0       (1<<0)      /*--- ist die POWER_LED ---*/
#define LED_1       (1<<1)
#define LED_2       (1<<2)
#define LED_3       (1<<3)
#define LED_4       (1<<4)
#define LED_5       (1<<5)
#define LED_6       (1<<6)
#define LED_7       (1<<7)

#elif defined(ARM946e) /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
enum _Led_Names {
    B_KANAL2_LED    =  0,
    AB_BKANAL2_LED  =  1,
    B_KANAL1_LED    =  2,
    AB_BKANAL1_LED  =  3,
    D_KANAL_LED     =  4,
    AB_LED          =  5,
    DATEN_LED       =  6,
    USB_LED         =  7,
    SERIAL_LED      =  8,
    BLUETOOTH_LED   =  9,
    POWER_LED       = 10,
    ALL_LED         = 11
};

#define MAX_LED                            16
#define BKANAL_LED(Chan)        (Chan ? B_KANAL2_LED : B_KANAL1_LED)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define LED5                    28
#define LED4                    29
#define LED3                    30
#define LED2                    31
#define LED1                    32

#define LED_GPIO_MASK_LOW       ((1U << LED2) | (1U << LED3) | (1U << LED4) | (1U << LED5))
#define LED_GPIO_MASK_HIGH      ((1U << (LED1-32)))

#define LED_5       (1<<LED5)
#define LED_4       (1<<LED4)
#define LED_3       (1<<LED3)
#define LED_2       (1<<LED2)
#define LED_1       (1<<(LED1 - 32))      /*--- die LAN- Led ist am GPIO[1] angeschlossen ---*/
#define ALL_LED     (LED_1 + LED_2 + LED_3 + LED_4 + LED_5)

#define POWER_LED   LED_5
#define INFO_LED    LED_2

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define LED_NUMBER(Led, Source)     {(Led), (Source)}

#define LED_SRC_0                           (0x0001)
#define LED_SRC_1                           (0x0002)
#define LED_SRC_2                           (0x0004)
#define LED_SRC_3                           (0x0008)
#define LED_SRC_MASK                        (LED_SRC_0 | LED_SRC_1 | LED_SRC_2 | LED_SRC_3)

#elif defined(ARM926)


#endif /*--- #elif defined(ARM946e) ---*/ /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
 * wenn am Shiftregister 8 Leds angeschlossen sind kann POWER_LED nicht (1<<7) sein
 * deshalb wird POWER_LED auf (1<<32) gemappt, da ist keine LED dran, das Handling wird
 * beim schalten der POWER_LED erledigt
 * INFO_LED ist ebenfalls ein Specialmarker
\*------------------------------------------------------------------------------------------*/
#define ALL_LED_MAPPING     31
#define POWER_LED_MAPPING   30
#define INFO_LED_MAPPING    29
#define ALL_LED     (1 << ALL_LED_MAPPING)
#define INFO_LED    (1 << INFO_LED_MAPPING)
#define POWER_LED   (1 << POWER_LED_MAPPING)         /*--- POWER_LED ist separat angeschlossen ---*/

#define LED_TYPE_GPIO       0
#define LED_TYPE_SHIFT      2
#define LED_TYPE_DUAL       4
#define LED_TYPE_VIRTUELL   99

struct _status_ {
    unsigned int on_off;
    void (*set)(unsigned int mask);
};

#if defined(ARM926)
struct _led_config_ {
    unsigned short  gpio;
    unsigned short  status; 
    unsigned short  type; 
    void (*set)(unsigned int mask);
};

struct _led_ {
    struct  _led_config_    led_config[32];
    unsigned int            all_led_bitmask;
    unsigned int            index_info_led;
};

#else /*--- #if defined(ARM926) ---*/
struct _led_ {
    unsigned int    config_index;
    struct _status_ status[64];
};

/*------------------------------------------------------------------------------------------*\
 * Konfiguration der LEDs - Bits entsprechen dem GPIO-Pin
\*------------------------------------------------------------------------------------------*/
struct __attribute__ ((packed)) _led_config_ {
    unsigned int    shift;
    unsigned int    gpio;
    unsigned char   index_power;
    unsigned char   index_info;
    unsigned char   shift_pins;
};
#endif /*--- #else ---*/ /*--- #if defined(ARM926) ---*/

#endif /*--- #ifndef _LED_H_ ---*/
