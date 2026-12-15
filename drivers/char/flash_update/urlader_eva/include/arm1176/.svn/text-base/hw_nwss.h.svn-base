#ifndef _HW_NWSS_H_
#define _HW_NWSS_H_

/*------------------------------------------------------------------------------------------*\
 * NWSS DMA Register
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
 * Channel Control / Status -> 0x0300A0000
\*------------------------------------------------------------------------------------------*/
union dma_tx_channel_cfg {
    struct __dma_tx_channel_cfg {
        volatile unsigned int  enable       : 1;
        volatile unsigned int  teardown     : 1;
        volatile unsigned int  reserved1429 : 16;
        volatile unsigned int  qmgr         : 2;
        volatile unsigned int  qnum         : 12;
    } Bits;
    volatile unsigned int Register;
};

union dma_rx_channel_cfg {
    struct __dma_rx_channel_cfg {
        volatile unsigned int  enable       : 1;
        volatile unsigned int  teardown     : 1;
        volatile unsigned int  reserved2529 : 5;
        volatile unsigned int  error_handling : 1;
        volatile unsigned int  sop_offset   : 8;
        volatile unsigned int  default_desc_type  : 2;
        volatile unsigned int  default_rq_gmgr  : 2;
        volatile unsigned int  default_rq_qnum  : 12;
    } Bits;
    volatile unsigned int Register;
};

union dma_rx_host_packet_cfg {
    struct __dma_rx_host_packet_cfg {
        volatile unsigned int  reserved3031 : 2;
        volatile unsigned int  fdq1_qmgr : 2;
        volatile unsigned int  fdq1_qnum : 12;
        volatile unsigned int  reserved1415 : 2;
        volatile unsigned int  fdq0_qmgr : 2;
        volatile unsigned int  fdq0_qnum : 12;
    } Bits;
    volatile unsigned int Register;
};

union dma_rx_embedded_packet_A_cfg {
    struct __dma_rx_embedded_packet_cfg {
        volatile unsigned int  fbp3_bmgr : 2;
        volatile unsigned int  reserved29 : 1;
        volatile unsigned int  fbp3_num : 5;
        volatile unsigned int  fbp2_bmgr : 2;
        volatile unsigned int  reserved21 : 1;
        volatile unsigned int  fbp2_num : 5;
        volatile unsigned int  fbp1_bmgr : 2;
        volatile unsigned int  reserved13 : 1;
        volatile unsigned int  fbp1_num : 5;
        volatile unsigned int  fbp0_bmgr : 2;
        volatile unsigned int  reserved4 : 1;
        volatile unsigned int  fbp0_num : 5;
    } Bits;
    volatile unsigned int Register;
};

union dma_rx_embedded_packet_B_cfg {
    struct __dma_rx_embedded_packet_cfg {
        volatile unsigned int  reserved2731 : 5;
        volatile unsigned int  max_slot_cnt : 3;
        volatile unsigned int  reserved1923 : 5;
        volatile unsigned int  slot_offset : 3;
        volatile unsigned int  reserved1415 : 2;
        volatile unsigned int  fdq_qmgr : 2;
        volatile unsigned int  fdq_qnum : 12;
    } Bits;
    volatile unsigned int Register;
};

union dma_rx_monolithic_packet_cfg {
    struct __dma_rx_monolithic_packet_cfg {
        volatile unsigned int  reserved2431 : 8;
        volatile unsigned int  mono_sop_off : 8;
        volatile unsigned int  reserved1415 : 2;
        volatile unsigned int  mono_fdq_qmgr : 2;
        volatile unsigned int  mono_fdq_num : 12;
    } Bits;
    volatile unsigned int Register;
};

    /*--- Zusammenfassung ---*/
struct CPPI_DMA_Channel_Control {
    union dma_tx_channel_cfg            tx_ch_global_ctrl;
    unsigned int                        reserved;
    union dma_rx_channel_cfg            rx_ch_global_ctrl;
    union dma_rx_host_packet_cfg        rx_host_packet_cfg[2];
    union dma_rx_embedded_packet_cfg    rx_embedded_packet_A_cfg;
    union dma_rx_embedded_packet_cfg    rx_embedded_packet_B_cfg;
    union dma_rx_monolithic_packet_cfg  rx_monolithic_packet_cfg;
};

/*------------------------------------------------------------------------------------------*\
 * Global Control -> 0x0300B0000
\*------------------------------------------------------------------------------------------*/
union dma_global_control {
    struct __cppi_dma_global_control {
        volatile unsigned int  reserved     : 3;
        volatile unsigned int  modID        : 14;
        volatile unsigned int  revrtl       : 5;
        volatile unsigned int  revmaj       : 3;
        volatile unsigned int  revmin       : 8;
    } Bits;
    volatile unsigned int Register;
};

union dma_teardown_desc_qctrl {
    struct __cppi_dma_teardown_desc_qctrl {
        volatile unsigned int  reserved     : 18;
        volatile unsigned int  td_desc_qmgr : 2;
        volatile unsigned int  td_desc_qnum : 12;
    } Bits;
    volatile unsigned int Register;
};

/*------------------------------------------------------------------------------------------*\
 * QueueStatus -> 0x03020000
\*------------------------------------------------------------------------------------------*/
union queue_status_A {
    struct __cqueue_status_A {
        volatile unsigned int  reserved1431 : 18;
        volatile unsigned int  entry_count  : 14;
    } Bits;
    volatile unsigned int Register;
};

union queue_status_B {
    struct __cqueue_status_B {
        volatile unsigned int  reserved2831 : 4;
        volatile unsigned int  byte_count  : 28;
    } Bits;
    volatile unsigned int Register;
};

union queue_status_C {
    struct __cqueue_status_C {
        volatile unsigned int  reserved1431 : 18;
        volatile unsigned int  packet_size  : 14;
    } Bits;
    volatile unsigned int Register;
};

struct Queue_Status {
    union queue_status_A
    union queue_status_B
    union queue_status_C
}

/*------------------------------------------------------------------------------------------*\
 * BufferManager -> 0x03068000
\*------------------------------------------------------------------------------------------*/
union buffer_module_revision {
    struct __buffer_module_revision {
        volatile unsigned int  scheme       : 2;
        volatile unsigned int  reserved2829 : 2;
        volatile unsigned int  modID        : 12;
        volatile unsigned int  revrtl       : 5;
        volatile unsigned int  revmaj       : 3;
        volatile unsigned int  revmin       : 8;
    } Bits;
    volatile unsigned int Register;
};

union ref_count_inc {
    struct __ref_count_inc {
        volatile unsigned int  reserved2131 : 10;
        volatile unsigned int  pool_num     : 5;
        volatile unsigned int  reserved415  : 11;
        volatile unsigned int  incr_val     : 4;
    } Bits;
    volatile unsigned int Register;
};

union free_buffer_size {
    struct __buffer_size {
        volatile unsigned int  reserved2231 : 9;
        volatile unsigned int  size         : 22;
    } Bits;
    volatile unsigned int Register;
};

struct _free_buffer_pointer_ {
    volatile unsigned int   pointer;
    union free_buffer_size  size;
};

union  free_buffer_pool_control {
    struct __free_buffer_pool_control {
        volatile unsigned int  enable  : 1;
        volatile unsigned int  reserved2530 : 6;
        volatile unsigned int  refcnt_enable : 1;
        volatile unsigned int  reserved2024 : 5;
        volatile unsigned int  buffer_size : 4;
        volatile unsigned int  reserved415 : 11;
        volatile unsigned int  size : 4;
    } Bits;
    volatile unsigned int Register;
};

struct _free_buffer_base_ {
    volatile unsigned int           base;
    union  free_buffer_pool_control cfg;     
};


    /*--- Zusammenfassung ---*/
struct buffer_manager {
    union buffer_module_revision    revision;
    volatile unsigned int           softreset;
    volatile unsigned int           reserved[(0x28-0x04)/sizeof(unsigned int)];
    union ref_count_inc             rev_count_inc_value;
    volatile unsigned int           rev_count_inc_pointer;
    volatile unsigned int           reserved[(0x100-0x2C)/sizeof(unsigned int)];
    struct _free_buffer_pointer_    free_buffer_pointer[14];
    volatile unsigned int           reserved[(0x600-0x16C)/sizeof(unsigned int)];
    struct _free_buffer_base_       free_buffer_base[14];
};
    
/*------------------------------------------------------------------------------------------*\
 * QueueManager -> 0x0306A000
\*------------------------------------------------------------------------------------------*/
union queue_module_revision {
    struct __module_revision {
        volatile unsigned int  scheme       : 2;
        volatile unsigned int  reserved2829 : 2;
        volatile unsigned int  function     : 12;
        volatile unsigned int  revrtl       : 5;
        volatile unsigned int  revmaj       : 3;
        volatile unsigned int  revcustom    : 2;
        volatile unsigned int  revmin       : 6;
    } Bits;
    volatile unsigned int Register;
};

union queue_diversion {
    struct __queue_diversion {
        volatile unsigned int  head_tail    : 1;
        volatile unsigned int  reserved30   : 1;
        volatile unsigned int  dest_qnum    : 14;
        volatile unsigned int  reserved1415 : 2;
        volatile unsigned int  source_qnum  : 14;
    } Bits;
    volatile unsigned int Register;
};

union free_buffer_starvation {
    struct __queue_starv_count {
        volatile unsigned int fdbq3_starve_cnt : 8; 
        volatile unsigned int fdbq2_starve_cnt : 8; 
        volatile unsigned int fdbq1_starve_cnt : 8; 
        volatile unsigned int fdbq0_starve_cnt : 8; 
    } Bits;
    volatile unsigned int Register;
};

union linking_ram_size {
    struct __linking_ram_size {
        volatile unsigned int  reserved1431 : 18;
        volatile unsigned int  region_size  : 14;
    } Bits;
    volatile unsigned int Register;
};

    /*--- Zusammenfassung ---*/
struct queue_manager {
    union queue_module_revision     revision;
    volatile unsigned int           reserved;
    union queue_diversion           queue_diversion;
    volatile unsigned int           reserved1[(0x20-0x08)/sizeof(unsigned int)];
    union free_buffer_starvation    free_buffer_starvation[4];
    union free_buffer_starvation    free_descriptor_starvation[4];
    volatile unsigned int           reserved2[(0x80-0x3C)/sizeof(unsigned int)];
    volatile unsigned int           linking_ram_base0;
    union linking_ram_size          linking_ram_size0;
    volatile unsigned int           linking_ram_base1;
    volatile unsigned int           reserved3;
    volatile unsigned int           queue_pending[12];
};
 
/*------------------------------------------------------------------------------------------*\
 * DescriptorMemoryCfg -> 0x0306B0000
\*------------------------------------------------------------------------------------------*/
union descriptor_mem_ctrl {
    struct __descriptor_mem_ctrl {
        volatile unsigned int  reserved3031 : 3;
        volatile unsigned int  start_index  : 14;
        volatile unsigned int  reserved1215 : 4;
        volatile unsigned int  desc_size    : 4;
        volatile unsigned int  reserved28   : 7;
        volatile unsigned int  reg_size     : 3;
    } Bits;
    volatile unsigned int Register;
};

struct descriptor_mem_setup {
    volatile unsigned int       base;
    union descriptor_mem_ctrl   control;
};

    /*--- Zusammenfassung ---*/
struct descriptor_memory_setup {
    struct descriptor_mem_setup  descr_mem[];
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
union nwss_status {
    struct __nwss_status {
        volatile unsigned int  soft_status : 24;
        volatile unsigned int  gpr_status : 8;
    } Bits;
    volatile unsigned int Register;
};

struct __nwss_channel_cfg {
    union _tx_A {
        struct __tx_A {
            volatile unsigned int desc_copy_bytecnt : 7;
            volatile unsigned int reserved          : 25;
        } Bits;
        volatile unsigned int Register;
    } tx_A;
    union _tx_B {
        struct __tx_B {
            volatile unsigned int cq_index     : 3;
            volatile unsigned int reserved0    : 5;
            volatile unsigned int packet_type  : 4;
            volatile unsigned int channel_mode : 1;
            volatile unsigned int reserved2    : 3;
            volatile unsigned int tx_endian    : 1;
            volatile unsigned int reserved3    : 13;
            volatile unsigned int teardown     : 1;
            volatile unsigned int enable       : 1;
        } Bits;
        volatile unsigned int Register;
    } tx_B;
    union _rx_A {
        struct __rx_A {
            volatile unsigned int fbq0_index : 2;
            volatile unsigned int reserved0  : 6;
            volatile unsigned int fbq1_index : 2;
            volatile unsigned int reserved1  : 6;
            volatile unsigned int fbq2_index : 2;
            volatile unsigned int reserved2  : 6;
            volatile unsigned int fbq3_index : 2;
            volatile unsigned int reserved3  : 6;
        } Bits;
        volatile unsigned int Register;
    } rx_A;
    union _rx_B {
        struct __rx_B {
            volatile unsigned int rq_index   : 12;
            volatile unsigned int fdp_index  : 1;
            volatile unsigned int reserved0  : 3;
            volatile unsigned int sop_offset : 8;
            volatile unsigned int error_handling : 1;
            volatile unsigned int channel_mode   : 1;
            volatile unsigned int rx_endian  : 1;
            volatile unsigned int reserved1  : 3;
            volatile unsigned int teardown   : 1;
            volatile unsigned int enable     : 1;
        } Bits;
        volatile unsigned int Register;
    } rx_B;
};
    
union nwss_dma_fetch {
    struct __dma_fetch {
        volatile unsigned int channel      : 4;
        volatile unsigned int reserved0    : 20;
        volatile unsigned int fetch_lentgh : 7;
        volatile unsigned int ready        : 1;
    } Bits;
    volatile unsigned int Register;
};

struct __nwss_global_registers {
    volatile unsigned int  ident; 
    volatile unsigned int  reserved0; 
    union nwss_status status_set;
    union nwss_status status_clear;
    union nwss_status int_enable_set;
    union nwss_status int_enable_clear;
    union nwss_status pdsp_enable_set;
    union nwss_status pdsp_enable_clear;
    volatile unsigned int  gp_mailbox[8]; 
};

/*------------------------------------------------------------------------------------------*\
 * Global Register zusammen auf 0x030000000
\*------------------------------------------------------------------------------------------*/
struct ur8_nwss_register {
    struct __nwss_global_registers  global;
    volatile unsigned int           DSP_Register[(0xA000-0x40)/sizeof(unsigned int)];
    struct __nwss_channel_cfg       Channel_Cfg[18];
    volatile unsigned int           reserved[(0xB000-0xA120)/sizeof(unsigned int)];
    volatile unsigned int           TearDown_Array_Pointer;
    volatile unsigned int           TearDown_Array_pSize;
};

/*------------------------------------------------------------------------------------------*\
 * NWSS Queue Manager Register
\*------------------------------------------------------------------------------------------*/
struct __free_buffer_pool {
    volatile unsigned int pointer; 
    volatile unsigned int size; 
};

struct __free_descr_buffer_queue {
    volatile unsigned int pointer; 
    volatile unsigned short reserved; 
    volatile unsigned short buffer_size; 
};

union tx_compl_queue_int_mask {
    struct __tx_completion {
        volatile unsigned int txcq0_int_enable : 1; 
        volatile unsigned int txcq1_int_enable : 1; 
        volatile unsigned int txcq2_int_enable : 1; 
        volatile unsigned int txcq3_int_enable : 1; 
        volatile unsigned int reserved : 28; 
    } Bits;
    volatile unsigned int Register;
};

union rx_compl_queue_int_mask {
    struct __rx_completion {
        volatile unsigned int rxcq0_int_enable : 1; 
        volatile unsigned int rxcq1_int_enable : 1; 
        volatile unsigned int rxcq2_int_enable : 1; 
        volatile unsigned int rxcq3_int_enable : 1; 
        volatile unsigned int rxcq4_int_enable : 1; 
        volatile unsigned int rxcq5_int_enable : 1; 
        volatile unsigned int rxcq6_int_enable : 1; 
        volatile unsigned int rxcq7_int_enable : 1; 
        volatile unsigned int reserved : 24; 
    } Bits;
    volatile unsigned int Register;
};

union compl_queue_end_int {
    struct __completion_end {
        volatile unsigned int cq_num   : 2; 
        volatile unsigned int reserved : 30; 
    } Bits;
    volatile unsigned int Register;
};

union rx_free_buffer_starvation {
    struct __queue_starv_count {
        volatile unsigned int fdbq0_starve_cnt : 8; 
        volatile unsigned int fdbq1_starve_cnt : 8; 
        volatile unsigned int fdbq2_starve_cnt : 8; 
        volatile unsigned int fdbq3_starve_cnt : 8; 
    } Bits;
    volatile unsigned int Register;
};

union revision_field {
    struct __revision {
        volatile unsigned int revmin    :  8;
        volatile unsigned int revmaj    :  3;
        volatile unsigned int revrtl    :  5;
        volatile unsigned int modId     : 14;
        volatile unsigned int reserved  :  2;
    } Bits;
    volatile unsigned int Register;
};

struct __queue_manager_ctrl {
    union tx_compl_queue_int_mask   tx_int_enable_set;
    union tx_compl_queue_int_mask   tx_int_enable_clear;
    union compl_queue_end_int       tx_int_end;
    volatile unsigned int           reserved0[(0x9040-0x900C)/sizeof(unsigned int)];
    union rx_compl_queue_int_mask   rx_int_enable_set;
    union rx_compl_queue_int_mask   rx_int_enable_clear;
    union compl_queue_end_int       rx_int_end;
    volatile unsigned int           reserved1[(0x9050-0x904C)/sizeof(unsigned int)];
    union rx_free_buffer_starvation queue_starvation_count;
    volatile unsigned int           reserved2[(0x9078-0x9054)/sizeof(unsigned int)];
    union revision_field            revision;
    volatile unsigned int           soft_reset;
};

/*------------------------------------------------------------------------------------------*\
 * TX-Queue Register
\*------------------------------------------------------------------------------------------*/
struct __prio0_tx_queue {
    volatile unsigned int channel;
    volatile unsigned int reserved[3];
};

struct __emac_queue {
    volatile unsigned int prio[2];
    volatile unsigned int reserved[2];
};

/*------------------------------------------------------------------------------------------*\
 * Rx-Queue Register
\*------------------------------------------------------------------------------------------*/
struct __rx_prio {
    volatile unsigned int   prio[4];
};

/*------------------------------------------------------------------------------------------*\
 * Queue Manager alle zusammen auf 0x03068000
\*------------------------------------------------------------------------------------------*/
struct ur8_queue_manager {
    volatile unsigned int               reserved0[(0x8010-0x8000)/sizeof(unsigned int)];
    volatile unsigned int               descriptor_reclamation;
    volatile unsigned int               reserved1[(0x8020-0x8014)/sizeof(unsigned int)];
    volatile unsigned int               buffer_reclamation;
    volatile unsigned int               reserved2[(0x8040-0x8024)/sizeof(unsigned int)];
    volatile unsigned int               free_descriptor_pool[16];   /*--- embedded mode ---*/
    volatile unsigned int               reserved3[(0x8100-0x8080)/sizeof(unsigned int)];
    struct __free_buffer_pool           free_buffer_pool[32];       /*--- embedded mode ---*/
    /*--- rx-Free-Descriptor / Buffer Queues ---*/
    struct __free_descr_buffer_queue    free_db_queue[32];          /*--- host mode ---*/
    volatile unsigned int               reserved4[(0x9000-0x8300)/sizeof(unsigned int)];
    /*--- Queue Manager Control ---*/
    union tx_compl_queue_int_mask       tx_int_enable_set;
    union tx_compl_queue_int_mask       tx_int_enable_clear;
    union compl_queue_end_int           tx_int_end;
    volatile unsigned int               reserved5[(0x9040-0x900C)/sizeof(unsigned int)];
    union rx_compl_queue_int_mask       rx_int_enable_set;
    union rx_compl_queue_int_mask       rx_int_enable_clear;
    union compl_queue_end_int           rx_int_end;
    volatile unsigned int               reserved6[(0x9050-0x904C)/sizeof(unsigned int)];
    union rx_free_buffer_starvation     queue_starvation_count;
    volatile unsigned int               reserved7[(0x9078-0x9054)/sizeof(unsigned int)];
    union revision_field                revision;
    volatile unsigned int               soft_reset;
    volatile unsigned int               reserved8[(0xD000-0x9080)/sizeof(unsigned int)];
    /*--- tx-Queues ---*/
    volatile unsigned int               tx_sar_channel0_prio[4];
    struct __prio0_tx_queue             tx_sar_prio0_channel[15];
    struct __emac_queue                 tx_emac[2];
    volatile unsigned int               reserved9[(0xF000-0xD120)/sizeof(unsigned int)];
    /*--- tx-completion Queues ---*/
    volatile unsigned int               tx_completion_queue[4]; 
    volatile unsigned int               reserved10[(0xF800-0xF010)/sizeof(unsigned int)];
    /*--- rx-Queues ---*/
    struct __rx_prio                    rx_queue[8];    /*--- 8*4 Queues ---*/
};



#endif /*--- #ifndef _HW_NWSS_H_ ---*/
