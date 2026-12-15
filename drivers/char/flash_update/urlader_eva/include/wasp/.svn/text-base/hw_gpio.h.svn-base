/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#ifndef _hw_gpio_h_
#define _hw_gpio_h_

struct hw_gpio {
    volatile unsigned int    OE;
    volatile unsigned int    IN;
    volatile unsigned int    OUT;
    volatile unsigned int    SET;
    volatile unsigned int    CLEAR;
    volatile unsigned int    INT;
    volatile unsigned int    INT_TYPE;
    volatile unsigned int    INT_POL;
    volatile unsigned int    INT_PENDING;
    volatile unsigned int    INT_MASK;
    volatile unsigned int    ETH_LED;
    volatile unsigned int    OUT_FUNC[5];
    volatile unsigned int    IN_ENABLE[6];
    volatile unsigned int    FUNC;
};

enum _hw_gpio_direction {
    GPIO_OUTPUT_PIN = 0,
    GPIO_INPUT_PIN  = 1
};

typedef enum _hw_gpio_direction GPIO_DIR;

#endif /*--- #if !defined(NO_TYPES) ---*/

