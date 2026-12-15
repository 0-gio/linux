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
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SECTIONS
{
    .text_flash :
    {
        . = ALIGN(4);
        _stext_flash = ABSOLUTE(.);
        OBJ_DIR/init_virian.o(.text)
        OBJ_DIR/lowlevel_init.o(.text)
        OBJ_DIR/mem.o(.text)
        OBJ_DIR/mem.o(.rodata)
        _etext_flash = ABSOLUTE(.);
    }
    > FLASH = 0xff

    /*--------------------------------------------------------------------------------------*\
     * sdram
     * read-only Data
    \*--------------------------------------------------------------------------------------*/
    .text_sdram : 
    {
        . = ALIGN(4);
        _stext_rom = ABSOLUTE(.);
        _text_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_virian_cache.o(.text)
        OBJ_DIR/cpgmac.o (.text)
        OBJ_DIR/virian.o (.text)
        OBJ_DIR/crc32.o (.text)
        OBJ_DIR/main.o (.text)
#if !defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.text)
        OBJ_DIR/printf.o (.text)
#endif
         _text_sdram_end = ABSOLUTE(.);

        . = ALIGN(4);
        _rodata_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_virian.o(.rodata)
        OBJ_DIR/init_virian_cache.o(.rodata)
        OBJ_DIR/cpgmac.o (.rodata)
        OBJ_DIR/virian.o (.rodata)
        OBJ_DIR/crc32.o (.rodata)
        OBJ_DIR/main.o (.rodata)
#if !defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.rodata)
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
        OBJ_DIR/init_virian.o(.data)
        OBJ_DIR/init_virian_cache.o(.data)
        OBJ_DIR/cpgmac.o (.data)
        OBJ_DIR/virian.o (.data)
        OBJ_DIR/crc32.o (.data)
        OBJ_DIR/main.o (.data)
#if !defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.data)
        OBJ_DIR/printf.o (.data)
#endif

        . = ALIGN(4);
        _gp = ABSOLUTE(. + 0x7ff0);         /*--- Base of small data ---*/
        OBJ_DIR/init_virian.o(.sdata)
        OBJ_DIR/init_virian_cache.o(.sdata)
        OBJ_DIR/cpgmac.o (.sdata)
        OBJ_DIR/virian.o (.sdata)
        OBJ_DIR/crc32.o (.sdata)
        OBJ_DIR/main.o (.sdata)
#if !defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.sdata)
        OBJ_DIR/printf.o (.sdata)
#endif
        . = ALIGN(4);
        _edata  = ABSOLUTE(.);	            /*--- End of initialised data ---*/
        _data_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF

    /*------------------------------------------------------------------------------------------*\
     * dieser bereich ist leer, wird auch nicht mit ins Image kopiert, einziger Zweck ist
     * Platz im RAM für die Config zu lassen
     * während der Produktion wird ans Ende des pre-urladers die Defaultconfiguration geflasht,
     * die dann von 'copy2ram' mit in den RAM geladen wird und von dort in den richtigen
     * Urlader gepatcht wird
    \*------------------------------------------------------------------------------------------*/
    .config_area ADDR (.text_sdram) + SIZEOF(.text_sdram):
    {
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
        OBJ_DIR/init_virian.o(.scommon)
        OBJ_DIR/init_virian_cache.o(.scommon)
        OBJ_DIR/cpgmac.o (.scommon)
        OBJ_DIR/virian.o (.scommon)
        OBJ_DIR/crc32.o (.scommon)
        OBJ_DIR/main.o (.scommon)
#if !defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.scommon)
        OBJ_DIR/printf.o (.scommon)
#endif

        OBJ_DIR/init_virian.o(COMMON)
        OBJ_DIR/init_virian_cache.o(COMMON)
        OBJ_DIR/cpgmac.o (COMMON)
        OBJ_DIR/virian.o (COMMON)
        OBJ_DIR/crc32.o (COMMON)
        OBJ_DIR/main.o (COMMON)
#if !defined(NDEBUG)
        OBJ_DIR/sio_virian.o (COMMON)
        OBJ_DIR/printf.o (COMMON)
#endif
        _common_sdram_end = ABSOLUTE(.);
    }
    >SDRAM = 0xFF

    .bss_sdram ADDR (.scommon_sdram) + SIZEOF(.scommon_sdram):
    {
        . = ALIGN(4);
        _bss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_virian.o(.bss)
        OBJ_DIR/init_virian_cache.o(.bss)
        OBJ_DIR/cpgmac.o (.bss)
        OBJ_DIR/virian.o (.bss)
        OBJ_DIR/crc32.o (.bss)
        OBJ_DIR/main.o (.bss)
#if !defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.bss)
        OBJ_DIR/printf.o (.bss)
#endif
        _bss_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF
 
    .sbss_sdram ADDR (.bss_sdram) + SIZEOF(.bss_sdram):
    {
        . = ALIGN(4);
        _sbss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_virian.o(.sbss)
        OBJ_DIR/init_virian_cache.o(.sbss)
        OBJ_DIR/cpgmac.o (.sbss)
        OBJ_DIR/virian.o (.sbss)
        OBJ_DIR/crc32.o (.sbss)
        OBJ_DIR/main.o (.sbss)
#if !defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.sbss)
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
    PROVIDE(DATA_END  = _edata);
    PROVIDE(DATA_SIZE = _common_sdram_start - _stext_rom);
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
        OBJ_DIR/init_flash_virian.o (.text)
        OBJ_DIR/ar7240_flash.o (.text)
        OBJ_DIR/exception_mips.o (.text)
#if defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.text)
        OBJ_DIR/printf.o (.text)
#endif
        OBJ_DIR/init_late_virian.o (.text)

        *(.rodata.str1.4)                       /*--- alle Strings aus DebugPrintf usw. hierher ---*/

        OBJ_DIR/init_flash_virian.o (.rodata)
        OBJ_DIR/ar7240_flash.o (.rodata)
        OBJ_DIR/exception_mips.o (.rodata)
#if defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.rodata)
        OBJ_DIR/printf.o (.rodata)
#endif
        OBJ_DIR/init_late_virian.o (.rodata)

        OBJ_DIR/init_flash_virian.o (.data)
        OBJ_DIR/ar7240_flash.o (.data)
        OBJ_DIR/exception_mips.o (.data)
#if defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.data)
        OBJ_DIR/printf.o (.data)
#endif
        OBJ_DIR/init_late_virian.o (.data)

        . = ALIGN(4);
        _gp_load = ABSOLUTE(. + 0x7ff0);        /*--- Base of small data ---*/
        OBJ_DIR/ar7240_flash.o(.sdata) 
        OBJ_DIR/exception_mips.o (.sdata)
#if defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.sdata)
        OBJ_DIR/printf.o (.sdata)
#endif
        OBJ_DIR/init_late_virian.o (.sdata)
        . = ALIGN(4);                           /*--- HACK!!! hier soll der Retrunframe liegen ---*/
        OBJ_DIR/init_flash_virian.o (COMMON)       /*--- unglücklicherweise werden Register erst gerettet, dann ---*/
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
        OBJ_DIR/ar7240_flash.o (.scommon)
        OBJ_DIR/exception_mips.o (.scommon)
#if defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.scommon)
        OBJ_DIR/printf.o (.scommon)
#endif
        OBJ_DIR/init_late_virian.o (.scommon)

        OBJ_DIR/ar7240_flash.o (COMMON)
        OBJ_DIR/exception_mips.o (COMMON)
#if defined(NDEBUG)
        OBJ_DIR/sio_virian.o (COMMON)
        OBJ_DIR/printf.o (COMMON)
#endif
        OBJ_DIR/init_late_virian.o (COMMON)

        OBJ_DIR/ar7240_flash.o (.bss)
        OBJ_DIR/exception_mips.o (.bss)
#if defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.bss)
        OBJ_DIR/printf.o (.bss)
#endif
        OBJ_DIR/init_late_virian.o (.bss)

        OBJ_DIR/ar7240_flash.o (.sbss)
        OBJ_DIR/exception_mips.o (.sbss)
#if defined(NDEBUG)
        OBJ_DIR/sio_virian.o (.sbss)
        OBJ_DIR/printf.o (.sbss)
#endif
        OBJ_DIR/init_late_virian.o (.sbss)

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
