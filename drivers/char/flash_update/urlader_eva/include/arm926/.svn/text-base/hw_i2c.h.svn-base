/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _HW_I2C_
#define _HW_I2C_

#define	I2C_OA			        (I2C_BASE + 0x00)
#define I2C_IE                  (I2C_BASE + 0x04)
#define I2C_STAT                (I2C_BASE + 0x08)
#define I2C_SCLL                (I2C_BASE + 0x0c)
#define I2C_SCLH                (I2C_BASE + 0x10)
#define I2C_CNT                 (I2C_BASE + 0x14)
#define I2C_DRR                 (I2C_BASE + 0x18)
#define I2C_SA                  (I2C_BASE + 0x1c)
#define I2C_DXR                 (I2C_BASE + 0x20)
#define I2C_CON                 (I2C_BASE + 0x24)
#define I2C_IV                  (I2C_BASE + 0x28)
#define I2C_PSC                 (I2C_BASE + 0x30)

/* I2C Interrupt Enable Register (I2C_IE): */
#define I2C_IE_SCD_IE   (1 << 5)        /* Stop condition detect interrupt enable */
#define I2C_IE_XRDY_IE  (1 << 4)        /* Transmit data ready interrupt enable */
#define I2C_IE_RRDY_IE  (1 << 3)        /* Receive data ready interrupt enable */
#define I2C_IE_ARDY_IE  (1 << 2)        /* Register access ready interrupt enable */
#define I2C_IE_NACK_IE  (1 << 1)        /* No acknowledgment interrupt enable */
#define I2C_IE_AL_IE    (1 << 0)        /* Arbitration lost interrupt enable */

/* I2C Status Register (I2C_STAT): */
#define I2C_STAT_BB     (1 << 12)       /* Bus busy */
#define I2C_STAT_ROVR   (1 << 11)       /* Receive overrun */
#define I2C_STAT_XUDF   (1 << 10)       /* Transmit underflow */
#define I2C_STAT_AAS    (1 << 9)        /* Address as slave */
#define I2C_STAT_SCD    (1 << 5)        /* Stop condition detect */
#define I2C_STAT_XRDY   (1 << 4)        /* Transmit data ready */
#define I2C_STAT_RRDY   (1 << 3)        /* Receive data ready */
#define I2C_STAT_ARDY   (1 << 2)        /* Register access ready */
#define I2C_STAT_NACK   (1 << 1)        /* No acknowledgment interrupt enable */
#define I2C_STAT_AL     (1 << 0)        /* Arbitration lost interrupt enable */


/* I2C Interrupt Code Register (I2C_INTCODE): */
#define I2C_INTCODE_MASK        7
#define I2C_INTCODE_NONE        0
#define I2C_INTCODE_AL          1       /* Arbitration lost */
#define I2C_INTCODE_NAK         2       /* No acknowledgement/general call */
#define I2C_INTCODE_ARDY        3       /* Register access ready */
#define I2C_INTCODE_RRDY        4       /* Rcv data ready */
#define I2C_INTCODE_XRDY        5       /* Xmit data ready */
#define I2C_INTCODE_SCD         6       /* Stop condition detect */


/* I2C Configuration Register (I2C_CON): */
#define I2C_MOD_EN      (1 << 5)       /* I2C module enable */
#define I2C_MOD_STB     (1 << 4)       /* Start byte mode (master mode only) */
#define I2C_MOD_MST     (1 << 10)      /* Master/slave mode */
#define I2C_MOD_TRX     (1 << 9)       /* Transmitter/receiver mode (master mode only) */
#define I2C_MOD_XA      (1 << 8)       /* Expand address */
#define I2C_MOD_STP     (1 << 11)      /* Stop condition (master mode only) */
#define I2C_MOD_STT     (1 << 13)      /* Start condition (master mode only) */

union _i2c_oar {
    volatile unsigned int Register;
    struct __i2c_oar {
        volatile unsigned int oaddr      :10;
        volatile unsigned int reserved   :22; 
    } Bits;
};

union _i2c_imask {
    volatile unsigned int Register;
    struct __i2c_imask {
        volatile unsigned int al        :1;
        volatile unsigned int nack      :1;
        volatile unsigned int ardy      :1;
        volatile unsigned int icrrdy    :1;
        volatile unsigned int icxrdy    :1;
        volatile unsigned int scd       :1;
        volatile unsigned int aas       :1;
        volatile unsigned int reserved  :25;
    } Bits;
};

union _i2c_istat {
    volatile unsigned int Register;
    struct __i2c_istat {
        volatile unsigned int al        :1;
        volatile unsigned int nack      :1;
        volatile unsigned int ardy      :1;
        volatile unsigned int rxdata    :1;
        volatile unsigned int txrdy     :1;
        volatile unsigned int scd       :1;
        volatile unsigned int reserved1 :2;
        volatile unsigned int ad0       :1;
        volatile unsigned int aas       :1;
        volatile unsigned int xsmt      :1;
        volatile unsigned int rsfull    :1;
        volatile unsigned int bb        :1;
        volatile unsigned int nacksnt   :1;
        volatile unsigned int sdir      :1;
        volatile unsigned int reserved2 :17;
    } Bits;
};

union _i2c_clk {
    volatile unsigned int Register;
    struct __i2c_clk {
        volatile unsigned int clk       :16;
        volatile unsigned int reserved  :16;
    } Bits;
};

union _i2c_cnt {
    volatile unsigned int Register;
    struct __i2c_cnt {
        volatile unsigned int cnt       :16;
        volatile unsigned int reserved  :16;
    } Bits;
};

union _i2c_data {
    volatile unsigned int Register;
    struct __i2c_data {
        volatile unsigned int data      :8;
        volatile unsigned int reserved  :24;
    } Bits;
};

union _i2c_saddr {
    volatile unsigned int Register;
    struct __i2c_saddr {
        volatile unsigned int addr      :10;
        volatile unsigned int reserved  :22;
    } Bits;
};

union _i2c_mode {
    volatile unsigned int Register;
    struct __i2c_mode {
        volatile unsigned int bitcount  :3;
        volatile unsigned int fdf       :1;
        volatile unsigned int stb       :1;
        volatile unsigned int reset     :1;
        volatile unsigned int dlb       :1;
        volatile unsigned int rm        :1;
        volatile unsigned int xa        :1;
        volatile unsigned int trx       :1;
        volatile unsigned int mst       :1;
        volatile unsigned int stp       :1;
        volatile unsigned int reserved  :1;
        volatile unsigned int stt       :1;
        volatile unsigned int free      :1;
        volatile unsigned int nackmod   :1;
        volatile unsigned int reserved1 :16;
    } Bits;
};

union _i2c_ivr {
    volatile unsigned int Register;
    struct __i2c_ivr {
        volatile unsigned int intcode   :3;
        volatile unsigned int reserved  :29;
    } Bits;
};

union _i2c_emdr {
    volatile unsigned int Register;
    struct __i2c_emdr {
        volatile unsigned int bcm       :1;
        volatile unsigned int reserved  :31;
    } Bits;
};

union _i2c_psc {
    volatile unsigned int Register;
    struct __i2c_psc {
        volatile unsigned int ipsc      :8;
        volatile unsigned int reserved  :24;
    } Bits;
};

union _i2c_pid1 {
    volatile unsigned int Register;
    struct __i2c_pid1 {
        volatile unsigned int revision  :8;
        volatile unsigned int reserved  :24;
    } Bits;
};

union _i2c_pid2 {
    volatile unsigned int Register;
    struct __i2c_pid2 {
        volatile unsigned int type      :8;
        volatile unsigned int reserved  :24;
    } Bits;
};


struct i2c_register {
    union _i2c_oar      own_address;
    union _i2c_imask    int_mask;
    union _i2c_istat    int_stat;
    union _i2c_clk      clock_low;
    union _i2c_clk      clock_high;
    union _i2c_cnt      data_count;
    union _i2c_data     rx_data;
    union _i2c_saddr    slave_address;
    union _i2c_data     tx_data;
    union _i2c_mode     mode;
    union _i2c_ivr      int_vector;
    union _i2c_emdr     ext_mode;
    union _i2c_psc      precaler;
    union _i2c_pid1     pid1;
    union _i2c_pid2     pid2;
};



#endif
