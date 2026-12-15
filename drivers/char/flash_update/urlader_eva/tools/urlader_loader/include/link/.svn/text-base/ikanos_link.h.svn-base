/*------------------------------------------------------------------------------------------*\
 *  link.xn
 *  Linker script
\*------------------------------------------------------------------------------------------*/

OUTPUT_ARCH(mips)

ENTRY(_start)

MEMORY
{
      FLASH         (RX) : ORIGIN = MTD_START_2, LENGTH = 0x10000          /*--- der Urlader muss in 64k passen ---*/
      SDRAM         (WX) : ORIGIN = START_ADDR, LENGTH = 0x200000
      SDRAM_LOAD    (WX) : ORIGIN = (START_ADDR + 0x20000), LENGTH = 0x100000
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SECTIONS
{
    .text_flash :
    {
        . = ALIGN(4);
        _stext_flash = ABSOLUTE(.);
        OBJ_DIR/boot_ikanos.o(.text)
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
        OBJ_DIR/init_ikanos.o(.text)
        OBJ_DIR/voxemac.o (.text)
        OBJ_DIR/voxemac_seth.o (.text)
        OBJ_DIR/voxemac_simple_eth.o (.text)
        OBJ_DIR/ikanos.o (.text)
        OBJ_DIR/crc32.o (.text)
        OBJ_DIR/main.o (.text)
#if !defined(NDEBUG)
        OBJ_DIR/sio.o (.text)
        OBJ_DIR/printf.o (.text)
#endif
         _text_sdram_end = ABSOLUTE(.);

        . = ALIGN(4);
        _rodata_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_ikanos.o(.rodata)
        OBJ_DIR/voxemac.o (.rodata)
        OBJ_DIR/voxemac_seth.o (.rodata)
        OBJ_DIR/voxemac_simple_eth.o (.rodata)
        OBJ_DIR/ikanos.o (.rodata)
        OBJ_DIR/crc32.o (.rodata)
        OBJ_DIR/main.o (.rodata)
#if !defined(NDEBUG)
        OBJ_DIR/sio.o (.rodata)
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
        OBJ_DIR/init_ikanos.o(.data)
        OBJ_DIR/voxemac.o (.data)
        OBJ_DIR/voxemac_seth.o (.data)
        OBJ_DIR/voxemac_simple_eth.o (.data)
        OBJ_DIR/ikanos.o (.data)
        OBJ_DIR/crc32.o (.data)
        OBJ_DIR/main.o (.data)
#if !defined(NDEBUG)
        OBJ_DIR/sio.o (.data)
        OBJ_DIR/printf.o (.data)
#endif

        . = ALIGN(4);
        _gp = ABSOLUTE(. + 0x7ff0);         /*--- Base of small data ---*/
        OBJ_DIR/init_ikanos.o(.sdata)
        OBJ_DIR/voxemac.o (.sdata)
        OBJ_DIR/voxemac_seth.o (.sdata)
        OBJ_DIR/voxemac_simple_eth.o (.sdata)
        OBJ_DIR/ikanos.o (.sdata)
        OBJ_DIR/crc32.o (.sdata)
        OBJ_DIR/main.o (.sdata)
#if !defined(NDEBUG)
        OBJ_DIR/sio.o (.sdata)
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
        OBJ_DIR/init_ikanos.o(.scommon)
        OBJ_DIR/voxemac.o (.scommon)
        OBJ_DIR/voxemac_seth.o (.scommon)
        OBJ_DIR/voxemac_simple_eth.o (.scommon)
        OBJ_DIR/ikanos.o (.scommon)
        OBJ_DIR/crc32.o (.scommon)
        OBJ_DIR/main.o (.scommon)
#if !defined(NDEBUG)
        OBJ_DIR/sio.o (.scommon)
        OBJ_DIR/printf.o (.scommon)
#endif

        OBJ_DIR/init_ikanos.o(COMMON)
        OBJ_DIR/voxemac.o (COMMON)
        OBJ_DIR/voxemac_seth.o (COMMON)
        OBJ_DIR/voxemac_simple_eth.o (COMMON)
        OBJ_DIR/ikanos.o (COMMON)
        OBJ_DIR/crc32.o (COMMON)
        OBJ_DIR/main.o (COMMON)
#if !defined(NDEBUG)
        OBJ_DIR/sio.o (COMMON)
        OBJ_DIR/printf.o (COMMON)
#endif
        _common_sdram_end = ABSOLUTE(.);
    }
    >SDRAM = 0xFF

    .bss_sdram ADDR (.scommon_sdram) + SIZEOF(.scommon_sdram):
    {
        . = ALIGN(4);
        _bss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_ikanos.o(.bss)
        OBJ_DIR/voxemac.o (.bss)
        OBJ_DIR/voxemac_seth.o (.bss)
        OBJ_DIR/voxemac_simple_eth.o (.bss)
        OBJ_DIR/ikanos.o (.bss)
        OBJ_DIR/crc32.o (.bss)
        OBJ_DIR/main.o (.bss)
#if !defined(NDEBUG)
        OBJ_DIR/sio.o (.bss)
        OBJ_DIR/printf.o (.bss)
#endif
        _bss_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF
 
    .sbss_sdram ADDR (.bss_sdram) + SIZEOF(.bss_sdram):
    {
        . = ALIGN(4);
        _sbss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_ikanos.o(.sbss)
        OBJ_DIR/voxemac.o (.sbss)
        OBJ_DIR/voxemac_seth.o (.sbss)
        OBJ_DIR/voxemac_simple_eth.o (.sbss)
        OBJ_DIR/ikanos.o (.sbss)
        OBJ_DIR/crc32.o (.sbss)
        OBJ_DIR/main.o (.sbss)
#if !defined(NDEBUG)
        OBJ_DIR/sio.o (.sbss)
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
        . += SYS_STACK_SIZE;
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
    PROVIDE(DATA_SIZE = _edata - _stext_rom);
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
        OBJ_DIR/init_flash_ikanos.o (.text)
        OBJ_DIR/flash_fkt.o (.text)
        OBJ_DIR/exception_mips.o (.text)
#if defined(NDEBUG)
        OBJ_DIR/sio.o (.text)
        OBJ_DIR/printf.o (.text)
#endif
        OBJ_DIR/init_late_ikanos.o (.text)

        *(.rodata.str1.4)                       /*--- alle Strings aus DebugPrintf usw. hierher ---*/

        OBJ_DIR/init_flash_ikanos.o (.rodata)
        OBJ_DIR/flash_fkt.o (.rodata)
        OBJ_DIR/exception_mips.o (.rodata)
#if defined(NDEBUG)
        OBJ_DIR/sio.o (.rodata)
        OBJ_DIR/printf.o (.rodata)
#endif
        OBJ_DIR/init_late_ikanos.o (.rodata)

        OBJ_DIR/init_flash_ikanos.o (.data)
        OBJ_DIR/flash_fkt.o (.data)
        OBJ_DIR/exception_mips.o (.data)
#if defined(NDEBUG)
        OBJ_DIR/sio.o (.data)
        OBJ_DIR/printf.o (.data)
#endif
        OBJ_DIR/init_late_ikanos.o (.data)

        . = ALIGN(4);
        _gp_load = ABSOLUTE(. + 0x7ff0);        /*--- Base of small data ---*/
        OBJ_DIR/flash_fkt.o(.sdata) 
        OBJ_DIR/exception_mips.o (.sdata)
#if defined(NDEBUG)
        OBJ_DIR/sio.o (.sdata)
        OBJ_DIR/printf.o (.sdata)
#endif
        OBJ_DIR/init_late_ikanos.o (.sdata)
        . = ALIGN(4);                           /*--- HACK!!! hier soll der Retrunframe liegen ---*/
        OBJ_DIR/init_flash_ikanos.o (COMMON)    /*--- unglücklicherweise werden Register erst gerettet, dann ---*/
        . = ALIGN(4);                           /*--- COMMON usw. initialisiert, den Returnframe nicht überschreiben! ---*/
        _edata_load  = ABSOLUTE(.);	            /*--- End of initialised data ---*/
    }
    > SDRAM_LOAD = 0xff

    .bss_flash_fkt ADDR (.flash_fkt) + SIZEOF(.flash_fkt):
    {
        /*--- 64k bleiben für den Urlader frei ---*/
        _urlader_start_ = ABSOLUTE(.);          /*--- der Urlader wird ans Ende des bin-files kopiert, also ---*/
        . += (128*1024);                         /*--- genau hierher, von hier können wir ihn flashen ---*/
        _urlader_end_ = ABSOLUTE(.);

        _sbss_load = ABSOLUTE(.);
        OBJ_DIR/flash_fkt.o (.scommon)
        OBJ_DIR/exception_mips.o (.scommon)
#if defined(NDEBUG)
        OBJ_DIR/sio.o (.scommon)
        OBJ_DIR/printf.o (.scommon)
#endif
        OBJ_DIR/init_late_ikanos.o (.scommon)

        OBJ_DIR/flash_fkt.o (COMMON)
        OBJ_DIR/exception_mips.o (COMMON)
#if defined(NDEBUG)
        OBJ_DIR/sio.o (COMMON)
        OBJ_DIR/printf.o (COMMON)
#endif
        OBJ_DIR/init_late_ikanos.o (COMMON)

        OBJ_DIR/flash_fkt.o (.bss)
        OBJ_DIR/exception_mips.o (.bss)
#if defined(NDEBUG)
        OBJ_DIR/sio.o (.bss)
        OBJ_DIR/printf.o (.bss)
#endif
        OBJ_DIR/init_late_ikanos.o (.bss)

        OBJ_DIR/flash_fkt.o (.sbss)
        OBJ_DIR/exception_mips.o (.sbss)
#if defined(NDEBUG)
        OBJ_DIR/sio.o (.sbss)
        OBJ_DIR/printf.o (.sbss)
#endif
        OBJ_DIR/init_late_ikanos.o (.sbss)

        _ebss_load = ABSOLUTE(.);
        _end_flash_fkt = ABSOLUTE(.);
    }
    > SDRAM_LOAD = 0xff

    .stack_flash_fkt ADDR (.bss_flash_fkt) + SIZEOF(.bss_flash_fkt):
    {
        _freemem_load = .;           /* Allocate room for stack */
        . =  ALIGN(4) ;
        . += SYS_STACK_SIZE;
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
