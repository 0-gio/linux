/************************************************************************
 *
 *  link.xn
 *
 *  Linker script
 *
 * wird ein Bootloader über UART in den Davinci geladen stehen nur 14k IRAM
 * zur Verfügung - geladen wird ab Adresse 0x20 (nach den Interruptvectoren)
 * der entry muß größer 0x100 sein -> 0x120
 *
 ***********************************************************************/

OUTPUT_ARCH(arm)

ENTRY(_start)

MEMORY
{
#if defined(ARM_UART_LOADER)
      RAM     (WX) : ORIGIN = 0x00000020, LENGTH = 0x3800           /*--- 14k interner RAM ---*/
      /*--- RAM     (WX) : ORIGIN = 0x80000020, LENGTH = 0x3800 ---*/           /*--- 14k interner RAM ---*/
#else
      FLASH   (RX) : ORIGIN = MTD_START_2 + 0x580, LENGTH = 0x400      
      RAM     (WX) : ORIGIN = START_ADDR, LENGTH = 0x100000         /*--- DDR- RAM ---*/
#endif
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
        OBJ_DIR/boot_arm926.o(.text)
    }
    > RAM = 0xff

    .text2_sdram ADDR (.text_sdram) + SIZEOF(.text_sdram): 
    {
        OBJ_DIR/init_arm926.o(.text)
        OBJ_DIR/arm926.o(.text)
        OBJ_DIR/interrupt_arm926.o(.text)
        OBJ_DIR/exception_arm.o(.text)
        OBJ_DIR/stack_init_arm.o(.text)
        OBJ_DIR/sio_arm926.o(.text)
#ifdef ARM_EXT_C
        OBJ_DIR/srloader.o (.text)
        OBJ_DIR/memory.o (.text)
        OBJ_DIR/printf.o (.text)
        OBJ_DIR/support.o (.text)
#endif
#ifndef ARM_UART_LOADER
        OBJ_DIR/cpmac.o (.text)
        OBJ_DIR/main.o (.text)
        OBJ_DIR/tffs.o (.text)
        OBJ_DIR/timer.o (.text)
        OBJ_DIR/flash_fkt.o (.text)
        OBJ_DIR/flash.o (.text)
        OBJ_DIR/shell.o (.text)
        OBJ_DIR/queue.o (.text)
        OBJ_DIR/urlader_config.o (.text)
        OBJ_DIR/LzmaDecode.o (.text)
        OBJ_DIR/ip.o (.text)
        OBJ_DIR/arp.o (.text)
        OBJ_DIR/tcp.o (.text)
        OBJ_DIR/udp.o (.text)
        OBJ_DIR/icmp.o (.text)
        OBJ_DIR/ftp.o (.text)
        OBJ_DIR/crc32.o (.text)
#endif
        *(.text)                    /*--- für libgcc.a ---*/
        *(.glue_7)
        *(.glue_7t)
        _text_sdram_end = ABSOLUTE(.);
    }
    > RAM = 0xff

    .rodata_sdram ADDR (.text2_sdram) + SIZEOF(.text2_sdram):
    {
        . = ALIGN(4);
        _rodata_sdram_start = ABSOLUTE(.);
        OBJ_DIR/arm926.o(.rodata)
        OBJ_DIR/interrupt_arm926.o(.rodata)
        OBJ_DIR/exception_arm.o(.rodata)
        OBJ_DIR/stack_init_arm.o(.rodata)
        OBJ_DIR/sio_arm926.o(.rodata)
#ifdef ARM_EXT_C
        OBJ_DIR/srloader.o (.rodata)
        OBJ_DIR/memory.o (.rodata)
        OBJ_DIR/printf.o (.rodata)
        OBJ_DIR/support.o (.rodata)
#endif
#ifndef ARM_UART_LOADER
        OBJ_DIR/cpmac.o (.rodata)
        OBJ_DIR/main.o (.rodata)
        OBJ_DIR/tffs.o (.rodata)
        OBJ_DIR/timer.o (.rodata)
        OBJ_DIR/flash_fkt.o (.rodata)
        OBJ_DIR/flash.o (.rodata)
        OBJ_DIR/shell.o (.rodata)
        OBJ_DIR/queue.o (.rodata)
        OBJ_DIR/urlader_config.o (.rodata)
        OBJ_DIR/LzmaDecode.o (.rodata)
        OBJ_DIR/ip.o (.rodata)
        OBJ_DIR/arp.o (.rodata)
        OBJ_DIR/tcp.o (.rodata)
        OBJ_DIR/udp.o (.rodata)
        OBJ_DIR/icmp.o (.rodata)
        OBJ_DIR/ftp.o (.rodata)
        OBJ_DIR/crc32.o (.rodata)
#endif
        *(.rodata.str1.4)
        . = ALIGN(4);
        _etext_rom = ABSOLUTE(.);	        /*--- End of code and read-only data ---*/
        _rodata_sdram_end = ABSOLUTE(.);
    }
    > RAM = 0xff

    /*------------------------------------------------------------------------------------------*\
     * initialised Data 
    \*------------------------------------------------------------------------------------------*/
    .data_sdram ADDR (.rodata_sdram) + SIZEOF(.rodata_sdram):
    {
        . = ALIGN(4);
        _data_sdram_start = ABSOLUTE(.);
        _sdata = ABSOLUTE(.);
        OBJ_DIR/arm926.o(.data)
        OBJ_DIR/interrupt_arm926.o(.data)
        OBJ_DIR/exception_arm.o(.data)
        OBJ_DIR/stack_init_arm.o(.data)
        OBJ_DIR/sio_arm926.o(.data)
#ifdef ARM_EXT_C
        OBJ_DIR/srloader.o (.data)
        OBJ_DIR/printf.o (.data)
        OBJ_DIR/memory.o (.data)
        OBJ_DIR/support.o (.data)
#endif
#ifndef ARM_UART_LOADER
        OBJ_DIR/cpmac.o (.data)
        OBJ_DIR/main.o (.data)
        OBJ_DIR/tffs.o (.data)
        OBJ_DIR/timer.o (.data)
        OBJ_DIR/flash_fkt.o (.data)
        OBJ_DIR/flash.o (.data)
        OBJ_DIR/shell.o (.data)
        OBJ_DIR/urlader_config.o (.data)
        OBJ_DIR/LzmaDecode.o (.data)
        OBJ_DIR/ip.o (.data)
        OBJ_DIR/arp.o (.data)
        OBJ_DIR/tcp.o (.data)
        OBJ_DIR/udp.o (.data)
        OBJ_DIR/icmp.o (.data)
        OBJ_DIR/ftp.o (.data)
        OBJ_DIR/crc32.o (.data)
#endif
        . = ALIGN(4);
        *(.sdata) 
        . = ALIGN(4);
        _edata  = ABSOLUTE(.);	            /*--- End of initialised data ---*/
        _data_sdram_end = ABSOLUTE(.);
    } 
    > RAM = 0xff

    /*------------------------------------------------------------------------------------------*\
     * Zeroinitialised Data 
    \*------------------------------------------------------------------------------------------*/
    .bss_sdram ADDR (.data_sdram) + SIZEOF(.data_sdram):
    {
        . = ALIGN(4);
        _bss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/arm926.o(.bss)
        OBJ_DIR/interrupt_arm926.o(.bss)
        OBJ_DIR/exception_arm.o(.bss)
        OBJ_DIR/stack_init_arm.o(.bss)
        OBJ_DIR/sio_arm926.o(.bss)
#ifdef ARM_EXT_C
        OBJ_DIR/srloader.o (.bss)
        OBJ_DIR/memory.o (.bss)
        OBJ_DIR/printf.o (.bss)
        OBJ_DIR/support.o (.bss)
#endif
#ifndef ARM_UART_LOADER
        OBJ_DIR/cpmac.o (.bss)
        OBJ_DIR/main.o (.bss)
        OBJ_DIR/tffs.o (.bss)
        OBJ_DIR/timer.o (.bss)
        OBJ_DIR/flash_fkt.o (.bss)
        OBJ_DIR/flash.o (.bss)
        OBJ_DIR/shell.o (.bss)
        OBJ_DIR/queue.o (.bss)
        OBJ_DIR/urlader_config.o (.bss)
        OBJ_DIR/LzmaDecode.o (.bss)
        OBJ_DIR/ip.o (.bss)
        OBJ_DIR/arp.o (.bss)
        OBJ_DIR/tcp.o (.bss)
        OBJ_DIR/udp.o (.bss)
        OBJ_DIR/icmp.o (.bss)
        OBJ_DIR/ftp.o (.bss)
        OBJ_DIR/crc32.o (.bss)
#endif
        *(COMMON) 
        _bss_sdram_end = ABSOLUTE(.);
    } 
    > RAM = 0xff

    .gptab.sdata  : { *(.gptab.data) *(.gptab.sdata) }
    .gptab.sbss : { *(.gptab.bss) *(.gptab.sbss) }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    PROVIDE(RAM_START = _stext_rom);
    /*--- PROVIDE(END_FLASHFILE = _etext_flash); ---*/
    PROVIDE(DATA_END  = _edata);
    PROVIDE(DATA_SIZE = _edata - _stext_rom);
    PROVIDE(etext = _etext_rom);
    PROVIDE(sdata = _sdata);
    PROVIDE(edata = _edata);

    PROVIDE(__bss_start = _bss_sdram_start);
    PROVIDE(__bss_end   = _bss_sdram_end);
    PROVIDE(edata = .);
    PROVIDE(end = .);
    
    PROVIDE(__init_begin = _stext_rom);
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
    .comment : { *(.comment) }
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
