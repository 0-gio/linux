#ifndef _TAGS_H_
#define _TAGS_H_
    
#define TAG_COMMENT                 '#'
#define TAG_ENTER                   10
#define TAG_CR                      13

#define TAG_VERSION                 "config_version"
#define TAG_EMIF_ASYNC_WAIT         "emif_async_wait"           /*--- 0x40000080 ---*/
#define TAG_EMIF_SDRAM_BANK         "emif_sdram_bank"           /*--- 0x6021 ---*/
#define TAG_EMIF_SDRAM_REFRESH      "emif_sdram_refresh"        /*--- 0x7ab ---*/
#define TAG_EMIF_SDRAM_TIMING       "emif_sdram_timing"         /*--- 0x2215818 ---*/
#define TAG_EMIF_ASYNC_BANK_1       "emif_async_bank_1"         /*--- 0x500581 ---*/
#define TAG_EMIF_ASYNC_BANK_2       "emif_async_bank_2"         /*--- 0x10908700 ---*/
#define TAG_EMIF_ASYNC_BANK_3       "emif_async_bank_3"         /*--- 0x5a62d34 ---*/
#define TAG_EMIF_ASYNC_BANK_4       "emif_async_bank_4"         /*--- 0x5a62d36 ---*/

#define TAG_MTD_0                   "mtd0"     
#define TAG_MTD_1                   "mtd1"
#define TAG_MTD_2                   "mtd2"
#define TAG_MTD_3                   "mtd3"
#define TAG_MTD_4                   "mtd4"
#define TAG_MTD_5                   "mtd5"

#define TAG_SDRAM_SIZE              "sdram_size"
#define TAG_FLASH_SIZE              "flash_size"
#define TAG_FIRMWARE_SYSTEM_CLOCK   "system_clock"
#define TAG_FIRMWARE_MIPS_CLOCK     "mips_clock"

/*--- feature-bits ---*/
#define TAG_FEATURE_INIT            "low_feature_init"          /*--- bit 0 ---*//*--- ist immer gesetzt ---*/
#define TAG_USE_CPMAC_B             "use_cpmac_b"               /*--- bit 1 ---*/
#define TAG_BUFFER_WRITE            "buffer_write"              /*--- bit 2 ---*//*--- wird automatisch gesetzt ---*/
#define TAG_PDEFAULT                "feature_pdefault"          /*--- bit 3 ---*/
#define TAG_XILINX_RESET            "xilinx_reset"              /*--- bit 4 ---*/
#define TAG_ARM926                  "arm926"                    /*--- bit 5 ---*/
#define TAG_PROFI_VOIP              "Profi-VoIP"                /*--- bit 6 ---*/
#define TAG_CPU_QUARZ25             "cpu_quarz25"               /*--- bit 7 ---*/
#define TAG_VLYNQ_BOOT              "vlynq_boot"                /*--- bit 8 ---*//*--- wird automatisch gesetzt ---*/
#define TAG_ARM926_NEW              "arm926_new"                /*--- bit 9 ---*/
#define TAG_FW_CRC                  "fw_crc"                    /*--- bit 10 ---*/
#define TAG_DOUBLE_FW               "double_fw"                 /*--- bit 11 ---*/
#define TAG_IKANOS                  "ikanos"                    /*--- bit 12 ---*//*--- wird automatisch gesetzt ---*/
#define TAG_BIGENDIAN               "bigendian"                 /*--- bit 13 ---*/
#define TAG_NAND_FS                 "nand_fs"                   /*--- bit 14 ---*/

/*--- variable Tags ---*/

struct _integer_tags_ {
    char    *tag;
};

struct _variable_tags_ {
    char    *tag;
    char    token;
};

struct _integer_tags_ low_feature_tags[] = {
    {TAG_FEATURE_INIT},       /*--- dieses Tag muss nicht gesetzt werden es ist immer 1 ---*/
    {TAG_USE_CPMAC_B},
    {TAG_BUFFER_WRITE},
    {TAG_PDEFAULT},
    {TAG_XILINX_RESET},
    {TAG_ARM926},
    {TAG_PROFI_VOIP},
    {TAG_CPU_QUARZ25},
    {TAG_VLYNQ_BOOT},
    {TAG_ARM926_NEW},
    {TAG_FW_CRC},
    {TAG_DOUBLE_FW},
    {TAG_IKANOS},
    {TAG_BIGENDIAN},
    {TAG_NAND_FS},
    {0}
};

struct _integer_tags_ high_feature_tags[] = {
    {0}
};

struct _variable_tags_ variable_tags[] = {
    {0, 0}
};

#endif

