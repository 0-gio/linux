#include <stdio.h>
#include <errno.h>
#include <dlfcn.h>

#include "notify_avmnet.h"


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int main(int argc, char **argv) {
        
    void (*start_selected_tm)( uint32_t transfer_mode, uint32_t broadband_type );
    void (*link_established)( uint32_t transfer_mode, uint32_t broadband_type );
    void (*disable_phy)( uint32_t broadband_type );
    void *dl_handle;

    if ( argc < 2 )
        return -EINVAL;

    dl_handle = dlopen("libnotify_avmnet.so", RTLD_NOW | RTLD_GLOBAL );
    if ( !dl_handle ){
        printf("dlopen did not work\n");
        return -EIO;
    }

    start_selected_tm    = dlsym( dl_handle, "notify_avmnet_hw_start_selected_tm");
    link_established     = dlsym( dl_handle, "notify_avmnet_hw_link_established");
    disable_phy          = dlsym( dl_handle, "notify_avmnet_hw_disable_phy");

    if (strncmp(argv[1], "start_training_atm", sizeof("start_training_atm")) == 0){
        start_selected_tm( TRANSFER_MODE_ATM, BROADBAND_TYPE_DSL );
    }
   
    if (strncmp(argv[1], "start_training_ptm", sizeof("start_training_ptm")) == 0){
        start_selected_tm( TRANSFER_MODE_PTM, BROADBAND_TYPE_DSL );
    }
    
    if (strncmp(argv[1], "start_ata", sizeof("start_ata")) == 0){
        disable_phy( BROADBAND_TYPE_DSL );
    }

    if (strncmp(argv[1], "showtime_ptm", sizeof("showtime")) == 0){
        link_established( TRANSFER_MODE_PTM, BROADBAND_TYPE_DSL );
    }
    
    if (strncmp(argv[1], "showtime_atm", sizeof("showtime")) == 0){
        link_established( TRANSFER_MODE_ATM, BROADBAND_TYPE_DSL );
    }
    
    return 0;
}

