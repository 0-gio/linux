/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#ifndef _hw_gpio_h_
#define _hw_gpio_h_

#define VX180_GPIO_AS_INPUT        0
#define VX180_GPIO_AS_OUTPUT       1

union __vx180_gpio_flag {
    struct _vx180_gpio_outputflag {
        /*--- Writing ?one? to the lower half Word address (0x190x0004) clears the bit ---*/
        /*--- ? Writing ?one? to the upper half Word address (0x190x0006) sets the bit ---*/
        volatile unsigned short flag_clr;
        volatile unsigned short flag_set;
    } outputBits;
    struct _vx180_gpio_flag {
        /*--- If GPIO[n] is in the input direction, this register ---*/
        /*--- stores the value transmitted to GPIO[n] by an ---*/
        /*--- external Source ---*/
        /*--- If GPIO[n] is in the output direction, this register ---*/
        /*--- to stores the value transmitted by Fusiv Vx180 to ---*/
        /*--- GPIO[n]. ---*/
        volatile unsigned short flag;
        unsigned short reserved;
    } Bits;
    volatile unsigned int Reg;
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _hw_gpio {
    union __vx180_gpio_flag         FlagDir;        /*--- 0 ---*/
    union __vx180_gpio_flag         Flag;           /*--- 4 ---*/
    union __vx180_gpio_flag         IntEnable;      /*--- 8 ---*/
    union __vx180_gpio_flag         reserved0;      /*--- 0xC ---*/
    union __vx180_gpio_flag         SrcPolar;       /*--- 0x10 ---*/
    union __vx180_gpio_flag         SrcSense;       /*--- 0x14 ---*/
    union __vx180_gpio_flag         SetBoth;        /*--- 0x18 ---*/
};


#endif /*--- #if !defined(NO_TYPES) ---*/

