/*------------------------------------------------------------------------------------------*\
 * eine default_urlader_config fuer alle Plattformen
 * URLADER_CONFIG_EMPTY ist fuer den Produktionsurlader gesetzt, ansonsten kommt eine 
 * mit make_default_config erzeugte Config in diesen Bereich
\*------------------------------------------------------------------------------------------*/

    .section .piggydata
    .globl default_urlader_config
default_urlader_config:

#if defined(URLADER_CONFIG_EMPTY)
    /*--- eine leere Config erzeugen - alles 0xFF ---*/
    .rept   URLADER_CONFIG_SIZE 
    .byte   0xff                /*--- URLADER_CONFIG_SIZE - Bytes für die Konfiguration reservieren ---*/
    .endr
#else   
    /*--- eine Defaultconfig der Box erzeugen ---*/
    .incbin "urlader_config.bin"
#endif
    
