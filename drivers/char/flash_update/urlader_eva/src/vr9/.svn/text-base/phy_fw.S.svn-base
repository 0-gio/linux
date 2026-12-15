/*------------------------------------------------------------------------------------------*\
 * eine default_urlader_config fuer alle Plattformen
 * URLADER_CONFIG_EMPTY ist fuer den Produktionsurlader gesetzt, ansonsten kommt eine 
 * mit make_default_config erzeugte Config in diesen Bereich
\*------------------------------------------------------------------------------------------*/

    .section .piggydata
    .globl phy_fw
phy_fw:

    /*--- die FW ist mit tools/host/7zip gepackt und tools/host/kernel_lzma bastelt den Header herum ---*/
    .incbin "src/vr9/gphy_fw.7zip"
 
