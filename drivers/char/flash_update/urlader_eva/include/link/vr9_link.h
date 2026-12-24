/*------------------------------------------------------------------------------------------*\
 *  link.xn
 *  Linker script
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
 *
 * Memorylayout SPI
 *
 * ------------------------------------------------------------------------------------------
 * | spi-Bootheader | boot_vr9.S | Fill | ConfigI | ConfigII | urlader Code      | ddr_tune |
 * ------------------------------------------------------------------------------------------
 *                  ^                   |< 1020+4>|<- 8192 ->|<-- DATA_SIZE ---->|<tunesize>|
 *                  |                   ^         ^          ^                   ^
 *                  |                 0x580     0x980        |                   0xbe220000 
 *  Linkadressen    0xbf200000                               |
 *                                                           0x81000000 -> default_urlader_config
 *
 * die Größe von Fill wird über ar9_spi_boot mit dem Parameter -a 0x580 gesteuert, damit 
 * wird der Teil aus spi-Bootheader und boot_vr9.S zusammen 0x580 Bytes lang
 * die einzelnen Segmente werden im Makefile aneinanderkopiert
 *
 *
 *------------------------------------------------------------------------------------------
 *
 * Memorylayout NOR
 *
 * -----------------------------------------------------------------
 * |init_vr9.S | ConfigI | ConfigII | urlader Code      | ddr_tune |
 * -----------------------------------------------------------------
 * ^           |< 1020+4>|<- 8192 ->|<-- DATA_SIZE ---->|<tunesize>|
 * |           ^         ^          ^                   ^
 * |         0x580     0x980        |                   0xbe220000
 * |                                |
 * 0x90000000                       0x81000000 -> default_urlader_config
 *
 * die Adresse von ConfigI und ConfigII sind beim booten über NOR in init_vr9.S festgelegt
 *
\*------------------------------------------------------------------------------------------*/

OUTPUT_ARCH(mips)

ENTRY(_start)

MEMORY
{
      FLASH   (RX) : ORIGIN = MTD_START_2, LENGTH = 0x10000                 /*--- der Urlader muss in 128k passen ---*/
      SDRAM   (WX) : ORIGIN = START_ADDR, LENGTH = 0x200000                 /*--- unendlich ;-) ---*/
      BOOTRAM (WX) : ORIGIN = URLADER_BOOT_START_ADDR, LENGTH = 0x200       /*--- ist nur 512 Bytes gross !!! ---*/
      TUNERAM (WX) : ORIGIN = CONFIG_DDR_TUNING_TEXT_BASE, LENGTH = 0x40000 /*--- ??? ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SECTIONS
{
    .text_flash :
    {
        . = ALIGN(4);
        _stext_flash = ABSOLUTE(.);
#if defined(CFG_BOOT_FROM_NOR) && defined(NDEBUG)
        OBJ_DIR/init_vr9.o(.text)
        OBJ_DIR/lowlevel_init.o(.text)
        OBJ_DIR/init_vr9.o (.rodata)
        OBJ_DIR/lowlevel_init.o(.rodata)
#endif
        _etext_flash = ABSOLUTE(.);
    }
    > FLASH = 0xff

    /*------------------------------------------------------------------------------------------*\
     * dieser Programmteil wird ins RAM des USB geladen
    \*------------------------------------------------------------------------------------------*/
    .text_bootram :
    {
        . = ALIGN(4);
        _stext_boot_vr9 = ABSOLUTE(.);
#if defined(CFG_BOOT_FROM_SPI)
        OBJ_DIR/boot_vr9.o(.text)
#endif
        _etext_boot_vr9 = ABSOLUTE(.);
    }
    > BOOTRAM = 0xff

    /*------------------------------------------------------------------------------------------*\
    \*------------------------------------------------------------------------------------------*/
    .text_tuneram :
    {
        . = ALIGN(4);
        _stext_ddrtune = ABSOLUTE(.);
#if defined(CFG_BOOT_FROM_SPI) 
        OBJ_DIR/sys_init_vr9.o (.text)
#endif   /*--- #if defined(CFG_BOOT_FROM_SPI) && defined(NDEBUG) ---*/
        OBJ_DIR/tune_ddr.o (.text)
        OBJ_DIR/tune_ddr.o (.rodata)
        OBJ_DIR/tune_ddr.o (.data)
        OBJ_DIR/tune_ddr.o (.sdata)
        OBJ_DIR/tune_ddr.o (.rodata.str1.4)
        _etext_ddrtune = ABSOLUTE(.);
    }
    > TUNERAM = 0xff

    /*------------------------------------------------------------------------------------------*\
    \*------------------------------------------------------------------------------------------*/
    .bss_tuneram ADDR (.text_tuneram) + SIZEOF(.text_tuneram):
    {
        . = ALIGN(4);
        _sbss_ddrtune = ABSOLUTE(.);
        OBJ_DIR/tune_ddr.o (.scommon)
        OBJ_DIR/tune_ddr.o (COMMON)
        OBJ_DIR/tune_ddr.o (.bss)
        OBJ_DIR/tune_ddr.o (.sbss)
        _ebss_ddrtune = ABSOLUTE(.);

    }
    > TUNERAM = 0xff
    
    /*--------------------------------------------------------------------------------------*\
     * sdram
     * read-only Data
    \*--------------------------------------------------------------------------------------*/
    .text_sdram : 
    {
        . = ALIGN(4);
        _stext_rom = ABSOLUTE(.);
        _text_sdram_start = ABSOLUTE(.);
#if defined(CFG_BOOT_FROM_NOR) && !defined(NDEBUG)
        OBJ_DIR/init_vr9.o(.text)
        OBJ_DIR/lowlevel_init.o(.text)
        OBJ_DIR/init_vr9.o (.rodata)
        OBJ_DIR/lowlevel_init.o(.rodata)
#endif
        *(.piggydata)
        OBJ_DIR/init_vr9_cache.o(.text)
        OBJ_DIR/sio_vr9.o (.text)
        OBJ_DIR/tffs.o (.text)
        OBJ_DIR/support.o (.text)
        OBJ_DIR/memory.o (.text)
        OBJ_DIR/vr9.o (.text)
        OBJ_DIR/printf.o (.text)
        OBJ_DIR/exception_mips.o (.text)
        OBJ_DIR/main.o (.text)
        OBJ_DIR/timer.o (.text)
        OBJ_DIR/flash.o (.text)
        OBJ_DIR/shell.o (.text)
        OBJ_DIR/srloader.o (.text)
        OBJ_DIR/queue.o (.text)
        OBJ_DIR/LzmaDecode.o (.text)
        OBJ_DIR/ip.o (.text)
        OBJ_DIR/arp.o (.text)
        OBJ_DIR/tcp.o (.text)
        OBJ_DIR/udp.o (.text)
        OBJ_DIR/icmp.o (.text)
        OBJ_DIR/ftp.o (.text)
        OBJ_DIR/crc32.o (.text)
        *(.text)
        *(.eh_frame);

        _text_sdram_end = ABSOLUTE(.);

        . = ALIGN(4);
        _rodata_sdram_start = ABSOLUTE(.);
        OBJ_DIR/tffs.o (.rodata)
        OBJ_DIR/support.o (.rodata)
        OBJ_DIR/memory.o (.rodata)
        OBJ_DIR/sio_vr9.o (.rodata)
        OBJ_DIR/vr9.o (.rodata)
        OBJ_DIR/printf.o (.rodata)
        OBJ_DIR/exception_mips.o (.rodata)
        OBJ_DIR/main.o (.rodata)
        OBJ_DIR/timer.o (.rodata)
        OBJ_DIR/flash.o (.rodata)
        OBJ_DIR/shell.o (.rodata)
        OBJ_DIR/srloader.o (.rodata)
        OBJ_DIR/queue.o (.rodata)
        OBJ_DIR/LzmaDecode.o (.rodata)
        OBJ_DIR/ip.o (.rodata)
        OBJ_DIR/arp.o (.rodata)
        OBJ_DIR/tcp.o (.rodata)
        OBJ_DIR/udp.o (.rodata)
        OBJ_DIR/icmp.o (.rodata)
        OBJ_DIR/ftp.o (.rodata)
        OBJ_DIR/crc32.o (.rodata)
        *(.rodata)
        *(.rodata.str1.4)
        . = ALIGN(4);
        _etext_rom = ABSOLUTE(.);	        /*--- End of code and read-only data ---*/
        _rodata_sdram_end = ABSOLUTE(.);

    /*------------------------------------------------------------------------------------------*\
     * initialised Data 
    \*------------------------------------------------------------------------------------------*/

        . = ALIGN(4);
        _data_sdram_start = ABSOLUTE(.);
        _sdata = ABSOLUTE(.);
        OBJ_DIR/tffs.o (.data)
        OBJ_DIR/support.o (.data)
        OBJ_DIR/memory.o (.data)
#if !defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.data)
#endif
        OBJ_DIR/vr9.o (.data)
        OBJ_DIR/printf.o (.data)
        OBJ_DIR/exception_mips.o (.data)
        OBJ_DIR/main.o (.data)
        OBJ_DIR/timer.o (.data)
        OBJ_DIR/flash.o (.data)
        OBJ_DIR/shell.o (.data)
        OBJ_DIR/srloader.o (.data)
        OBJ_DIR/LzmaDecode.o (.data)
        OBJ_DIR/ip.o (.data)
        OBJ_DIR/arp.o (.data)
        OBJ_DIR/tcp.o (.data)
        OBJ_DIR/udp.o (.data)
        OBJ_DIR/icmp.o (.data)
        OBJ_DIR/ftp.o (.data)
        OBJ_DIR/crc32.o (.data)
        *(.data)
        . = ALIGN(4);
        _gp = ABSOLUTE(. + 0x7ff0);         /*--- Base of small data ---*/
        *(.sdata) 
        _edata  = ABSOLUTE(.);
        _data_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF

    /*------------------------------------------------------------------------------------------*\
     * uninitialised Data 
    \*------------------------------------------------------------------------------------------*/
    .scommon_sdram ADDR (.text_sdram) + SIZEOF(.text_sdram):
    {
        _sbss = .;                          /*--- set start of bss ---*/
        . = ALIGN(4);
        _common_sdram_start = ABSOLUTE(.);
        OBJ_DIR/sio_vr9.o (.scommon)
        OBJ_DIR/tffs.o (.scommon)
        OBJ_DIR/support.o (.scommon)
        OBJ_DIR/memory.o (.scommon)
        OBJ_DIR/vr9.o (.scommon)
        OBJ_DIR/printf.o (.scommon)
        OBJ_DIR/exception_mips.o (.scommon)
        OBJ_DIR/main.o (.scommon)
        OBJ_DIR/timer.o (.scommon)
        OBJ_DIR/flash.o (.scommon)
        OBJ_DIR/shell.o (.scommon)
        OBJ_DIR/srloader.o (.scommon)
        OBJ_DIR/queue.o (.scommon)
        OBJ_DIR/LzmaDecode.o (.scommon)
        OBJ_DIR/ip.o (.scommon)
        OBJ_DIR/arp.o (.scommon)
        OBJ_DIR/tcp.o (.scommon)
        OBJ_DIR/udp.o (.scommon)
        OBJ_DIR/icmp.o (.scommon)
        OBJ_DIR/ftp.o (.scommon)
        OBJ_DIR/crc32.o (.scommon)
        *(.scommon)
        *(COMMON)
        _common_sdram_end = ABSOLUTE(.);
    }
    >SDRAM = 0xFF

    .bss_sdram ADDR (.scommon_sdram) + SIZEOF(.scommon_sdram):
    {
        . = ALIGN(4);
        _bss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/sio_vr9.o (.bss)
        OBJ_DIR/tffs.o (.bss)
        OBJ_DIR/support.o (.bss)
        OBJ_DIR/memory.o (.bss)
        OBJ_DIR/vr9.o (.bss)
        OBJ_DIR/printf.o (.bss)
        OBJ_DIR/exception_mips.o (.bss)
        OBJ_DIR/main.o (.bss)
        OBJ_DIR/timer.o (.bss)
        OBJ_DIR/flash.o (.bss)
        OBJ_DIR/shell.o (.bss)
        OBJ_DIR/srloader.o (.bss)
        OBJ_DIR/queue.o (.bss)
        OBJ_DIR/LzmaDecode.o (.bss)
        OBJ_DIR/ip.o (.bss)
        OBJ_DIR/arp.o (.bss)
        OBJ_DIR/tcp.o (.bss)
        OBJ_DIR/udp.o (.bss)
        OBJ_DIR/icmp.o (.bss)
        OBJ_DIR/ftp.o (.bss)
        OBJ_DIR/crc32.o (.bss)
        *(.bss)
        _bss_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF
 
    .sbss_sdram ADDR (.bss_sdram) + SIZEOF(.bss_sdram):
    {
        . = ALIGN(4);
        _sbss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/sio_vr9.o (.sbss)
        OBJ_DIR/tffs.o (.sbss)
        OBJ_DIR/support.o (.sbss)
        OBJ_DIR/memory.o (.sbss)
        OBJ_DIR/vr9.o (.sbss)
        OBJ_DIR/printf.o (.sbss)
        OBJ_DIR/exception_mips.o (.sbss)
        OBJ_DIR/main.o (.sbss)
        OBJ_DIR/timer.o (.sbss)
        OBJ_DIR/flash.o (.sbss)
        OBJ_DIR/shell.o (.sbss)
        OBJ_DIR/srloader.o (.sbss)
        OBJ_DIR/queue.o (.sbss)
        OBJ_DIR/LzmaDecode.o (.sbss)
        OBJ_DIR/ip.o (.sbss)
        OBJ_DIR/arp.o (.sbss)
        OBJ_DIR/tcp.o (.sbss)
        OBJ_DIR/udp.o (.sbss)
        OBJ_DIR/icmp.o (.sbss)
        OBJ_DIR/ftp.o (.sbss)
        OBJ_DIR/crc32.o (.sbss)
        *(.sbss)
        _sbss_sdram_end = ABSOLUTE(.);
        _ebss = .;
    } 
    >SDRAM = 0xFF

    .stack_sdram ADDR (.sbss_sdram) + SIZEOF(.sbss_sdram):
    {
        _freemem = .;           /* Allocate room for stack */
        . =  ALIGN(4) ;
        . += SYS_STACK_SIZE ;
        _stack_end_pt =  . - 16;
    }
    >SDRAM = 0xFF

    .gptab.sdata  : { *(.gptab.data) *(.gptab.sdata) }
    .gptab.sbss : { *(.gptab.bss) *(.gptab.sbss) }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    PROVIDE(FLASH_START = _stext_flash);
    PROVIDE(END_FLASHFILE = _etext_flash);
    PROVIDE(RAM_START = _stext_rom);
    PROVIDE(etext = _etext_rom);
    PROVIDE(DATA_END  = _edata);
    PROVIDE(DATA_SIZE = _edata - _stext_rom);
    PROVIDE(temp_stack_end = _stack_end_pt);
    PROVIDE(sdata = _sdata);
    PROVIDE(edata = _edata);
    PROVIDE(sbss = _sbss);
    PROVIDE(ebss = _ebss);
    PROVIDE(edata = .);
    PROVIDE(TUNE_SIZE = _etext_ddrtune - _stext_ddrtune);
    PROVIDE(stune_drr = _stext_ddrtune);
    PROVIDE(etune_drr = _etext_ddrtune);
    PROVIDE(sbss_tune = _sbss_ddrtune);
    PROVIDE(ebss_tune = _ebss_ddrtune);
    PROVIDE(sBOOT = _stext_boot_vr9);
    PROVIDE(eBOOT = _etext_boot_vr9);
    PROVIDE(end = .);
  
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    /DISCARD/ :
    {
        *(.reginfo)                 /* this section should have no data */
    }

    /*------------------------------------------------------------------------------------------*\
     * This is the MIPS specific mdebug section
    \*------------------------------------------------------------------------------------------*/
    .mdebug : { *(.mdebug) }
    .mdebug.abi32 : {*(.mdebug.abi32)}

    /*--------------------------------------------------------------------------------------*\
     * These are needed for ELF backends which have not yet
     * been converted to the new style linker.
    \*--------------------------------------------------------------------------------------*/
    .stab 0 : { *(.stab) }
    .stabstr 0 : { *(.stabstr) }

    /*--------------------------------------------------------------------------------------*\
     * These must appear regardless of
    \*--------------------------------------------------------------------------------------*/
    .note : { *(.note) }

     /*--------------------------------------------------------------------------------------*\
     * DWARF debug sections.
     * Symbols in the .debug DWARF section are relative to the beginning of the section so we 
     * begin .debug at 0.  It's not clear yet what needs to happen for the others
    \*--------------------------------------------------------------------------------------*/
    .debug          0 : { *(.debug) }
    .debug.abi      0 : { *(.debug.abi) }
    .debug_abbrev   0 : { *(.debug_abbrev) }
    .debug_info     0 : { *(.debug_info) }
    .debug_line     0 : { *(.debug_line) }
    .debug_frame    0 : { *(.debug_frame) }
    .debug_aranges  0 : { *(.debug_aranges) }
    .debug_pubnames 0 : { *(.debug_pubnames) }
    .debug_str      0 : { *(.debug_str) }

    .debug_srcinfo  0 : { *(.debug_srcinfo) }
    .debug_sfnames  0 : { *(.debug_sfnames) }
    .line           0 : { *(.line) }

}
