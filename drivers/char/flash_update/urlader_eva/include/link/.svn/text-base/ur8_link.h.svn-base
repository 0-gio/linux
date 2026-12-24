/*------------------------------------------------------------------------------------------*\
 *  link.xn
 *  Linker script
\*------------------------------------------------------------------------------------------*/

OUTPUT_ARCH(mips)

ENTRY(_start)

MEMORY
{
      FLASH   (RX) : ORIGIN = MTD_START_2, LENGTH = 0x10000          /*--- der Urlader muss in 64k passen ---*/
      SDRAM   (WX) : ORIGIN = START_ADDR, LENGTH = 0x100000
      IRAM    (WX) : ORIGIN = LOAD_ADDR,  LENGTH = 0x1000 
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
SECTIONS
{
    .startup_iram :
    {
        . = ALIGN(4);
        _stext_iram = ABSOLUTE(.);
#if defined(NDEBUG) && defined(EEPROM)
        OBJ_DIR/boot_ur8.o(.startup)
        OBJ_DIR/init_ur8.o(.startup)
        OBJ_DIR/i2c.o(.text)
        OBJ_DIR/sio_ar7.o(.startup)
        OBJ_DIR/ur8.o(.startup)
        OBJ_DIR/main.o (.startup)
        OBJ_DIR/i2c.o (.data)
        OBJ_DIR/sio_ar7.o (.data)
        OBJ_DIR/i2c.o (.rodata)
        OBJ_DIR/sio_ar7.o (.rodata)
#endif
        _etext_iram = ABSOLUTE(.);
    }
    > IRAM = 0xff

    .text_flash :
    {
        . = ALIGN(4);
        _stext_flash = ABSOLUTE(.);
#if defined(NDEBUG) && !defined(EEPROM)
        OBJ_DIR/boot_ur8.o(.text)
#endif
        _etext_flash = ABSOLUTE(.);
    }
#if defined(USE_SPI)
    > IRAM = 0xff
#else
    > FLASH = 0xff
#endif

    /*--------------------------------------------------------------------------------------*\
     * sdram
     * read-only Data
    \*--------------------------------------------------------------------------------------*/
    .text_sdram : 
    {
        . = ALIGN(4);
        _stext_rom = ABSOLUTE(.);
        _text_sdram_start = ABSOLUTE(.);
#if defined(EEPROM)
#if !defined(NDEBUG) 
        OBJ_DIR/boot_ur8.o(.startup)
        OBJ_DIR/init_ur8.o(.startup)
        OBJ_DIR/i2c.o(.text)
        OBJ_DIR/sio_ar7.o(.startup)
        OBJ_DIR/ur8.o(.startup)
        OBJ_DIR/main.o (.startup)
        OBJ_DIR/i2c.o (.data)
        OBJ_DIR/i2c.o (.rodata)
        _etext_iram = ABSOLUTE(.);
#endif /*--- #if !defined(NDEBUG) ---*/ 
        OBJ_DIR/boot_ur8.o(.text)
#endif /*--- #if defined(EEPROM) ---*/
#if !defined(NDEBUG)
        OBJ_DIR/boot_ur8.o(.text)
#endif /*--- #if !defined(NDEBUG) ---*/
        OBJ_DIR/init_ur8.o (.text)
        OBJ_DIR/sio_ar7.o (.text)
#if !defined(EEPROM)
        /*--- OBJ_DIR/vlynq.o (.text) ---*/
#endif
        OBJ_DIR/tffs.o (.text)
        OBJ_DIR/support.o (.text)
        OBJ_DIR/memory.o (.text)
        OBJ_DIR/ur8.o (.text)
#if defined(USE_SPI)
        OBJ_DIR/spi.o (.text)
#else
        OBJ_DIR/flash_fkt.o (.text)
#endif
        OBJ_DIR/printf.o (.text)
        OBJ_DIR/exception_ar7.o (.text)
        OBJ_DIR/main.o (.text)
        OBJ_DIR/timer.o (.text)
        OBJ_DIR/flash.o (.text)
        OBJ_DIR/shell.o (.text)
        OBJ_DIR/srloader.o (.text)
        OBJ_DIR/queue.o (.text)
#if defined(EEPROM)
        OBJ_DIR/urlader_config.o (.text)
#else
#if !defined(NDEBUG)
        OBJ_DIR/urlader_config.o (.text)
#endif
#endif
        OBJ_DIR/LzmaDecode.o (.text)
        OBJ_DIR/cpgmac_f.o (.text)
        OBJ_DIR/ip.o (.text)
        OBJ_DIR/arp.o (.text)
        OBJ_DIR/tcp.o (.text)
        OBJ_DIR/udp.o (.text)
        OBJ_DIR/icmp.o (.text)
        OBJ_DIR/ftp.o (.text)
        OBJ_DIR/crc32.o (.text)
        _text_sdram_end = ABSOLUTE(.);

        . = ALIGN(4);
        _rodata_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_ur8.o (.rodata)
        OBJ_DIR/tffs.o (.rodata)
        OBJ_DIR/support.o (.rodata)
        OBJ_DIR/memory.o (.rodata)
#if !defined(NDEBUG) || !defined(EEPROM)
        OBJ_DIR/sio_ar7.o (.rodata)
#endif
#if !defined(EEPROM)
        /*--- OBJ_DIR/vlynq.o (.rodata) ---*/
#endif
        OBJ_DIR/ur8.o (.rodata)
#if defined(USE_SPI)
        OBJ_DIR/spi.o (.rodata)
#else
        OBJ_DIR/flash_fkt.o (.rodata)
#endif
        OBJ_DIR/printf.o (.rodata)
        OBJ_DIR/exception_ar7.o (.rodata)
        OBJ_DIR/main.o (.rodata)
        OBJ_DIR/timer.o (.rodata)
        OBJ_DIR/flash.o (.rodata)
        OBJ_DIR/shell.o (.rodata)
        OBJ_DIR/srloader.o (.rodata)
        OBJ_DIR/queue.o (.rodata)
#if defined(EEPROM)
        OBJ_DIR/urlader_config.o (.rodata)
#else
#if !defined(NDEBUG)
        OBJ_DIR/urlader_config.o (.rodata)
#endif
#endif
        OBJ_DIR/LzmaDecode.o (.rodata)
        OBJ_DIR/cpgmac_f.o (.rodata)
        OBJ_DIR/ip.o (.rodata)
        OBJ_DIR/arp.o (.rodata)
        OBJ_DIR/tcp.o (.rodata)
        OBJ_DIR/udp.o (.rodata)
        OBJ_DIR/icmp.o (.rodata)
        OBJ_DIR/ftp.o (.rodata)
        OBJ_DIR/crc32.o (.rodata)
        *(.rodata.str1.4)
        . = ALIGN(4);
        _etext_rom = ABSOLUTE(.);	        /*--- End of code and read-only data ---*/
        _rodata_sdram_end = ABSOLUTE(.);

    /*------------------------------------------------------------------------------------------*\
     * initialised Data 
    \*------------------------------------------------------------------------------------------*/

        _data_sdram_start = ABSOLUTE(.);
        _sdata = ABSOLUTE(.);
        OBJ_DIR/init_ur8.o (.data)
        OBJ_DIR/tffs.o (.data)
        OBJ_DIR/support.o (.data)
        OBJ_DIR/memory.o (.data)
#if !defined(NDEBUG) || !defined(EEPROM)
        OBJ_DIR/sio_ar7.o (.data)
#endif
#if !defined(EEPROM)
        /*--- OBJ_DIR/vlynq.o (.data) ---*/
#endif
        OBJ_DIR/ur8.o (.data)
#if defined(USE_SPI)
        OBJ_DIR/spi.o (.data)
#else
        OBJ_DIR/flash_fkt.o (.data)
#endif
        OBJ_DIR/printf.o (.data)
        OBJ_DIR/exception_ar7.o (.data)
        OBJ_DIR/main.o (.data)
        OBJ_DIR/timer.o (.data)
        OBJ_DIR/flash.o (.data)
        OBJ_DIR/shell.o (.data)
        OBJ_DIR/srloader.o (.data)
#if defined(EEPROM)
        OBJ_DIR/urlader_config.o (.data)
#else
#if !defined(NDEBUG)
        OBJ_DIR/urlader_config.o (.data)
#endif
#endif
        OBJ_DIR/LzmaDecode.o (.data)
        OBJ_DIR/cpgmac_f.o (.data)
        OBJ_DIR/ip.o (.data)
        OBJ_DIR/arp.o (.data)
        OBJ_DIR/tcp.o (.data)
        OBJ_DIR/udp.o (.data)
        OBJ_DIR/icmp.o (.data)
        OBJ_DIR/ftp.o (.data)
        OBJ_DIR/crc32.o (.data)
        . = ALIGN(4);
        _gp = ABSOLUTE(. + 0x7ff0);         /*--- Base of small data ---*/
        *(.sdata) 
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
        OBJ_DIR/init_ur8.o (.scommon)
        OBJ_DIR/sio_ar7.o (.scommon)
#if !defined(EEPROM)
        /*--- OBJ_DIR/vlynq.o (.scommon) ---*/
#endif
        OBJ_DIR/tffs.o (.scommon)
        OBJ_DIR/support.o (.scommon)
        OBJ_DIR/memory.o (.scommon)
        OBJ_DIR/ur8.o (.scommon)
#if defined(USE_SPI)
        OBJ_DIR/spi.o (.scommon)
#else
        OBJ_DIR/flash_fkt.o (.scommon)
#endif
        OBJ_DIR/printf.o (.scommon)
        OBJ_DIR/exception_ar7.o (.scommon)
        OBJ_DIR/main.o (.scommon)
        OBJ_DIR/timer.o (.scommon)
        OBJ_DIR/flash.o (.scommon)
        OBJ_DIR/shell.o (.scommon)
        OBJ_DIR/srloader.o (.scommon)
        OBJ_DIR/queue.o (.scommon)
        OBJ_DIR/LzmaDecode.o (.scommon)
#if defined(EEPROM)
        OBJ_DIR/urlader_config.o (.scommon)
        OBJ_DIR/i2c.o (.scommon)
#else
#if !defined(NDEBUG)
        OBJ_DIR/urlader_config.o (.scommon)
#endif
#endif
        OBJ_DIR/cpgmac_f.o (.scommon)
        OBJ_DIR/ip.o (.scommon)
        OBJ_DIR/arp.o (.scommon)
        OBJ_DIR/tcp.o (.scommon)
        OBJ_DIR/udp.o (.scommon)
        OBJ_DIR/icmp.o (.scommon)
        OBJ_DIR/ftp.o (.scommon)
        OBJ_DIR/crc32.o (.scommon)
        *(COMMON)
        _common_sdram_end = ABSOLUTE(.);
    }
    >SDRAM = 0xFF

    .bss_sdram ADDR (.scommon_sdram) + SIZEOF(.scommon_sdram):
    {
        . = ALIGN(4);
        _bss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_ur8.o (.bss)
        OBJ_DIR/sio_ar7.o (.bss)
#if !defined(EEPROM)
        /*--- OBJ_DIR/vlynq.o (.bss) ---*/
#endif
        OBJ_DIR/tffs.o (.bss)
        OBJ_DIR/support.o (.bss)
        OBJ_DIR/memory.o (.bss)
        OBJ_DIR/ur8.o (.bss)
#if defined(USE_SPI)
        OBJ_DIR/spi.o (.bss)
#else
        OBJ_DIR/flash_fkt.o (.bss)
#endif
        OBJ_DIR/printf.o (.bss)
        OBJ_DIR/exception_ar7.o (.bss)
        OBJ_DIR/main.o (.bss)
        OBJ_DIR/timer.o (.bss)
        OBJ_DIR/flash.o (.bss)
        OBJ_DIR/shell.o (.bss)
        OBJ_DIR/srloader.o (.bss)
        OBJ_DIR/queue.o (.bss)
#if defined(EEPROM)
        OBJ_DIR/urlader_config.o (.bss)
#else
#if !defined(NDEBUG)
        OBJ_DIR/urlader_config.o (.bss)
#endif
#endif
        OBJ_DIR/LzmaDecode.o (.bss)
        OBJ_DIR/cpgmac_f.o (.bss)
        OBJ_DIR/ip.o (.bss)
        OBJ_DIR/arp.o (.bss)
        OBJ_DIR/tcp.o (.bss)
        OBJ_DIR/udp.o (.bss)
        OBJ_DIR/icmp.o (.bss)
        OBJ_DIR/ftp.o (.bss)
        OBJ_DIR/crc32.o (.bss)
        _bss_sdram_end = ABSOLUTE(.);
    } 
    >SDRAM = 0xFF
 
    .sbss_sdram ADDR (.bss_sdram) + SIZEOF(.bss_sdram):
    {
        . = ALIGN(4);
        _sbss_sdram_start = ABSOLUTE(.);
        OBJ_DIR/init_ur8.o (.sbss)
        OBJ_DIR/sio_ar7.o (.sbss)
#if !defined(EEPROM)
        /*--- OBJ_DIR/vlynq.o (.sbss) ---*/
#endif
        OBJ_DIR/tffs.o (.sbss)
        OBJ_DIR/support.o (.sbss)
        OBJ_DIR/memory.o (.sbss)
        OBJ_DIR/ur8.o (.sbss)
#if defined(USE_SPI)
        OBJ_DIR/spi.o (.sbss)
#else
        OBJ_DIR/flash_fkt.o (.sbss)
#endif
        OBJ_DIR/printf.o (.sbss)
        OBJ_DIR/exception_ar7.o (.sbss)
        OBJ_DIR/main.o (.sbss)
        OBJ_DIR/timer.o (.sbss)
        OBJ_DIR/flash.o (.sbss)
        OBJ_DIR/shell.o (.sbss)
        OBJ_DIR/srloader.o (.sbss)
        OBJ_DIR/queue.o (.sbss)
        OBJ_DIR/LzmaDecode.o (.sbss)
#if defined(EEPROM)
        OBJ_DIR/urlader_config.o (.sbss)
        OBJ_DIR/i2c.o (.sbss)
#else
#if !defined(NDEBUG)
        OBJ_DIR/urlader_config.o (.sbss)
#endif
#endif
        OBJ_DIR/cpgmac_f.o (.sbss)
        OBJ_DIR/ip.o (.sbss)
        OBJ_DIR/arp.o (.sbss)
        OBJ_DIR/tcp.o (.sbss)
        OBJ_DIR/udp.o (.sbss)
        OBJ_DIR/icmp.o (.sbss)
        OBJ_DIR/ftp.o (.sbss)
        OBJ_DIR/crc32.o (.sbss)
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
