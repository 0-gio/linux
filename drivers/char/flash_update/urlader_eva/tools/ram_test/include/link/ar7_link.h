/*------------------------------------------------------------------------------------------*\
 *  link.xn
 *  Linker script
\*------------------------------------------------------------------------------------------*/

OUTPUT_ARCH(mips)

ENTRY(_start)

MEMORY
{
      SDRAM         (WX) : ORIGIN = START_ADDR, LENGTH = 0x200000
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SECTIONS
{
    /*--------------------------------------------------------------------------------------*\
     * sdram
     * read-only Data
    \*--------------------------------------------------------------------------------------*/
    .text_sdram : 
    {
        . = ALIGN(4);
        _stext_rom = ABSOLUTE(.);
        _text_sdram_start = ABSOLUTE(.);
        OBJ_DIR/boot_ar7.o(.text)
        OBJ_DIR/init_ar7.o(.text)
        OBJ_DIR/ar7.o (.text)
        OBJ_DIR/main.o (.text)
        OBJ_DIR/memory.o (.text)
        OBJ_DIR/sio.o (.text)
#if !defined(NDEBUG)
        OBJ_DIR/printf.o (.text)
#endif
        OBJ_DIR/flash_fkt.o (.text)
        _text_sdram_end = ABSOLUTE(.);

        . = ALIGN(4);
        _rodata_sdram_start = ABSOLUTE(.);

        *(.rodata.str1.4)                       /*--- alle Strings aus DebugPrintf usw. hierher ---*/

        OBJ_DIR/init_ar7.o(.rodata)
        OBJ_DIR/ar7.o (.rodata)
        OBJ_DIR/main.o (.rodata)
        OBJ_DIR/memory.o (.rodata)
        OBJ_DIR/sio.o(.rodata)
#if !defined(NDEBUG)
        OBJ_DIR/printf.o(.rodata)
#endif
        OBJ_DIR/flash_fkt.o(.rodata)
        . = ALIGN(4);
        _etext_rom = ABSOLUTE(.);	        /*--- End of code and read-only data ---*/
        _rodata_sdram_end = ABSOLUTE(.);

    /*------------------------------------------------------------------------------------------*\
     * initialised Data 
    \*------------------------------------------------------------------------------------------*/

        _data_sdram_start = ABSOLUTE(.);
        _sdata = ABSOLUTE(.);
        OBJ_DIR/init_ar7.o(.data)
        OBJ_DIR/ar7.o (.data)
        OBJ_DIR/main.o (.data)
        OBJ_DIR/memory.o (.data)
        OBJ_DIR/flash_fkt.o (.data)

        . = ALIGN(4);
        _gp = ABSOLUTE(. + 0x7ff0);         /*--- Base of small data ---*/
        OBJ_DIR/init_ar7.o(.sdata)
        OBJ_DIR/ar7.o (.sdata)
        OBJ_DIR/main.o (.sdata)
        OBJ_DIR/memory.o (.sdata)
        OBJ_DIR/flash_fkt.o (.sdata)
        . = ALIGN(4);
        _edata  = ABSOLUTE(.);	            /*--- End of initialised data ---*/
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
        OBJ_DIR/init_ar7.o(.scommon)
        OBJ_DIR/ar7.o (.scommon)
        OBJ_DIR/main.o (.scommon)
        OBJ_DIR/memory.o (.scommon)
        OBJ_DIR/flash_fkt.o (.scommon)

        OBJ_DIR/init_ar7.o(COMMON)
        OBJ_DIR/ar7.o (COMMON)
        OBJ_DIR/main.o (COMMON)
        OBJ_DIR/memory.o (COMMON)
        OBJ_DIR/flash_fkt.o (COMMON)
        _common_sdram_end = ABSOLUTE(.);
    }
    >SDRAM = 0xFF

    .bss_sdram ADDR (.scommon_sdram) + SIZEOF(.scommon_sdram):
    {
        . = ALIGN(4);
        _bss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_ar7.o(.bss)
        OBJ_DIR/ar7.o (.bss)
        OBJ_DIR/main.o (.bss)
        OBJ_DIR/memory.o (.bss)
        OBJ_DIR/flash_fkt.o (.bss)
        _bss_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF
 
    .sbss_sdram ADDR (.bss_sdram) + SIZEOF(.bss_sdram):
    {
        . = ALIGN(4);
        _sbss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_ar7.o(.sbss)
        OBJ_DIR/ar7.o (.sbss)
        OBJ_DIR/main.o (.sbss)
        OBJ_DIR/memory.o (.sbss)
        OBJ_DIR/flash_fkt.o (.sbss)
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
    PROVIDE(DATA_END  = _edata);
    PROVIDE(DATA_SIZE = _edata - _stext_rom);
    PROVIDE(temp_stack_end = _stack_end_pt);
    PROVIDE(etext = _etext_rom);
    PROVIDE(sdata = _sdata);
    PROVIDE(edata = _edata);
    PROVIDE(sbss = _sbss);
    PROVIDE(ebss = _ebss);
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
