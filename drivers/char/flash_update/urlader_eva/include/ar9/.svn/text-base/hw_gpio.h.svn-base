/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#ifndef _hw_gpio_h_
#define _hw_gpio_h_

/*--- GPIO ---*/
#define AMAZON_S_GPIO                       AR9_GPIO_BASE
#define AMAZON_S_GPIO_P0_OUT                ((volatile u32 *)(AMAZON_S_GPIO+ 0x0010))
#define AMAZON_S_GPIO_P1_OUT                ((volatile u32 *)(AMAZON_S_GPIO+ 0x0040))
#define AMAZON_S_GPIO_P2_OUT                ((volatile u32 *)(AMAZON_S_GPIO+ 0x0070))
#define AMAZON_S_GPIO_P3_OUT                ((volatile u32 *)(AMAZON_S_GPIO+ 0x00A0))
#define AMAZON_S_GPIO_P0_IN                 ((volatile u32 *)(AMAZON_S_GPIO+ 0x0014))
#define AMAZON_S_GPIO_P1_IN                 ((volatile u32 *)(AMAZON_S_GPIO+ 0x0044))
#define AMAZON_S_GPIO_P2_IN                 ((volatile u32 *)(AMAZON_S_GPIO+ 0x0074))
#define AMAZON_S_GPIO_P3_IN                 ((volatile u32 *)(AMAZON_S_GPIO+ 0x00A4))
#define AMAZON_S_GPIO_P0_DIR                ((volatile u32 *)(AMAZON_S_GPIO+ 0x0018))
#define AMAZON_S_GPIO_P1_DIR                ((volatile u32 *)(AMAZON_S_GPIO+ 0x0048))
#define AMAZON_S_GPIO_P2_DIR                ((volatile u32 *)(AMAZON_S_GPIO+ 0x0078))
#define AMAZON_S_GPIO_P3_DIR                ((volatile u32 *)(AMAZON_S_GPIO+ 0x00A8))
/*** Alternate Function Select Register ***/
#define AMAZON_S_GPIO_P0_ALTSEL0            ((volatile u32 *)(AMAZON_S_GPIO+ 0x001C))
#define AMAZON_S_GPIO_P1_ALTSEL0            ((volatile u32 *)(AMAZON_S_GPIO+ 0x004C))
#define AMAZON_S_GPIO_P2_ALTSEL0            ((volatile u32 *)(AMAZON_S_GPIO+ 0x007C))
#define AMAZON_S_GPIO_P3_ALTSEL0            ((volatile u32 *)(AMAZON_S_GPIO+ 0x00AC))
#define AMAZON_S_GPIO_P0_ALTSEL1            ((volatile u32 *)(AMAZON_S_GPIO+ 0x0020))
#define AMAZON_S_GPIO_P1_ALTSEL1            ((volatile u32 *)(AMAZON_S_GPIO+ 0x0050))
#define AMAZON_S_GPIO_P2_ALTSEL1            ((volatile u32 *)(AMAZON_S_GPIO+ 0x0080))
#define AMAZON_S_GPIO_P3_ALTSEL1            ((volatile u32 *)(AMAZON_S_GPIO+ 0x0064))
/*** Open Drain Control Register ***/
#define AMAZON_S_GPIO_P0_OD                 ((volatile u32 *)(AMAZON_S_GPIO+ 0x0024))
#define AMAZON_S_GPIO_P1_OD                 ((volatile u32 *)(AMAZON_S_GPIO+ 0x0054))
#define AMAZON_S_GPIO_P2_OD                 ((volatile u32 *)(AMAZON_S_GPIO+ 0x0084))
#define AMAZON_S_GPIO_P3_OD                 ((volatile u32 *)(AMAZON_S_GPIO+ 0x0034))

#define AMAZON_S_GPIO_P3_PUDSEL             ((volatile u32 *)(AMAZON_S_GPIO+ 0x0038))

struct _hw_gpio {
    unsigned char reserved[0x10];
    volatile unsigned int    P0_OUT;
    volatile unsigned int    P0_IN;
    volatile unsigned int    P0_DIR;
    volatile unsigned int    P0_ALTSEL0;
    volatile unsigned int    P0_ALTSEL1;
    volatile unsigned int    P0_OD;
    volatile unsigned int    P0_PUDSEL;
    volatile unsigned int    P0_PUDEN;
    volatile unsigned int    P3_OD;
    volatile unsigned int    P3_PUDSEL;
    volatile unsigned int    P3_PUDEN;
    volatile unsigned int    P1_OUT;
    volatile unsigned int    P1_IN;
    volatile unsigned int    P1_DIR;
    volatile unsigned int    P1_ALTSEL0;
    volatile unsigned int    P1_ALTSEL1;
    volatile unsigned int    P1_OD;
    volatile unsigned int    P1_PUDSEL;
    volatile unsigned int    P1_PUDEN;
    volatile unsigned int    P3_ALTSEL1;
    unsigned char reserved1[0x70 - 0x68];
    volatile unsigned int    P2_OUT;
    volatile unsigned int    P2_IN;
    volatile unsigned int    P2_DIR;
    volatile unsigned int    P2_ALTSEL0;
    volatile unsigned int    P2_ALTSEL1;
    volatile unsigned int    P2_OD;
    volatile unsigned int    P2_PUDSEL;
    volatile unsigned int    P2_PUDEN;
    unsigned char reserved2[0xA0 - 0x94];
    volatile unsigned int    P3_OUT;
    volatile unsigned int    P3_IN;
    volatile unsigned int    P3_DIR;
    volatile unsigned int    P3_ALTSEL0;
};

enum _hw_gpio_direction {
    GPIO_OUTPUT_PIN = 0,
    GPIO_INPUT_PIN  = 1
};

enum _hw_gpio_function {
    GPIO         = 0,
    FUNCTION_1,
    FUNCTION_2,
    FUNCTION_3
};

typedef enum _hw_gpio_direction GPIO_DIR;
typedef enum _hw_gpio_function  GPIO_MODE;


#endif /*--- #if !defined(NO_TYPES) ---*/

