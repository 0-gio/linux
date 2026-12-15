/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _transfer_header {
    struct _kanal_transfer *Previous;  /*  */ 
    struct _kanal_transfer *Next;
    unsigned int      DataLength;
    unsigned int      Link;
    unsigned char     Kanal;     
};

struct _kanal_transfer {
    struct _transfer_header Header;
    unsigned char Data[0x10]; /*--- 16 + Blocksize ---*/
};
