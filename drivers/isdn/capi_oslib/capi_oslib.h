/* SPDX-License-Identifier: GPL-2.0+ */
#ifndef _capi_oslib_h_
#define _capi_oslib_h_

#include "consts.h"
#include "capi_pipe.h"
#include "appl.h"

/**
 */
struct _capi_oslib_open_data {
	struct _capi_oslib_open_data *next;
	struct _capi_oslib_open_data *prev;
	wait_queue_head_t wait_queue;
	struct fown_struct *pf_owner;
	struct fasync_struct *fasync;
	unsigned char put_message_buffer[MAX_CAPI_MESSAGE_SIZE];
	unsigned char get_message_buffer[MAX_CAPI_MESSAGE_SIZE + (sizeof(struct __attribute__ ((packed)) _capi_message)) + 8];
	struct _adr_map *data_buffer;
	struct _adr_b3_ind_data *b3_data; /* max window size * max nccis */

	unsigned int ApplId;
	unsigned int last_error;
	struct capi_pipe *read_pipe;
	enum _capi_source mode;
	/**
	 */
	unsigned int B3BlockSize;
	unsigned int AllocB3BlockSize;
	unsigned int B3WindowSize;
	unsigned int MaxNCCIs;
	unsigned int MessageBufferSize;
};

/**
 */
struct _capi_oslib {
	dev_t         device;
	struct cdev  *cdev;
	struct class *osclass;
	unsigned int  activated;
};

/**
 */
void capi_oslib_scheduler_work_init(void (*scheduler_work_func)(struct work_struct *work));
void capi_oslib_scheduler_work_deinit(void);
int capi_oslib_install_card(struct _stack_init_params *card);
void capi_oslib_remove_card(struct _stack_init_params *card);

#if 0
unsigned long EnterCritical(void);
void LeaveCritical(unsigned long flags);
#else
void EnterCritical(void);
void LeaveCritical(void);
#endif/*--- #else ---*/

/**
 */
void os_enable_scheduler(void);
void os_disable_scheduler(void);


#endif /*--- #ifndef _capi_oslib_h_ ---*/
