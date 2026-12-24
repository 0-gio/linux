#ifndef NOTIFY_AVMNET_H
#define NOTIFY_AVMNET_H

#include <stdint.h>

#define BROADBAND_TYPE_DSL  1

#define TRANSFER_MODE_ATM   1
#define TRANSFER_MODE_PTM   2

void notify_avmnet_hw_start_selected_tm( uint32_t transfer_mode, uint32_t broadband_type );
void notify_avmnet_hw_link_established( uint32_t transfer_mode, uint32_t broadband_type );
void notify_avmnet_hw_disable_phy( uint32_t broadband_type );

#endif /*--- #ifndef NOTIFY_AVMNET_H ---*/
