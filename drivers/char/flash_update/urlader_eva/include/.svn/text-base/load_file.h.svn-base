/*------------------------------------------------------------------------------------------*\
 *
 *  $Id: load_file.h 1.6 2004/03/29 13:24:08Z mpommerenke Exp $
 *
 *  $Log: load_file.h $
 *  Revision 1.6  2004/03/29 13:24:08Z  mpommerenke
 *  Revision 1.5  2004/03/22 08:14:53Z  mpommerenke
 *  Revision 1.4  2004/03/03 14:44:19Z  mpommerenke
 *  Revision 1.3  2004/03/02 12:20:55Z  mpommerenke
 *  Revision 1.2  2004/02/27 08:15:05Z  mpommerenke
 *  Revision 1.2  2004/02/13 15:30:23Z  mpommerenke
 *
\*------------------------------------------------------------------------------------------*/
#ifndef _load_file_h_
#define _load_file_h_

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define C6205_LOAD_KENNUNG_USB_AR7         0xAFB6D543 


/* 
 * AUFBAU EINES TI-BINARY (DSL-LOADFILE)
 * =====================================
 * 
 * +-----------------------------+
 * | Datei-Header                |
 * +-----------------------------+
 * | Sektion-Header 1            |
 * +-----------------------------+
 * | Sektion-Header 2            |
 * +-----------------------------+
 * | ...                         |
 * +-----------------------------+
 * | Sektion-Header N            |
 * +-----------------------------+
 * | Sektion 1                   |
 * +-----------------------------+
 * | Sektion 2                   |
 * +-----------------------------+
 * | ...                         |
 * +-----------------------------+
 * | Sektion N                   |
 * +-----------------------------+
 * 
 * 
 * Datei-Header
 * +--------+----------------------------------+
 * | 6 Byte | Signature = "TIDSL" (inkl. '\0') |
 * +--------+----------------------------------+
 * | 2 Byte | Anzahl Sektionen                 |
 * +--------+----------------------------------+
 * | 4 Byte | Laenge der Datei                 |
 * +--------+----------------------------------+
 * 
 * Sektion-Header
 * +--------+-------------------------------------------------------------------+
 * | 4 Byte | Adresse im DSP-Speicher                                           |
 * +--------+-------------------------------------------------------------------+
 * | 4 Byte | Laenge der Sektion                                                |
 * +--------+-------------------------------------------------------------------+
 * | 4 Byte | Offset von Dateianfang zu Sektionanfang                           |
 * +--------+-------------------------------------------------------------------+
 * | 4 Byte | Page==0 => wird direkt bei Adresse in DSP-Speicher geladen        |
 * |        |     !=0 => Overlaynr, wird spaeter nachgeladen (an feste Adresse) |
 * +--------+-------------------------------------------------------------------+
 * 
 */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _Ar7Header {
    unsigned int signature;
    unsigned int sectcount;
    unsigned int length;
} Ar7Header;
  
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _Ar7Section {
    unsigned int addr;
    unsigned int length;
    unsigned int offset;
    unsigned int page;
} Ar7Section;

enum _Ar7Load_cmd {
    Ar7Load_cmd_copy = 0,
    Ar7Load_cmd_exec = 1,
    Ar7Load_cmd_version = 2
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _Ar7Load {
    enum _Ar7Load_cmd cmd : 16;
    unsigned int length   : 16;
    union _Ar7Load_u {
        struct _Ar7Load_cmd_copy {
            unsigned int dest;
            unsigned int cached;
            unsigned int code;
        } copy;
        struct _Ar7Load_cmd_exec {
            unsigned int dest;
            unsigned int stack;
            unsigned int param;
        } exec;
        struct _Ar7Load_cmd_version {
            unsigned char major;
            unsigned char middle;
            unsigned char minor;
            char text[5];
        } version;
    } u;
} Ar7Load;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
enum _Ar7_I2C_CodeType {
    CodeType_MIPS  = 0,
    CodeType_DSP   = 1
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _Ar7_I2C_Load {
#define I2C_KENNUNG     0xabcd1423
    unsigned int Kennung;
    unsigned int Length;
    unsigned int Addr;
    enum _Ar7_I2C_CodeType Type : 16;
    unsigned int Reserved : 16;
} Ar7_I2C_Load;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _Ar7_Ti_I2C_Load {
    unsigned int Length;
    unsigned int Refresh;
    unsigned int Params;
    unsigned int Stack;
    unsigned int Load;
    unsigned int Entry;
} Ar7_Ti_I2C_Load;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _Ubik_Load {
    unsigned int Kennung;
    unsigned int CheckSum;
    unsigned int Entry;
    unsigned int Load;
    unsigned int Length;
} Ubik_Load;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif /*--- #ifndef _load_file_h_ ---*/
