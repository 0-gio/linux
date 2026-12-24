/************************************************************************
 *
 *  link.xn
 *
 *  Linker script
 *
 *  Hinweis: diese Linker script ist zum Debugging gedacht
 *  die Firmware wird in den SDRAM geladen
 *
 *  Die Hardware muss zuvor über den gdb initialisiert werden
 *
 ***********************************************************************/

OUTPUT_ARCH(arm)

#ifndef URLADER_UPDATE 
ENTRY(_start)
#else
ENTRY(init_environment)
#endif

MEMORY
{
#ifndef URLADER_UPDATE
      FLASH   (RX) : ORIGIN = MTD_START_2 + 0x580, LENGTH = 0x400      
      SDRAM   (WX) : ORIGIN = START_ADDR, LENGTH = 0x100000
#else
      SDRAM   (WX) : ORIGIN = 0x15300700, LENGTH = 0x100000
#endif /*--- #ifndef URLADER_UPDATE ---*/
      /*--- IRAM    (WX) : ORIGIN = LOAD_ADDR, LENGTH = 0x1000 - (LOAD_ADDR - 0xA0000000) - 0x80 ---*/
      /*--- IRAM    (WX) : ORIGIN = 0x80000020, LENGTH = 0x1000 - (LOAD_ADDR - 0xA0000000) - 0x80 ---*/
      /*--- IROM    (RX) : ORIGIN = 0xBFC00000, LENGTH = 0x010000 ---*/ 
      /*--- SDRAM   (WX) : ORIGIN = 0x94700700, LENGTH = 0x100000 ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SECTIONS
{
    /*--------------------------------------------------------------------------------------*\
     * sdram
     * read-only Data
    \*--------------------------------------------------------------------------------------*/
    .text_sdram :       /*--- der Code aus text_sdram sollte in 580 Byte passen, liegt also ---*/
    {                   /*--- vor den Configdaten ---*/
        . = ALIGN(8);
        _stext_rom = ABSOLUTE(.);
        _text_sdram_start = ABSOLUTE(.);
#ifndef URLADER_UPDATE
        OBJ_DIR/boot_arm.o(.text)
#endif
#ifdef NDEBUG           /*--- während des DEBUG kann der Bereich frei sein ---*/
        OBJ_DIR/stack_init_arm.o(.text)
        OBJ_DIR/exception_arm.o(.text)
#endif
    }
    > SDRAM = 0xFF

    /*--- an der Adresse 0x20000580 liegen die 1024 Byte Configdaten ---*/
    .config_sdram ADDR (.text_sdram) + 0x580:
    {
        *(.config)
    }
    > SDRAM = 0xFF
        
    .text2_sdram ADDR (.config_sdram) + SIZEOF(.config_sdram): 
    {
#ifndef NDEBUG           /*--- während des DEBUG kann der Bereich frei sein ---*/
        OBJ_DIR/stack_init_arm.o(.text)
        OBJ_DIR/exception_arm.o(.text)
#endif
        OBJ_DIR/fiq_arm.o(.text)
        OBJ_DIR/hw_init_arm.o(.text)
        OBJ_DIR/serial_arm.o(.text)
        OBJ_DIR/tffs.o (.text)
        OBJ_DIR/support.o (.text)
        OBJ_DIR/memory.o (.text)
        OBJ_DIR/arm.o(.text)
        OBJ_DIR/flash_fkt.o (.text)
        OBJ_DIR/printf.o (.text)
        OBJ_DIR/usb_ubik2.o (.text)
        OBJ_DIR/usb_ubik2ep0.o (.text)
        OBJ_DIR/usb_cdcep0data.o (.text)
        OBJ_DIR/usb_cdc.o (.text)
#ifndef URLADER_UPDATE 
        OBJ_DIR/main.o (.text)
        OBJ_DIR/timer.o (.text)
        OBJ_DIR/flash.o (.text)
        OBJ_DIR/shell.o (.text)
        OBJ_DIR/srloader.o (.text)
        OBJ_DIR/queue.o (.text)
        OBJ_DIR/urlader_config.o (.text)
        OBJ_DIR/LzmaDecode.o (.text)
#else
        OBJ_DIR/update.o (.text)
#endif /*--- #ifndef URLADER_UPDATE ---*/ 
        OBJ_DIR/ip.o (.text)
        OBJ_DIR/arp.o (.text)
        OBJ_DIR/tcp.o (.text)
        OBJ_DIR/udp.o (.text)
        OBJ_DIR/icmp.o (.text)
        OBJ_DIR/ftp.o (.text)
        OBJ_DIR/crc32.o (.text)
        *(.text)
        *(.glue_7)
        *(.glue_7t)
        _text_sdram_end = ABSOLUTE(.);
    }
    >SDRAM = 0xff

    .rodata_sdram ADDR (.text2_sdram) + SIZEOF(.text2_sdram):
    {
        . = ALIGN(8);
        _rodata_sdram_start = ABSOLUTE(.);
        OBJ_DIR/hw_init_arm.o(.rodata)
        OBJ_DIR/stack_init_arm.o(.rodata)
        OBJ_DIR/exception_arm.o(.rodata)
        OBJ_DIR/serial_arm.o(.rodata)
        OBJ_DIR/tffs.o (.rodata)
        OBJ_DIR/support.o (.rodata)
        OBJ_DIR/memory.o (.rodata)
        OBJ_DIR/arm.o(.rodata)
        OBJ_DIR/flash_fkt.o (.rodata)
        OBJ_DIR/printf.o (.rodata)
        OBJ_DIR/usb_ubik2.o (.rodata)
        OBJ_DIR/usb_ubik2ep0.o (.rodata)
        OBJ_DIR/usb_cdcep0data.o (.rodata)
        OBJ_DIR/usb_cdc.o (.rodata)
#ifndef URLADER_UPDATE
        OBJ_DIR/main.o (.rodata)
        OBJ_DIR/timer.o (.rodata)
        OBJ_DIR/flash.o (.rodata)
        OBJ_DIR/shell.o (.rodata)
        OBJ_DIR/srloader.o (.rodata)
        OBJ_DIR/queue.o (.rodata)
        OBJ_DIR/urlader_config.o (.rodata)
        OBJ_DIR/LzmaDecode.o (.rodata)
#else
        OBJ_DIR/update.o (.rodata)
#endif /*--- #ifndef URLADER_UPDATE ---*/ 
        OBJ_DIR/ip.o (.rodata)
        OBJ_DIR/arp.o (.rodata)
        OBJ_DIR/tcp.o (.rodata)
        OBJ_DIR/udp.o (.rodata)
        OBJ_DIR/icmp.o (.rodata)
        OBJ_DIR/ftp.o (.rodata)
        OBJ_DIR/crc32.o (.rodata)
        *(.rodata.str1.4)
        . = ALIGN(8);
        _etext_rom = ABSOLUTE(.);	        /*--- End of code and read-only data ---*/
        _rodata_sdram_end = ABSOLUTE(.);
    }
    >SDRAM = 0xFF

    /*------------------------------------------------------------------------------------------*\
     * initialised Data 
    \*------------------------------------------------------------------------------------------*/
    .data_sdram ADDR (.rodata_sdram) + SIZEOF(.rodata_sdram):
    {
        . = ALIGN(8);
        _data_sdram_start = ABSOLUTE(.);
        _sdata = ABSOLUTE(.);
        OBJ_DIR/stack_init_arm.o(.data)
        OBJ_DIR/hw_init_arm.o(.data)
        OBJ_DIR/exception_arm.o(.data)
        OBJ_DIR/serial_arm.o(.data)
        OBJ_DIR/tffs.o (.data)
        OBJ_DIR/support.o (.data)
        OBJ_DIR/memory.o (.data)
        OBJ_DIR/arm.o(.data)
        OBJ_DIR/flash_fkt.o (.data)
        OBJ_DIR/printf.o (.data)
        OBJ_DIR/usb_ubik2.o (.data)
        OBJ_DIR/usb_ubik2ep0.o (.data)
        OBJ_DIR/usb_cdcep0data.o (.data)
        OBJ_DIR/usb_cdc.o (.data)
#ifndef URLADER_UPDATE
        OBJ_DIR/main.o (.data)
        OBJ_DIR/timer.o (.data)
        OBJ_DIR/flash.o (.data)
        OBJ_DIR/shell.o (.data)
        OBJ_DIR/srloader.o (.data)
        OBJ_DIR/urlader_config.o (.data)
        OBJ_DIR/LzmaDecode.o (.data)
#else
        OBJ_DIR/update.o (.data)
#endif /*--- #ifndef URLADER_UPDATE ---*/ 
        OBJ_DIR/ip.o (.data)
        OBJ_DIR/arp.o (.data)
        OBJ_DIR/tcp.o (.data)
        OBJ_DIR/udp.o (.data)
        OBJ_DIR/icmp.o (.data)
        OBJ_DIR/ftp.o (.data)
        OBJ_DIR/crc32.o (.data)
        . = ALIGN(8);
        _gp = ABSOLUTE(. + 0x7ff0);         /*--- Base of small data ---*/
        *(.sdata) 
        . = ALIGN(8);
        _edata  = ABSOLUTE(.);	            /*--- End of initialised data ---*/
        _data_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF

    /*------------------------------------------------------------------------------------------*\
     * Zeroinitialised Data 
    \*------------------------------------------------------------------------------------------*/
    .bss_sdram ADDR (.data_sdram) + SIZEOF(.data_sdram):
    {
        . = ALIGN(8);
        _bss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/stack_init_arm.o(.bss)
        OBJ_DIR/hw_init_arm.o(.bss)
        OBJ_DIR/exception_arm.o(.bss)
        OBJ_DIR/serial_arm.o(.bss)
        OBJ_DIR/tffs.o (.bss)
        OBJ_DIR/support.o (.bss)
        OBJ_DIR/memory.o (.bss)
        OBJ_DIR/arm.o(.bss)
        OBJ_DIR/flash_fkt.o (.bss)
        OBJ_DIR/printf.o (.bss)
        OBJ_DIR/usb_ubik2.o (.bss)
        OBJ_DIR/usb_ubik2ep0.o (.bss)
        OBJ_DIR/usb_cdcep0data.o (.bss)
        OBJ_DIR/usb_cdc.o (.bss)
#ifndef URLADER_UPDATE
        OBJ_DIR/main.o (.bss)
        OBJ_DIR/timer.o (.bss)
        OBJ_DIR/flash.o (.bss)
        OBJ_DIR/shell.o (.bss)
        OBJ_DIR/srloader.o (.bss)
        OBJ_DIR/queue.o (.bss)
        OBJ_DIR/urlader_config.o (.bss)
        OBJ_DIR/LzmaDecode.o (.bss)
#else
        OBJ_DIR/update.o (.bss)
#endif /*--- #ifndef URLADER_UPDATE ---*/ 
        OBJ_DIR/ip.o (.bss)
        OBJ_DIR/arp.o (.bss)
        OBJ_DIR/tcp.o (.bss)
        OBJ_DIR/udp.o (.bss)
        OBJ_DIR/icmp.o (.bss)
        OBJ_DIR/ftp.o (.bss)
        OBJ_DIR/crc32.o (.bss)
        *(COMMON) 
        _bss_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF
 
    .gptab.sdata  : { *(.gptab.data) *(.gptab.sdata) }
    .gptab.sbss : { *(.gptab.bss) *(.gptab.sbss) }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    PROVIDE(RAM_START = _stext_rom);
#ifndef URLADER_UPDATE
    /*--- PROVIDE(END_FLASHFILE = _etext_flash); ---*/
#endif
    PROVIDE(DATA_END  = _edata);
    PROVIDE(DATA_SIZE = _edata - _stext_rom);
    PROVIDE(etext = _etext_rom);
    PROVIDE(sdata = _sdata);
    PROVIDE(edata = _edata);

    PROVIDE(__bss_zerostart = _bss_sdram_start);
    PROVIDE(__bss_zeroend   = _bss_sdram_end);
    PROVIDE(edata = .);
    PROVIDE(end = .);
    
    PROVIDE(_end = .);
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
