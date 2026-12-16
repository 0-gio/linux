/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "hw.h"
#include "main.h"
#include "flash16.h"
#include "shell.h"
#include "urlader_config.h"
#include "queue.h"
#include "ip.h"
#include "errors.h"
#include "memory.h"
#include "timer.h"
#include "target.h"
#include "led.h"
#include "support.h"

#ifndef NDEBUG
#define DEBUG_TIMER
#define DBG_TIMER(args...)    /*--- DebugPrintf(args) ---*/
#else
#define DBG_TIMER(args...)    /*--- DebugPrintf(args) ---*/
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
Queue timer_Queue;                          /*--- wenn wir im Powerdown-Mode sind, nur alle 10ms erhöht ---*/
extern Queue free_Queue;
extern Queue tcp_Queue;
extern Queue eth_Tx_Queue;
extern Queue ftp_Data_Queue;
extern Queue ftp_Cmd_Queue;

extern char Prompt[64];                     /*--- Cmd- Prompt aus main.c ---*/

static unsigned int ErrorCodelocal = 0;
unsigned int ErrorCode = 0;

#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS) || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9) || defined(CONFIG_MIPS_AR7242) || defined(CONFIG_MIPS_AR9344)
static unsigned int timer_value;            /*--- allg. Timer wird jede 1ms erhöht ---*/
static unsigned int ms_count;
void (*_t_set)(unsigned int) = &t_set;
unsigned int (*_t_get)(void) = &t_get;
#endif

/*------------------------------------------------------------------------------------------*\
 * Initialisierung für Timer0 & Timer_Queue
\*------------------------------------------------------------------------------------------*/
void init_timer(void) {

    timer_Queue.head = timer_Queue.tail = NULL;
    timer_Queue.size = 0;
#ifdef QUEUE_NAME
    timer_Queue.name = "timer_Queue";
#endif


#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS) || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9) || defined(CONFIG_MIPS_AR7242) || defined(CONFIG_MIPS_AR9344)
    timer_value = 0;
    ms_count = GetCPU_Clock() / 2000;
#endif
}

/*------------------------------------------------------------------------------------------*\
 * im MIPS wird der interne TIMER genutzt, im AR7 wird ein "richtiger" timer aufgesetzt
\*------------------------------------------------------------------------------------------*/
unsigned int timer_getvalue(void) {

#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS) || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9) || defined(CONFIG_MIPS_AR7242) || defined(CONFIG_MIPS_AR9344)
    unsigned int timer = (*_t_get)();
    unsigned int changed = 0;

    while (timer > ms_count) {
        timer -= ms_count;
        timer_value++;
        changed = 1;
    }
    if (changed == 1) {
        (*_t_set)(timer);
    }
    return timer_value;
#else
    return t_get();
#endif
}

/*------------------------------------------------------------------------------------------*\
 * löscht einen Timer aus der Timer_Queue
\*------------------------------------------------------------------------------------------*/
unsigned int timer_clear(unsigned short type) {
    
    Item  *buffer;
    int i = timer_Queue.size;

    while (i--) {
        buffer = Dequeue_Buffer(&timer_Queue);
        if (buffer) {
            if (buffer->type == type) {
                DBG_TIMER("[timer_clear] 0x%x\n",type);
                Enqueue_Buffer(&free_Queue, buffer);
                return TIMER_SUCCESS;
            } else {
                Enqueue_Buffer(&timer_Queue, buffer);
            }
        }
    }
    return TIMER_IGNORE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void Enqueue_Timer(Queue *DataHandler, unsigned short type, unsigned int timeout) {

    Item    *buffer = Dequeue_Buffer(&free_Queue);

    if (buffer) {
        buffer->DataHandler = DataHandler;
        buffer->type = type;
        buffer->timeout = timeout;
        buffer->dest_Queue = &timer_Queue;      /*--- der Buffer soll in der Timer_Queue bleiben ---*/
        Enqueue_Buffer(&timer_Queue, buffer);
    }
#ifdef DEBUG_QUEUE
    else {
        DebugPrintf("[Enqueue_Timer]<no buffer>\n");
        while (1);
    }
#endif
    return;

}

/*------------------------------------------------------------------------------------------*\
 * ErrorString siehe urlader_config.h
\*------------------------------------------------------------------------------------------*/
const char *ErrorString[] = {
    "FIRMWARE_CHECK_SUM",
    "FIRMWARE_ILLEGAL_CONFIG",
    "no Config - USING Defaultconfig!",
    "IP_NO_ADDRESS found",
    0 
};

void Copy_Error_String(unsigned int new_code) {

    unsigned int idx;
    unsigned int len;

    ErrorCodelocal = new_code;

    idx = ((ErrorCodelocal+1)>>1) - 1;
    len = strlen(ErrorString[idx]) + 1;        /*--- \0 mitkopieren ---*/
    /*--- den Prompt ändern, um Fehler dauerhaft anzuzeigen ---*/
    DebugPrintf("\n<ERROR: %s>\n", ErrorString[idx]);
    memcpy(Prompt, "<ERROR: ", sizeof("<ERROR: "));
    memcpy(Prompt + sizeof("<ERROR: ") - 1, ErrorString[idx], len);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ErrorLoop = 0;
unsigned int timer_Poll(void) {

    Item *buffer;
    unsigned int Status = TIMER_NO_BUFFER;
    unsigned int i = timer_Queue.size;
    unsigned int timer = timer_getvalue();

    /*--- DebugPrintf("[timer_Poll] %d\n", timer); ---*/

    while (i--) {
        buffer = Dequeue_Buffer(&timer_Queue);
        Status = TIMER_IGNORE;
        if (buffer->timeout < timer) {
            Status = TIMER_SUCCESS;
            switch (buffer->type) {
                case TIMER_TCP_TIMEWT:
                case TIMER_TCP_RETRANS:
                    DBG_TIMER("[%s] index %d %d %s", buffer->index, timer, 
                            (buffer->type == TIMER_TCP_RETRANS) ? "<TCP_TIMER>\n" : "<TCP_TIMEWT>\n");
                    buffer->dest_Queue = &tcp_Queue;
                    break;
                case TIMER_START:
                    DBG_TIMER("[%s] start Kernel...\n", __FUNCTION__);
                    /*--- start des Kernels ---*/
                    run_program(0);  /*--- keine Startadresse, der Kernel muss noch geladen werden ---*/
                    buffer->dest_Queue = &free_Queue;
                    break;
                case TIMER_REBOOT:
                    DBG_TIMER("[%s] reboot...\n", __FUNCTION__);
                    reboot();
                    break;
                case TIMER_LED_TOGGLE:
                    DBG_TIMER("[%s] LED_TOGGLE\n", __FUNCTION__);
                    if (!ErrorCode) {
                        led_toggle(POWER_LED);
                        buffer->timeout = timer + 1000;
                    } else {
                        led_set(POWER_LED, LED_OFF);
                        buffer->dest_Queue = &free_Queue;
                        Enqueue_Timer(&timer_Queue, TIMER_LED_ERROR, timer_getvalue() + 750);
                        Copy_Error_String(ErrorCode);
                    }
                    break;
                case TIMER_LED_ERROR:   /*--- Info-Led blinkt ErrorCode mal und macht dann eine Pause ---*/
                    DBG_TIMER("[%s] LED_ERROR\n", __FUNCTION__);
                    {
                        unsigned int timeout = 750;
                        if (ErrorLoop++ == ErrorCode) {
                            timeout <<= 2;
                            ErrorLoop = 0;
                        }
                        led_toggle(INFO_LED);
                        buffer->timeout = timer + timeout;
                        if (ErrorCode != ErrorCodelocal)
                            Copy_Error_String(ErrorCode);
                    }
                    break;
                case TIMER_LED_OFF:
                    DBG_TIMER("[%s] LED_OFF\n", __FUNCTION__);
                    buffer->dest_Queue = &free_Queue;
                    led_set(ALL_LED, LED_OFF);
                    break;
                case TIMER_RUN_PROGRAM:
                    DBG_TIMER("[%s] RUN\n", __FUNCTION__);
                    buffer->dest_Queue = &ftp_Cmd_Queue;
                    break;
                case TIMER_NO_LINK:
                    DBG_TIMER("[%s] NO_LINK\n", __FUNCTION__);
                    cpmac_link_timer();
                    buffer->timeout = timer + AUTO_MDIX_WAIT;
                    break;
             }
        } 
        Enqueue_Buffer(buffer->dest_Queue, buffer);
    }
    return timer_Queue.size;
}

