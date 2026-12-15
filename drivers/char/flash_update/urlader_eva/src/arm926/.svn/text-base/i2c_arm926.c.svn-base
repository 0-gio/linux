/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#include "arm926.h"
#include "_stdio.h"
#include "urlader_config.h"
#include "hw.h"
#include "hw_i2c.h"
#include "i2c.h"
#include "main.h"

struct i2c_register  * const I2C = (struct i2c_register *)&(*(volatile unsigned short *)I2C_BASE);

#define I2C_ADDRESS  0x0a

/*--- #define DEBUG_I2C ---*/

#ifdef DEBUG_I2C
#define DBG_I2C(...)      DebugPrintf(__VA_ARGS__)
#else
#define DBG_I2C(...)  
#endif


/*------------------------------------------------------------------------------------------*\
 * init I2C, I2C muss im PSC schon eingeschaltet sein
 * Modulfrequenz ist fest auf 27MHz eingestellt
\*------------------------------------------------------------------------------------------*/
void i2c_init(void) {

    if (I2C->mode.Bits.reset) {         /*--- Einstellungen werden nur übernommen wenn I2C im Reset ist ---*/
        I2C->mode.Bits.reset = 0;
        delay(50000, 0, 0, 0);
    }

    I2C->precaler.Register = 26;         /*--- 1MHz input frequency ---*/
    I2C->clock_low.Register = 30;
    I2C->clock_high.Register = 30;
    I2C->own_address.Register = I2C_ADDRESS;
    I2C->data_count.Register = 0;
    /*--- offensichtlich müssen Interrupts eingeschaltet sein, damit I2C funktioniert ---*/
    I2C->int_mask.Register = (I2C_IE_SCD_IE | 
                              I2C_IE_XRDY_IE | 
                              I2C_IE_RRDY_IE | 
                              I2C_IE_ARDY_IE | 
                              I2C_IE_NACK_IE | 
                              I2C_IE_AL_IE);

    I2C->mode.Bits.reset = 1;
    delay(50000, 0, 0, 0);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned short i2c_wait_for(unsigned short status_bit, unsigned short *status) {

    unsigned short timeout = 1000; 

    while (timeout--) {
        delay(1000, 0, 0, 0);
        if (I2C->int_stat.Register & status_bit)
            break;
    }
    
    *status = I2C->int_stat.Register;

    if (!timeout) 
        DBG_I2C("[i2c_wait_for] 0x%x timeout status 0x%x\n", status_bit, I2C->int_stat.Register);

    return !timeout;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int i2c_read_byte_from(unsigned char slave_address, unsigned char cmd, unsigned char *data) {

    unsigned short status, timeout;

    /*--- DBG_I2C("[i2c_read_byte_from] slave 0x%x 0x%x\n",slave_address, cmd); ---*/
    if (!i2c_wait_for(I2C_STAT_SCD, &status)) {
        I2C->mode.Register = 0;
        I2C->data_count.Register = 1;
        I2C->slave_address.Bits.addr = slave_address;       /*--- set slave address ---*/

        I2C->mode.Register = (I2C_MOD_EN | I2C_MOD_MST | I2C_MOD_STT | I2C_MOD_TRX | I2C_MOD_STB);    

        timeout = i2c_wait_for(I2C_STAT_XRDY, &status);
        /*--- DBG_I2C("status 0x%x\n", status); ---*/
        if (!timeout && !(status & I2C_STAT_NACK)) {
            I2C->tx_data.Bits.data = (1<<7)|cmd;            /*--- kein blockread ---*/
        } else {
            DBG_I2C("[i2c_read_byte_from] write Error status 0x%x\n", status);
            return 1;
        }

        timeout = i2c_wait_for(I2C_STAT_XRDY, &status);
        /*--- DBG_I2C("status 0x%x\n", status); ---*/
        if (!timeout && !(status & I2C_STAT_NACK)) {
            I2C->data_count.Register = 1;
            I2C->slave_address.Bits.addr = slave_address;       /*--- set slave address ---*/
            I2C->mode.Register = (I2C_MOD_EN | I2C_MOD_MST | I2C_MOD_STT | I2C_MOD_STP);    

            timeout = i2c_wait_for(I2C_STAT_RRDY, &status);
            /*--- DBG_I2C("status 0x%x\n", status); ---*/
            if (!timeout && !(status & I2C_STAT_NACK)) {
                *data = I2C->rx_data.Bits.data;
                /*--- DBG_I2C("[i2c_read_byte_from] data 0x%x from 0x%x\n", *data, slave_address); ---*/
            } else {
                /*--- DBG_I2C("[i2c_read_byte_from] read Error 0x%x\n", i2c_status()); ---*/
                return 1;
            }
            return 0; 
        }
    }
    DBG_I2C("busy 0x%x\n", status);
    return 1;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int i2c_write_byte_to(unsigned char slave_address, unsigned char cmd, unsigned char data) {

    unsigned short status, timeout;

    /*--- DBG_I2C("[i2c_write_byte_to] slave 0x%x 0x%x data 0x%x\n", slave_address, cmd, data); ---*/
    if (!i2c_wait_for(I2C_STAT_SCD, &status)) {
        I2C->mode.Register = 0;
        I2C->data_count.Register = 2;
        I2C->slave_address.Bits.addr = slave_address;       /*--- set slave address ---*/

        I2C->mode.Register = (I2C_MOD_EN | I2C_MOD_MST | I2C_MOD_STT | I2C_MOD_TRX | I2C_MOD_STP | I2C_MOD_STB);    

        timeout = i2c_wait_for(I2C_STAT_XRDY, &status);
        /*--- DBG_I2C("status 0x%x 0x%x\n", status, timeout); ---*/
        if (!timeout && !(status & I2C_STAT_NACK)) {
            I2C->tx_data.Bits.data = (1<<7)|cmd;            /*--- kein blockwrite ---*/
            /*--- DBG_I2C("[i2c_write_byte] data 0x%x\n", cmd); ---*/
        } else {
            DBG_I2C("[i2c_write_byte] Error 0x%x status 0x%x\n", cmd, status);
            return 1;
        }

        timeout = i2c_wait_for(I2C_STAT_XRDY, &status);
        /*--- DBG_I2C("status 0x%x 0x%x\n", status, timeout); ---*/
        if (!timeout && !(status & I2C_STAT_NACK)) {
            I2C->tx_data.Bits.data = data;
            /*--- DBG_I2C("[i2c_write_byte_to] data 0x%x from 0x%x\n", data, slave_address); ---*/
        } else {
            DBG_I2C("[i2c_write_byte_to] Error 0x%x\n", status);
            return 1;
        }
        timeout = i2c_wait_for(I2C_STAT_XRDY, &status);
        if (timeout || (status & I2C_STAT_NACK)) {
            DBG_I2C("[i2c_write_byte_to] Error send Data 0x%x\n", status);
            return 1;
        }
        return 0; 

    }
    DBG_I2C("busy 0x%x\n", status);
    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int i2c_read_byte(unsigned char slave_address, unsigned char *data) {

	unsigned short status, timeout;

    if (!i2c_wait_for(I2C_STAT_BB, &status)) {
        I2C->mode.Register = 0;
        I2C->data_count.Register = 1;
        I2C->slave_address.Bits.addr = slave_address;       /*--- set slave address ---*/

        I2C->mode.Register = (I2C_MOD_EN | I2C_MOD_MST | I2C_MOD_STT | I2C_MOD_STP | I2C_MOD_STB);    

        timeout = i2c_wait_for(I2C_STAT_RRDY, &status);
        /*--- DBG_I2C("read status 0x%x\n", status); ---*/
        if (!timeout && !(status & I2C_STAT_NACK)) {
            *data = I2C->rx_data.Bits.data;
            /*--- DBG_I2C("[i2c_read_byte] data 0x%x from 0x%x\n", *data, slave_address); ---*/
        } else {
            DBG_I2C("[i2c_read_byte] Error status 0x%x\n", status);
            return 1;
        }
    } else
        return 1;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int i2c_write_byte(unsigned char slave_address, unsigned char data) {

	unsigned short status, timeout;

    if (!i2c_wait_for(I2C_STAT_BB, &status)) {
        I2C->mode.Register = 0;
        I2C->data_count.Register = 1;
        I2C->slave_address.Bits.addr = slave_address;       /*--- set slave address ---*/

        I2C->mode.Register = (I2C_MOD_EN | I2C_MOD_MST | I2C_MOD_STT | I2C_MOD_TRX | I2C_MOD_STP | I2C_MOD_STB);    

        timeout = i2c_wait_for(I2C_STAT_XRDY, &status);
        /*--- DBG_I2C("write status 0x%x\n", status); ---*/
        if (!timeout && !(status & I2C_STAT_NACK)) {
            I2C->tx_data.Bits.data = data;
            /*--- DBG_I2C("[i2c_write_byte] data 0x%x\n", data); ---*/
        } else {
            DBG_I2C("[i2c_write_byte] Error status 0x%x 0x%x\n", status, timeout);
            return 1;
        }

        timeout = i2c_wait_for(I2C_STAT_XRDY, &status);
        if (timeout || (status & I2C_STAT_NACK)) {
            DBG_I2C("[i2c_write_byte] NACK Error 0x%x\n", data);
            return 1;
        }
    } else
        return 1;
    return 0;
}

