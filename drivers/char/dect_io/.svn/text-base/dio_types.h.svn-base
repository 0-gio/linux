#ifndef _DECT_UICP_TYPES_H_
#define _DECT_UICP_TYPES_H_

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef unsigned char dect_uicp_conn_id_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef struct _dect_uicp_rx_buf {
    struct list_head list;
    unsigned int data_length;   /* following data part */
    unsigned int data_offset;   /* if api read is too small */
    unsigned char data[1];      
} dect_uicp_rx_buf_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef struct _dect_uicp_conn {
    struct list_head list;
    unsigned int ready;
    dect_uicp_conn_id_t conn_id;
    unsigned int call_class;
} dect_uicp_conn_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _dect_uicp_file_open_data {
  struct _dect_uicp_file_open_data *next;
  struct _dect_uicp_file_open_data *prev;
  struct fown_struct *pf_owner;
  struct fasync_struct *fasync;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _dect_uicp_file {
  dev_t         device;
  struct cdev  *cdev;
};

#endif
