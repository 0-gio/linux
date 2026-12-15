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
    volatile unsigned int    FUNC;
    volatile unsigned int    ETH_LED;
    volatile unsigned int    FUNC2;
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

