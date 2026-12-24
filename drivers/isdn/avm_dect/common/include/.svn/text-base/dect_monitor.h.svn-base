#ifndef DECT_MONITOR_H
#define DECT_MONITOR_H

typedef struct 
{
    unsigned short primitive;
    monitor_conn_status_req_t data;
} ___linux_packed___ monitor_drv_stub_conn_status_req_t;

typedef struct 
{
    unsigned short primitive;
    monitor_conn_status_cfm_t data;
} ___linux_packed___ monitor_drv_stub_conn_status_cfm_t;

typedef struct 
{
    unsigned short primitive;
    monitor_testmode_req_t data;
} ___linux_packed___ monitor_drv_stub_testmode_req_t;

typedef struct 
{
    unsigned short primitive;
    monitor_testmode_cfm_t data;
} ___linux_packed___ monitor_drv_stub_testmode_cfm_t;

typedef struct 
{
    unsigned short primitive;
} ___linux_packed___ monitor_drv_stub_dect_status_req_t;

typedef struct 
{
    unsigned short primitive;
    monitor_dect_status_cfm_t data;
} ___linux_packed___ monitor_drv_stub_dect_status_cfm_t;

#define MONITOR_OFF_INTERVAL 0

typedef struct 
{
    monitor_type_id_t type_id;             /* contains length of data in upper byte */ 
    unsigned char data[0];
} ___linux_packed___ monitor_info_t;

void dect_mon_print( void );
void dect_mon_testmode_req( monitor_testmode_req_t *p_data );
void api_monitor_testmode_cfm( monitor_testmode_cfm_t *p_data );
void dect_mon_conn_status_req( monitor_conn_status_req_t *p_data );
void api_monitor_conn_status_cfm( monitor_conn_status_cfm_t *p_data );
void dect_mon_dect_status_req( void );
void dect_mon_dect_status_cfm( monitor_dect_status_cfm_t *p_data );

#ifndef NDEBUG 
void dect_mon_testcmds( char *p_cmd );
#endif
#define DECT_INT16_MAX 0x7fff
#define DECT_INT16_MIN (-DECT_INT16_MAX - 1)
#endif
