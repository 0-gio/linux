/*------------------------------------------------------------------------------------------*\
 *  link.xn
 *  Linker script
\*------------------------------------------------------------------------------------------*/

OUTPUT_ARCH(arm)

ENTRY(_start)

MEMORY
{
      SDRAM         (WX) : ORIGIN = START_ADDR, LENGTH = 0x20000
      SDRAM_LOAD    (WX) : ORIGIN = (START_ADDR + 0x20000), LENGTH = 0x100000
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SECTIONS
{
    /*------------------------------------------------------------------------------------------*\
     * sdram read-only Data
    \*------------------------------------------------------------------------------------------*/
    .text_sdram :
    {
        . = ALIGN(4);
        _stext_rom = ABSOLUTE(.);
        OBJ_DIR/boot_arm1176.o(.text)
    }
    > SDRAM = 0xff

    /*--------------------------------------------------------------------------------------*\
     * sdram
     * read-only Data
    \*--------------------------------------------------------------------------------------*/
    .text_sdram : 
    {
        . = ALIGN(4);
        _text_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_arm1176.o(.text)
        OBJ_DIR/arm1176.o (.text)
        OBJ_DIR/cpgmac_puma.o (.text)
        OBJ_DIR/crc32.o (.text)
        OBJ_DIR/main.o (.text)
        *(.glue_7)
        *(.glue_7t)
        _text_sdram_end = ABSOLUTE(.);

        . = ALIGN(4);
        _rodata_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_arm1176.o(.rodata)
        OBJ_DIR/arm1176.o (.rodata)
        OBJ_DIR/cpgmac_puma.o (.rodata)
        OBJ_DIR/crc32.o (.rodata)
        OBJ_DIR/main.o (.rodata)
        . = ALIGN(4);
        _etext_rom = ABSOLUTE(.);	        /*--- End of code and read-only data ---*/
        _rodata_sdram_end = ABSOLUTE(.);

    /*------------------------------------------------------------------------------------------*\
     * initialised Data 
    \*------------------------------------------------------------------------------------------*/

        _data_sdram_start = ABSOLUTE(.);
        _sdata = ABSOLUTE(.);
        OBJ_DIR/init_arm1176.o(.data)
        OBJ_DIR/arm1176.o (.data)
        OBJ_DIR/cpgmac_puma.o (.data)
        OBJ_DIR/crc32.o (.data)
        OBJ_DIR/main.o (.data)

        . = ALIGN(4);
        OBJ_DIR/init_arm1176.o(.sdata)
        OBJ_DIR/arm1176.o (.sdata)
        OBJ_DIR/cpgmac_puma.o (.sdata)
        OBJ_DIR/crc32.o (.sdata)
        OBJ_DIR/main.o (.sdata)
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
        OBJ_DIR/init_arm1176.o(.scommon)
        OBJ_DIR/arm1176.o (.scommon)
        OBJ_DIR/cpgmac_puma.o (.scommon)
        OBJ_DIR/crc32.o (.scommon)
        OBJ_DIR/main.o (.scommon)

        OBJ_DIR/init_arm1176.o(COMMON)
        OBJ_DIR/cpgmac_puma.o (COMMON)
        OBJ_DIR/arm1176.o (COMMON)
        OBJ_DIR/crc32.o (COMMON)
        OBJ_DIR/main.o (COMMON)
        _common_sdram_end = ABSOLUTE(.);
    }
    >SDRAM = 0xFF

    .bss_sdram ADDR (.scommon_sdram) + SIZEOF(.scommon_sdram):
    {
        . = ALIGN(4);
        _bss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_arm1176.o(.bss)
        OBJ_DIR/arm1176.o (.bss)
        OBJ_DIR/cpgmac_puma.o (.bss)
        OBJ_DIR/crc32.o (.bss)
        OBJ_DIR/main.o (.bss)
        _bss_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF
 
    .sbss_sdram ADDR (.bss_sdram) + SIZEOF(.bss_sdram):
    {
        . = ALIGN(4);
        _sbss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_arm1176.o(.sbss)
        OBJ_DIR/arm1176.o (.sbss)
        OBJ_DIR/cpgmac_puma.o (.sbss)
        OBJ_DIR/crc32.o (.sbss)
        OBJ_DIR/main.o (.sbss)
        _sbss_sdram_end = ABSOLUTE(.);
        _ebss = .;
    } 
    >SDRAM = 0xFF

    .stack_sdram ADDR (.sbss_sdram) + SIZEOF(.sbss_sdram):
    {
        . =  ALIGN(4) ;
        __stack_mem = .;           /* Allocate room for stack */
        . += SYS_STACK_SIZE ;
    }
    >SDRAM = 0xFF

    .gptab.sdata  : { *(.gptab.data) *(.gptab.sdata) }
    .gptab.sbss : { *(.gptab.bss) *(.gptab.sbss) }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    PROVIDE(RAM_START = _stext_rom);
    PROVIDE(DATA_END  = _edata);
    PROVIDE(DATA_SIZE = _edata - _stext_rom);
    PROVIDE(stack_mem = __stack_mem);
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
        OBJ_DIR/init_flash_arm1176.o (.text)
        OBJ_DIR/init_late_arm1176.o (.text)
        OBJ_DIR/spi_flash.o (.text)
        OBJ_DIR/exception_arm.o (.text)
        OBJ_DIR/stack_init_arm.o (.text)
        OBJ_DIR/sio.o (.text)
        OBJ_DIR/printf.o (.text)

        *(.rodata.str1.4)                       /*--- alle Strings aus DebugPrintf usw. hierher ---*/
        *(.rodata.str1.1)                       /*--- alle Strings aus DebugPrintf usw. hierher ---*/
        *(.eh_frame)
        *(.text)

        OBJ_DIR/init_late_arm1176.o (.rodata)
        OBJ_DIR/spi_flash.o (.rodata)
        OBJ_DIR/exception_arm.o (.rodata)
        OBJ_DIR/stack_init_arm.o (.rodata)
        OBJ_DIR/sio.o (.rodata)
        OBJ_DIR/printf.o (.rodata)

        OBJ_DIR/spi_flash.o (.data)
        OBJ_DIR/exception_arm.o (.data)
        OBJ_DIR/stack_init_arm.o (.data)
        OBJ_DIR/sio.o (.data)
        OBJ_DIR/printf.o (.data)

        . = ALIGN(4);
        _gp_load = ABSOLUTE(. + 0x7ff0);        /*--- Base of small data ---*/
        OBJ_DIR/spi_flash.o(.sdata) 
        OBJ_DIR/exception_arm.o (.sdata)
        OBJ_DIR/stack_init_arm.o (.sdata)
        OBJ_DIR/sio.o (.sdata)
        OBJ_DIR/printf.o (.sdata)
        . = ALIGN(4);                           /*--- HACK!!! hier soll der Retrunframe liegen ---*/
        OBJ_DIR/init_flash_arm1176.o (COMMON)       /*--- unglücklicherweise werden Register erst gerettet, dann ---*/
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
        OBJ_DIR/spi_flash.o (.scommon)
        OBJ_DIR/exception_arm.o (.scommon)
        OBJ_DIR/stack_init_arm.o (.scommon)
        OBJ_DIR/sio.o (.scommon)
        OBJ_DIR/printf.o (.scommon)

        OBJ_DIR/spi_flash.o (COMMON)
        OBJ_DIR/exception_arm.o (COMMON)
        OBJ_DIR/stack_init_arm.o (COMMON)
        OBJ_DIR/sio.o (COMMON)
        OBJ_DIR/printf.o (COMMON)

        OBJ_DIR/spi_flash.o (.bss)
        OBJ_DIR/exception_arm.o (.bss)
        OBJ_DIR/stack_init_arm.o (.bss)
        OBJ_DIR/sio.o (.bss)
        OBJ_DIR/printf.o (.bss)

        OBJ_DIR/spi_flash.o (.sbss)
        OBJ_DIR/exception_arm.o (.sbss)
        OBJ_DIR/stack_init_arm.o (.sbss)
        OBJ_DIR/sio.o (.sbss)
        OBJ_DIR/printf.o (.sbss)

        _ebss_load = ABSOLUTE(.);
        _end_flash_fkt = ABSOLUTE(.);
    }
    > SDRAM_LOAD = 0xff

    .stack_flash_fkt ADDR (.bss_flash_fkt) + SIZEOF(.bss_flash_fkt):
    {
        . =  ALIGN(4) ;
        _freemem_load = .;           /* Allocate room for stack */
        . += SYS_STACK_SIZE ;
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
