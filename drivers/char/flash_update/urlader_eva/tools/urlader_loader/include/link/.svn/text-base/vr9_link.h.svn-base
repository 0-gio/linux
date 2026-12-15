/*------------------------------------------------------------------------------------------*\
 *  link.xn
 *  Linker script
\*------------------------------------------------------------------------------------------*/

OUTPUT_ARCH(mips)

ENTRY(_start)

MEMORY
{
      FLASH         (RX) : ORIGIN = MTD_START_2, LENGTH = 0x10000          /*--- der Urlader muss in 64k passen ---*/
      SDRAM         (WX) : ORIGIN = START_ADDR, LENGTH = 0x300000
      SDRAM_LOAD    (WX) : ORIGIN = (START_ADDR + 0x300000), LENGTH = 0x100000
      BOOTRAM       (WX) : ORIGIN = URLADER_BOOT_START_ADDR, LENGTH = 0x200
      TUNERAM       (WX) : ORIGIN = CONFIG_DDR_TUNING_TEXT_BASE, LENGTH = 0x40000
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SECTIONS
{
    .text_flash :
    {
        . = ALIGN(4);
        _stext_flash = ABSOLUTE(.);
#if defined(CFG_BOOT_FROM_NOR)
        OBJ_DIR/init_vr9.o(.text)
        OBJ_DIR/lowlevel_init.o(.text)
        OBJ_DIR/init_vr9.o (.rodata)
        OBJ_DIR/lowlevel_init.o(.rodata)
#endif
        _etext_flash = ABSOLUTE(.);
    }
    > FLASH = 0xff

    /*------------------------------------------------------------------------------------------*\
     * dieser Programmteil wird ins interne RAM geladen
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
     * dieser Programmteil wird in den PPE Speicher geladen
    \*------------------------------------------------------------------------------------------*/
    .text_tuneram :
    {
        . = ALIGN(4);
        _stext_ddrtune = ABSOLUTE(.);
#if defined(CFG_BOOT_FROM_SPI) && defined(NDEBUG)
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
        OBJ_DIR/init_vr9_cache.o(.text)
        OBJ_DIR/cpgmac_vr9.o (.text)
        OBJ_DIR/vr9.o (.text)
        OBJ_DIR/crc32.o (.text)
        OBJ_DIR/main.o (.text)
        *(.piggydata)                       /*--- FW für die PHYs ---*/
        OBJ_DIR/LzmaDecode.o (.text)
#if !defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.text)
        OBJ_DIR/printf.o (.text)
#endif
         _text_sdram_end = ABSOLUTE(.);

        . = ALIGN(4);
        _rodata_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_vr9_cache.o(.rodata)
        OBJ_DIR/cpgmac_vr9.o (.rodata)
        OBJ_DIR/vr9.o (.rodata)
        OBJ_DIR/crc32.o (.rodata)
        OBJ_DIR/main.o (.rodata)
        OBJ_DIR/LzmaDecode.o (.rodata)
#if !defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.rodata)
        OBJ_DIR/printf.o (.rodata)
        *(.rodata.str1.4)                       /*--- alle Strings aus DebugPrintf usw. hierher ---*/
#endif
        . = ALIGN(4);
        _etext_rom = ABSOLUTE(.);	        /*--- End of code and read-only data ---*/
        _rodata_sdram_end = ABSOLUTE(.);

    /*------------------------------------------------------------------------------------------*\
     * initialised Data 
    \*------------------------------------------------------------------------------------------*/

        _data_sdram_start = ABSOLUTE(.);
        _sdata = ABSOLUTE(.);
        OBJ_DIR/init_vr9_cache.o(.data)
        OBJ_DIR/cpgmac_vr9.o (.data)
        OBJ_DIR/vr9.o (.data)
        OBJ_DIR/crc32.o (.data)
        OBJ_DIR/main.o (.data)
        OBJ_DIR/LzmaDecode.o (.data)
#if !defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.data)
        OBJ_DIR/printf.o (.data)
#endif

        . = ALIGN(4);
        _gp = ABSOLUTE(. + 0x7ff0);         /*--- Base of small data ---*/
        OBJ_DIR/init_vr9_cache.o(.sdata)
        OBJ_DIR/cpgmac_vr9.o (.sdata)
        OBJ_DIR/vr9.o (.sdata)
        OBJ_DIR/crc32.o (.sdata)
        OBJ_DIR/main.o (.sdata)
        OBJ_DIR/LzmaDecode.o (.sdata)
#if !defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.sdata)
        OBJ_DIR/printf.o (.sdata)
#endif
        . = ALIGN(4);
        _edata  = ABSOLUTE(.);	            /*--- End of initialised data ---*/
        _data_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF

    /*------------------------------------------------------------------------------------------*\
     * hierhin wird der Code für DDR-Tune kopiert
    \*------------------------------------------------------------------------------------------*/
    .ddr_tune ADDR (.text_sdram) + SIZEOF(.text_sdram):
    {
        _ddrtune_code_start = ABSOLUTE(.);
        . += (_etext_ddrtune - _stext_ddrtune);
    }
    >SDRAM = 0xFF

    /*------------------------------------------------------------------------------------------*\
     * dieser bereich ist leer, wird auch nicht mit ins Image kopiert, einziger Zweck ist
     * Platz im RAM für die Config zu lassen
     * während der Produktion wird ans Ende des pre-urladers die Defaultconfiguration geflasht,
     * die dann von 'copy2ram' mit in den RAM geladen wird und von dort in den richtigen
     * Urlader gepatcht wird
    \*------------------------------------------------------------------------------------------*/
    .config_area ADDR (.ddr_tune) + SIZEOF(.ddr_tune):
    {
        _urlader_config_start = ABSOLUTE(.);
        . += URLADER_CONFIG_SIZE;
    }
    >SDRAM = 0xFF

    /*------------------------------------------------------------------------------------------*\
     * uninitialised Data 
    \*------------------------------------------------------------------------------------------*/
    .scommon_sdram ADDR (.config_area) + SIZEOF(.config_area):
    {
        _sbss = .;                          /*--- set start of bss ---*/
        . = ALIGN(4);
        _common_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_vr9_cache.o(.scommon)
        OBJ_DIR/cpgmac_vr9.o (.scommon)
        OBJ_DIR/vr9.o (.scommon)
        OBJ_DIR/crc32.o (.scommon)
        OBJ_DIR/main.o (.scommon)
        OBJ_DIR/LzmaDecode.o (.scommon)
#if !defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.scommon)
        OBJ_DIR/printf.o (.scommon)
#endif

        OBJ_DIR/init_vr9_cache.o(COMMON)
        OBJ_DIR/cpgmac_vr9.o (COMMON)
        OBJ_DIR/vr9.o (COMMON)
        OBJ_DIR/crc32.o (COMMON)
        OBJ_DIR/main.o (COMMON)
        OBJ_DIR/LzmaDecode.o (COMMON)
#if !defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (COMMON)
        OBJ_DIR/printf.o (COMMON)
#endif
        _common_sdram_end = ABSOLUTE(.);
    }
    >SDRAM = 0xFF

    .bss_sdram ADDR (.scommon_sdram) + SIZEOF(.scommon_sdram):
    {
        . = ALIGN(4);
        _bss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_vr9_cache.o(.bss)
        OBJ_DIR/cpgmac_vr9.o (.bss)
        OBJ_DIR/vr9.o (.bss)
        OBJ_DIR/crc32.o (.bss)
        OBJ_DIR/main.o (.bss)
        OBJ_DIR/LzmaDecode.o (.bss)
#if !defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.bss)
        OBJ_DIR/printf.o (.bss)
#endif
        _bss_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF
 
    .sbss_sdram ADDR (.bss_sdram) + SIZEOF(.bss_sdram):
    {
        . = ALIGN(4);
        _sbss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_vr9_cache.o(.sbss)
        OBJ_DIR/cpgmac_vr9.o (.sbss)
        OBJ_DIR/vr9.o (.sbss)
        OBJ_DIR/crc32.o (.sbss)
        OBJ_DIR/main.o (.sbss)
        OBJ_DIR/LzmaDecode.o (.sbss)
#if !defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.sbss)
        OBJ_DIR/printf.o (.sbss)
#endif
        _sbss_sdram_end = ABSOLUTE(.);
        _ebss = .;
    } 
    >SDRAM = 0xFF

    .stack_sdram ADDR (.sbss_sdram) + SIZEOF(.sbss_sdram):
    {
        _freemem = .;           /* Allocate room for stack */
        . =  ALIGN(4) ;
        . += 0x5000 ;
        _stack_end_pt =  . - 16;
    }
    >SDRAM = 0xFF

    .gptab.sdata  : { *(.gptab.data) *(.gptab.sdata) }
    .gptab.sbss : { *(.gptab.bss) *(.gptab.sbss) }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    PROVIDE(RAM_START = _stext_rom);
    PROVIDE(END_FLASHFILE = _etext_flash);
    PROVIDE(DATA_END  = _urlader_config_start);
    PROVIDE(URLADER_TUNECODE = _ddrtune_code_start);
    PROVIDE(DATA_SIZE = _common_sdram_start - _stext_rom);
    PROVIDE(TUNE_SIZE = _etext_ddrtune - _stext_ddrtune);
    PROVIDE(CODE_SIZE = _edata - _stext_rom);
    PROVIDE(sbss_tune = _sbss_ddrtune);
    PROVIDE(ebss_tune = _ebss_ddrtune);
    PROVIDE(temp_stack_end = _stack_end_pt);
    PROVIDE(etext = _etext_rom);
    PROVIDE(sdata = _sdata);
    PROVIDE(edata = _edata);
    PROVIDE(sbss = _sbss);
    PROVIDE(ebss = _ebss);
    PROVIDE(edata = .);
    PROVIDE(end = .);

    /*------------------------------------------------------------------------------------------*\
    \*------------------------------------------------------------------------------------------*/
    .flash_fkt :
    {
        . = ALIGN(4);
        _start_flash_fkt = ABSOLUTE(.);
        OBJ_DIR/init_flash_vr9.o (.text)
#if defined(CFG_BOOT_FROM_NOR)
        OBJ_DIR/flash_fkt.o (.text)
#else
        OBJ_DIR/vr9_spi.o (.text)
#endif
        OBJ_DIR/exception_mips.o (.text)
#if defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.text)
        OBJ_DIR/printf.o (.text)
#endif
        OBJ_DIR/init_late_vr9.o (.text)

        *(.rodata.str1.4)                       /*--- alle Strings aus DebugPrintf usw. hierher ---*/

        OBJ_DIR/init_flash_vr9.o (.rodata)
#if defined(CFG_BOOT_FROM_NOR)
        OBJ_DIR/flash_fkt.o (.rodata)
#else
        OBJ_DIR/vr9_spi.o (.rodata)
#endif
        OBJ_DIR/exception_mips.o (.rodata)
#if defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.rodata)
        OBJ_DIR/printf.o (.rodata)
#endif
        OBJ_DIR/init_late_vr9.o (.rodata)

        OBJ_DIR/init_flash_vr9.o (.data)
#if defined(CFG_BOOT_FROM_NOR)
        OBJ_DIR/flash_fkt.o (.data)
#else
        OBJ_DIR/vr9_spi.o (.data)
#endif
        OBJ_DIR/exception_mips.o (.data)
#if defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.data)
        OBJ_DIR/printf.o (.data)
#endif
        OBJ_DIR/init_late_vr9.o (.data)

        . = ALIGN(4);
        _gp_load = ABSOLUTE(. + 0x7ff0);        /*--- Base of small data ---*/
#if defined(CFG_BOOT_FROM_NOR)
        OBJ_DIR/flash_fkt.o (.sdata)
#else
        OBJ_DIR/vr9_spi.o(.sdata) 
#endif
        OBJ_DIR/exception_mips.o (.sdata)
#if defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.sdata)
        OBJ_DIR/printf.o (.sdata)
#endif
        OBJ_DIR/init_late_vr9.o (.sdata)
        . = ALIGN(4);                           /*--- HACK!!! hier soll der Retrunframe liegen ---*/
        OBJ_DIR/init_flash_vr9.o (COMMON)       /*--- unglücklicherweise werden Register erst gerettet, dann ---*/
        . = ALIGN(4);                           /*--- COMMON usw. initialisiert, den Returnframe nicht überschreiben! ---*/
        _edata_load  = ABSOLUTE(.);	            /*--- End of initialised data ---*/
    }
    > SDRAM_LOAD = 0xff

    .bss_flash_fkt ADDR (.flash_fkt) + SIZEOF(.flash_fkt):
    {
        /*--- 128k bleiben für den Urlader frei ---*/
        _urlader_start_ = ABSOLUTE(.);          /*--- der Urlader wird ans Ende des bin-files kopiert, also ---*/
        . += (128*1024);                         /*--- genau hierher, von hier können wir ihn flashen ---*/
        _urlader_end_ = ABSOLUTE(.);

        _sbss_load = ABSOLUTE(.);
#if defined(CFG_BOOT_FROM_NOR)
        OBJ_DIR/flash_fkt.o (.scommon)
#else
        OBJ_DIR/vr9_spi.o (.scommon)
#endif
        OBJ_DIR/exception_mips.o (.scommon)
#if defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.scommon)
        OBJ_DIR/printf.o (.scommon)
#endif
        OBJ_DIR/init_late_vr9.o (.scommon)
#if defined(CFG_BOOT_FROM_NOR)
        OBJ_DIR/flash_fkt.o (COMMON)
#else
        OBJ_DIR/vr9_spi.o (COMMON)
#endif
        OBJ_DIR/exception_mips.o (COMMON)
#if defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (COMMON)
        OBJ_DIR/printf.o (COMMON)
#endif
        OBJ_DIR/init_late_vr9.o (COMMON)
#if defined(CFG_BOOT_FROM_NOR)
        OBJ_DIR/flash_fkt.o (.bss)
#else
        OBJ_DIR/vr9_spi.o (.bss)
#endif
        OBJ_DIR/exception_mips.o (.bss)
#if defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.bss)
        OBJ_DIR/printf.o (.bss)
#endif
        OBJ_DIR/init_late_vr9.o (.bss)
#if defined(CFG_BOOT_FROM_NOR)
        OBJ_DIR/flash_fkt.o (.sbss)
#else
        OBJ_DIR/vr9_spi.o (.sbss)
#endif
        OBJ_DIR/exception_mips.o (.sbss)
#if defined(NDEBUG)
        OBJ_DIR/sio_vr9.o (.sbss)
        OBJ_DIR/printf.o (.sbss)
#endif
        OBJ_DIR/init_late_vr9.o (.sbss)

        _ebss_load = ABSOLUTE(.);
        _end_flash_fkt = ABSOLUTE(.);
    }
    > SDRAM_LOAD = 0xff

    .stack_flash_fkt ADDR (.bss_flash_fkt) + SIZEOF(.bss_flash_fkt):
    {
        _freemem_load = .;           /* Allocate room for stack */
        . =  ALIGN(4) ;
        . += 0x5000 ;
    }
    > SDRAM_LOAD = 0xff

    PROVIDE(START_FLASH_FKT = _start_flash_fkt);
    PROVIDE(END_FLASH_FKT = _end_flash_fkt);
    PROVIDE(URLADER_START = _urlader_start_);
    PROVIDE(URLADER_END = _urlader_end_);
    PROVIDE(sbss_load = _sbss_load);
    PROVIDE(ebss_load = _ebss_load);
 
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
    .rel.dyn  : {*(.rel.dyn)}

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
