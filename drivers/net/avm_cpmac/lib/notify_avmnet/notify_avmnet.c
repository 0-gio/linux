#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>

#include "notify_avmnet.h"

#define DBG_PRINT(format, arg...)   printf("[%s/%d]: " format "\n", __func__, __LINE__, ##arg);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

#define MODULE_NOT_PRESENT 0
#define MODULE_PRESENT     1
#define ERROR             -1
#define MODULE_BUFFER_SIZE 1024
char module_buffer[MODULE_BUFFER_SIZE];

static int check_module_present( const char *module_name ){

    int read_len = 0;
    int fd = open("/proc/modules", O_RDONLY);
    if (fd < 0)
        return ERROR;

    DBG_PRINT( "called module_name=%s", module_name );

    while ( read_len = read(fd, &module_buffer, MODULE_BUFFER_SIZE - 1) ) {
        if (read_len < 0 )
            break;
        module_buffer[read_len] = 0;

        if( strstr(module_buffer, module_name) ){
            close(fd);
            return MODULE_PRESENT;
        }
    }
    close(fd);
    return MODULE_NOT_PRESENT;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
const char *module_list[] = {"ifx_ppa_api_proc", "ifx_ppa_api", "ifxmips_ppa_hal_vr9_e5", "ifxmips_ppa_datapath_vr9_e5", "ifxmips_ppa_hal_vr9_a5", "ifxmips_ppa_datapath_vr9_a5"};

static void unload_all_ppa_modules( void ){
    int i;
    
    DBG_PRINT("called");
    for ( i = 0; i < sizeof(module_list) / sizeof(module_list[0]); i++){
        if ( check_module_present( module_list[i] )) {
            
            DBG_PRINT("%s is loaded", module_list[i] );
            snprintf( module_buffer, MODULE_BUFFER_SIZE - 1, "rmmod %s", module_list[i] );

            DBG_PRINT("run cmd '%s' ", module_buffer );
            system ( module_buffer );
        } else {
            DBG_PRINT("%s not loaded", module_list[i] );
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

void notify_avmnet_hw_start_selected_tm( uint32_t transfer_mode, uint32_t broadband_type ){

    DBG_PRINT("called");
    if (broadband_type != BROADBAND_TYPE_DSL){
        DBG_PRINT("ignoring unknown broadband type: %d", broadband_type);
        return;
    }

    if ( transfer_mode == TRANSFER_MODE_ATM ){
     
        DBG_PRINT("Start Training ATM");
        unload_all_ppa_modules( );
        system("modprobe ifxmips_ppa_datapath_vr9_a5");
    
    } else if( transfer_mode == TRANSFER_MODE_PTM ) {

        DBG_PRINT("Start Training PTM");
        unload_all_ppa_modules( );
        system("modprobe ifxmips_ppa_datapath_vr9_e5");

    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/


void notify_avmnet_hw_link_established( uint32_t transfer_mode, uint32_t broadband_type ) {
    
    DBG_PRINT("called");
    if (broadband_type != BROADBAND_TYPE_DSL){
        DBG_PRINT("ignoring unknown broadband type: %d", broadband_type);
        return;
    }

    if ( transfer_mode == TRANSFER_MODE_ATM ){
     
        DBG_PRINT("Showtime ATM");
        system("modprobe ifxmips_ppa_hal_vr9_a5");
    
    } else if( transfer_mode == TRANSFER_MODE_PTM ) {

        DBG_PRINT("Showtime PTM");
        system("modprobe ifxmips_ppa_hal_vr9_e5");

    }
    
    if (( transfer_mode == TRANSFER_MODE_ATM ) || ( transfer_mode == TRANSFER_MODE_PTM ) ){
        system("modprobe ifx_ppa_api");
        system("modprobe ifx_ppa_api_proc");
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

void notify_avmnet_hw_disable_phy( uint32_t broadband_type ) {
    
    DBG_PRINT("called");
    if (broadband_type != BROADBAND_TYPE_DSL){
        DBG_PRINT("ignoring unknown broadband type: %d", broadband_type);
        return;
    }

    DBG_PRINT("starting AVM ATA Mode");
    unload_all_ppa_modules( );
    system("modprobe ifxmips_ppa_datapath_vr9_e5 ethwan=2 ethwanmask=16"); /*--- 16 == 0x10 == MAC4 == eth0 ---*/
    system("modprobe ifxmips_ppa_hal_vr9_e5");
    system("modprobe ifx_ppa_api");
    system("modprobe ifx_ppa_api_proc");

}

