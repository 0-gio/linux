/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "sysdefs.h"
#include "env.h"
#include "errors.h"
#include "urlader_config.h"
#include "queue.h"
#include "ip.h"
#include "tcp.h"
#include "ftp.h"
#include "support.h"
#include "flash16.h"
#include "srloader.h"
#include "shell.h"
#include "memory.h"
#include "crc32-8.h"
#include "timer.h"
#include "version.h"
#include "led.h"

#include <linux/tffs.h>

#include "hw.h"
#include "target.h"
#if defined(CONFIG_MIPS_AR7)
#include "i2c.h"
#endif

#ifndef NDEBUG
#define DEBUG_FTP
#define DBG_FTP(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_FTP_ENV(args...)    /*--- DebugPrintf(args) ---*/
#define DBG_FTP_NAND(args...)   /*--- DebugPrintf(args) ---*/
#else
#define DBG_FTP(args...)
#define DBG_FTP_ENV(args...)
#define DBG_FTP_NAND(args...)   /*--- DebugPrintf(args) ---*/
#endif

extern in_HwAddress  net_IpAddr;

/*--- Sockets - Netzwerk ---*/
tcp_Socket ftp_ctl, ftp_data;

extern struct _urlader_config_ *urlader_config;
extern struct _urlader_config_ default_urlader_config;  /*--- falls prefill nicht gültig ist ---*/

extern struct _Flash_Functions_  *Flash;
#if defined(USE_NAND)
static struct _Flash_Functions_  *restore_Flash;
#endif

extern unsigned int Delete_Default_Config;
extern unsigned int feature_low;
extern unsigned int feature_high;

extern unsigned int end;                        /*--- wird vom Linker gesetzt ---*/
extern char  kernel_args_tmp[KERNEL_ARGS_LEN];

/*--- Queues ---*/
extern Queue free_Queue;
extern Queue flash_Queue;
extern Queue tcp_Queue;
extern Queue timer_Queue;
Queue ftp_Cmd_Queue;
Queue ftp_Data_Queue;
Queue urlader_Update_Queue;

/*--- ftp Commandobuffer und diverses ---*/
static char ftp_cmdbuf[INPUT_LINE_LEN];
static int  ftp_cmdbufi;
static char *ftp_argv[MAX_ARG_COUNT];
static int  ftp_argc;

extern unsigned int TotalBytes;     /*--- zur Anzeige des Fortschritts ---*/

static int ftpServerStatus = STATUS_NONE;
static int rebootFlag = FALSE;
static int dlen;
static int tffs_need_init = FALSE;

static unsigned int ramAddress;

static flash_Addr flash_Address;
static short ftpMedia;
static short ftpType;

extern unsigned int be_lfix(unsigned int i);

/*--- Statusmeldungen ---*/
char *BUSY_MSG              = "120 Service not ready, please wait\r\n";
char *FLASH_CHECK_MSG       = "150 Flash check 0x%08X\r\n\0";
char *BINARY_MSG            = "150 Opening BINARY data connection\r\n";
char *ASCII_MSG             = "150 Opening ASCII data connection\r\n";
char *SETENV_SUCCESS_MSG    = "200 SETENV command successful\r\n";
char *UNSETENV_SUCCESS_MSG  = "200 UNSETENV command successful\r\n";
char *MEDIA_SET_MSG         = "200 Media set to %s\r\n";
char *TYPE_SET_MSG          = "200 Type set to %s\r\n";
char *VERSION_MSG           = "215 AVM EVA Version %d.%s 0x%x 0x%x\r\n";
char *SERVER_READY_MSG      = "220 ADAM2 FTP Server ready\r\n";
char *QUIT_MSG              = "221 Thank you for using the FTP service on ADAM2\r\n221 Goodbye.\r\n";
char *TRANSFER_MSG          = "226 Transfer complete\r\n";
char *PASSIVE_MSG           = "227 Entering Passive Mode (%d,%d,%d,%d,%d,%d)\r\n";
char *USER_LOGIN_MSG        = "230 User %s successfully logged in\r\n";
char *PASSWORD_REQ_MSG      = "331 Password required for %s\r\n";
char *SOCKET_MSG            = "425 can't open data connection\r\n";
char *CLOSED_MSG            = "426 Data connection closed\r\n";
char *ENVIRONMENT_MSG       = "501 environment variable not set\r\n";
char *UNKNOWN_VAR_MSG       = "501 unknown variable %s\r\n";
char *STORE_FAILED_MSG      = "501 store failed\r\n";
char *SYNTAX_ERROR_MSG      = "501 Syntax error: Invalid number of parameters\r\n";
char *NOT_IMPLEMENTED_MSG   = "502 Command not implemented\r\n";
char *CLOSE_DATA_FIRST_MSG  = "505 Close Data connection first\r\n";
char *USER_PWD_MSG          = "530 not logged in\r\n";
char *MEDIA_TYPE_MSG        = "551 unknown Mediatype\r\n";
char *URLADER_FAILED_MSG    = "553 Urlader_Update failed.\r\n";
char *FLASH_FAILED_MSG      = "553 Flash erase failed.\r\n";
char *RETR_FAILED_MSG       = "553 RETR failed\r\n";
char *EXEC_FAILED_MSG       = "553 Execution failed.\r\n";

/*--- ftp Commandos ---*/
static FTPCommand commandList[] = {
/*--- Token,    String,  Parameter ---*/
	{TOK_ABOR, 	    "ABOR",     1},     /*--- Abort transfer: ABOR ---*/
	{TOK_BYE,  	    "BYE",      1},     /*--- Logout or break connection: BYE ---*/
	{TOK_QUIT, 	    "QUIT",     1},     /*--- Logout or break connection: QUIT ---*/ 
	{TOK_PASV, 	    "PASV",     1},     /*--- Set server in passive mode: PASV ---*/
	{TOK_PASW, 	    "P@SW",     1},     /*--- Set server in passive mode: P@SV ---*/
	{TOK_USER,      "USER",     2},	    /*--- Supply a username: USER username ---*/ 
	{TOK_PASS, 	    "PASS",     2},	    /*--- Supply a user password: PASS password ---*/
	{TOK_SYST, 	    "SYST",     1},     /*--- Get operating system type: SYST ---*/
	{TOK_STOR, 	    "STOR",     2},	    /*--- Store file: STOR file-name ---*/ 
	{TOK_STORMEM,   "STOR",     3},	    /*--- Store file: STOR memory ---*/ 
	{TOK_TYPE, 	    "TYPE",     2},	    /*--- Set filetype: TYPE [A | I] ---*/
	{TOK_RETR,      "RETR",	    2},	    /*--- Get file: RETR file-name ---*/
	{TOK_MEDIA,	    "MEDIA",    2},	    /*--- Set storage media - Flash/SDRAM: MEDIA [FLSH | SDRM] ---*/
	{TOK_GETENV,    "GETENV",   2},	    /*--- Retreive the value for an env variable: GET env-name ---*/
	{TOK_SETENV,    "SETENV",   3},	    /*--- Set an env value-variable pair: SET env-name,value ---*/
	{TOK_UNSETENV,  "UNSETENV", 2},     /*--- Unset an env value-variable pair: UNSET env-name ---*/
	{TOK_CHECK,     "CHECK",    2},     /*--- check mtd partition ---*/
	{TOK_REBOOT,    "REBOOT",   1},     /*--- Reboot the server: REBOOT ---*/
	{TOK_ERROR,     "", 	    0},
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int FTPSend (tcp_Socket *s, char *data, int datalen) {

    int len = 0;

	if (datalen == 0) {
		datalen = strlen(data);
    }
	
    if ( datalen > 0 ) {
      	len = tcp_Write(s, (unsigned char *)data, datalen);
    }
    return len;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int flashStore (unsigned char *dp, int len) {

    int ret = 0;

    if (dp) {
        if ((flash_Address.start + len - 1) <= flash_Address.end) {
#if !defined(EEPROM)
            if (!(TotalBytes++ % INDICATE_WRITE))
                DebugPrintf(".");           /*--- auf wunsch wird ein '.' beim flashen ausgegeben ---*/
#else
            DebugPrintf(".");           /*--- auf wunsch wird ein '.' beim flashen ausgegeben ---*/
            led_toggle(POWER_LED);
#endif
            led_set(INFO_LED, LED_ON);
            ret = Flash->Write(flash_Address.start, dp, len);
            led_set(INFO_LED, LED_OFF);
            if (ret == len) {
                dlen += len;
                flash_Address.start += len;
                return TRUE;
            }
        } else
            DebugPrintf("ERROR: <len exceed flashend>\n");
    } 
    DebugPrintf("ERROR: <flashStore failed 0x%x len %d %d>\n", dlen, len, ret);
    return FALSE;

}

static int (*ftp_StoreFlash)(unsigned char *pdata, int len) = flashStore;

/*------------------------------------------------------------------------------------------*\
 * bei der Fritz!Media wird immer ein ganzer NAND-Flashblock geschrieben
 * die ankommenden Daten werden in einem Buffer gesammelt - dabei wird len = 0 zurückgeben
 * wenn der Buffer voll ist, wird er in den Flash geschrieben und len auf den geschriebenen
 * Wert zurück gesetzt
 * Vor dem Reboot bzw. beim Beenden der Verbinung muss flash.flush aufgerufen um den
 * restlichen Buffer ins Flash zu schreiben
\*------------------------------------------------------------------------------------------*/
#if defined(USE_NAND)
static unsigned char write_buffer[NAND_BUFFER_SIZE];    /*--- Datenbuffer - Blocksize gross ---*/
static unsigned int  buffer_index = 0;                  /*--- Index verweist auf die aktuelle Schreibadresse ---*/

int nand_flush(void) {

    struct _flash_device_ *flash_device = &Flash->Device;
    unsigned int pagesize = flash_device->nand_Geometry.pagesize;
    unsigned int rest;
    int status = FLASH_NO_ERROR;

    DBG_FTP_NAND("[%s] buffer_index %d page 0x%x\n", __FUNCTION__, buffer_index, flash_Address.start);
    if (buffer_index) {
        rest = buffer_index & (pagesize-1);
        DBG_FTP_NAND("[%s] rest %d\n", __FUNCTION__, rest);
        if (rest) 
            memset(&write_buffer[buffer_index], 0xFF, pagesize - rest);
        buffer_index += (pagesize - rest);
        status = Flash->Write(flash_Address.start, write_buffer, buffer_index); 
        buffer_index = 0;
    }

    return status;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int nand_flashStore (unsigned char *dp, int len) {

    struct _flash_device_ *flash_device = &Flash->Device;
    unsigned int block, copylen, bytes = len;
    unsigned char *pdata = dp;
    int status = FLASH_NO_ERROR;

    if (dp) {
        DBG_FTP_NAND("[%s] start 0x%x end 0x%x\n", __FUNCTION__, flash_Address.start, flash_Address.end);
        /*--- wir rechnen mit NAND-Pages ---*/
        if (flash_Address.start < flash_Address.end) {

            if (!(TotalBytes++ % INDICATE_WRITE))
                DebugPrintf(".");           /*--- auf wunsch wird ein '.' beim flashen ausgegeben ---*/

            if ((buffer_index + bytes) < NAND_BUFFER_SIZE) {
                /*--- es passt noch alles in den Buffer - fertig ---*/
                DBG_FTP_NAND("[%s] copy to buffer %d index %d\n", __FUNCTION__, bytes, buffer_index);
                memcpy(&write_buffer[buffer_index], pdata, bytes);
                buffer_index += bytes;
                return TRUE;
            }

            /*--- die Daten in den Buffer kopieren - bis dieser Voll ist ---*/
            copylen = NAND_BUFFER_SIZE - buffer_index;
            memcpy(&write_buffer[buffer_index], pdata, copylen);
            bytes -= copylen;
            pdata += copylen;
            DBG_FTP_NAND("[%s] copylen %d len %d\n", __FUNCTION__, copylen, bytes);

            /*------------------------------------------------------------------------------------------*\
             * wenn ein Block als BAD markiert ist, nehmen wir den nächsten, es kann vorkommen, dass
             * mehrere Blöcke hintereinander defekt sind
             * wir bleiben in der Schleife bis der Block erfolgreich geschrieben wurde
            \*------------------------------------------------------------------------------------------*/
            while (flash_Address.start <  flash_Address.end) {

                led_set(INFO_LED, LED_ON);
                status = Flash->Write(flash_Address.start, write_buffer, NAND_BUFFER_SIZE);
                led_set(INFO_LED, LED_OFF);

                DBG_FTP_NAND("[%s] status %d len %d\n", __FUNCTION__, status, len);
                if (status == NAND_BUFFER_SIZE) {
                    /*--- den Rest in den Buffer schreiben ---*/
                    /*--- DebugPrintf("[%s] no error\n"); ---*/
                    memcpy(write_buffer, pdata, bytes);
                    buffer_index = bytes;
                    flash_Address.start += flash_device->nand_Geometry.blocksize;
                    return TRUE;
                } else {        /*--- es ist ein Fehler aufgetreten ---*/
                    switch (status) {
                        case -FLASH_SINGLEBIT_ERROR:
                        case -FLASH_MULTIBIT_ERROR:
                        case -FLASH_VERIFY_ERROR:
                            DebugPrintf("[%s]<ERROR: mark block 0x%x BAD>\n", __FUNCTION__, flash_Address.start);
                            block = flash_Address.start & ~(flash_device->nand_Geometry.blocksize - 1);   
                            nand_mark_badblock(block);
                            break;
                        case -FLASH_BAD_BLOCK:
                            DebugPrintf("[%s]<ERROR: bad_block 0x%x>\n", __FUNCTION__, flash_Address.start);
                            break;
                        default:
                            DebugPrintf("[%s] unknown Status %d Address 0x%x\n", __FUNCTION__, status, flash_Address.start);
                            break;
                    }
                    flash_Address.start += flash_device->nand_Geometry.blocksize;
                }
            }

        } else {
            DebugPrintf("ERROR: <len exceed flashend>\n");
        }
    } 
    DebugPrintf("ERROR: <%s failed 0x%x len %d %d>\n",__FUNCTION__, dlen, len, status);
    return FALSE;

}
#endif /*--- #if defined(USE_NAND) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ramStore(unsigned char *dp, int len) {

    if (dp) {
        if (dlen == 0) {
            ramAddress = flash_Address.start;
            DBG_FTP("[ramStore] load image Address 0x%x\n", flash_Address.start);
        }
        DBG_FTP("[ramload] 0x%x <-- %d bytes\n", flash_Address.start, len);
        memcpy((unsigned char *)flash_Address.start, dp, len);
        flash_Address.start += len;
        dlen += len;
        return TRUE;
    }
    DBG_FTP("ERROR: <ramStore failed 0x%x len %d>\n", dlen, len);
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ftpDataConnection (void) {

	if (ftp_data.state == ESTAB) {
        if ((ftpServerStatus == STATUS_PASSIVE) || (ftpServerStatus == STATUS_ERASE)) {
            return TRUE;
        }
	}
	return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int bits_unset(unsigned char *ptr, unsigned int max_bits) {
    unsigned count;
    unsigned unset = 0;

    while(max_bits) {
        for(count = 0 ; count < 8 ; count++, max_bits--) {
            if(*ptr & (1 << count)) {
                return unset;
            }
            unset++;
        }
        ptr++;
    }
    return unset;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern char *TFFS_Read(enum _tffs_id Id, unsigned int *ret_length);
int run_clock(tcp_Socket *s) {
    static const struct {
        enum _tffs_id Id;
        unsigned int valid;
        char *name;
    } Ids[] = {
        { FLASH_FS_REBOOT_MAJOR,    64, "reboot_major" },
        { FLASH_FS_REBOOT_MINOR,    32, "reboot_minor" },
        { FLASH_FS_HOUR_COUNTER,    24, "run_hours" },
        { FLASH_FS_DAY_COUNTER,     31, "run_days" },
        { FLASH_FS_MOUNTH_COUNTER,  12, "run_mounths" },
        { FLASH_FS_YEAR_COUNTER,    12, "run_years" },
        { 0, 0, NULL }
    };

    int i = 0;
    char    buffer[1024];
    
    while(Ids[i].Id) {
        unsigned int ret_length;
        char *ptr = TFFS_Read(Ids[i].Id, &ret_length);
        sprintf(buffer , "%-20s  %u\r\n", Ids[i].name, ptr ?  bits_unset((unsigned char *)ptr, Ids[i].valid) : 0);
        FTPSend(s, buffer, 0);
        i++;
    }
    return TRUE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int RetrCodec(tcp_Socket *s, unsigned int shift) {

    extern char *get_408(char *, unsigned int , unsigned int );
    char    buffer[64];

    if(get_408(buffer, sizeof(buffer), shift)) { /*--- success ---*/
        FTPSend(s, buffer, 0);
	    return TRUE;
    }
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int RetrEnvSpace(tcp_Socket *s) {

	int     i;
	char    *cp,*cp2;
    char    buffer[1024];

	for(i=0; i<MAX_ENV_ENTRY; i++) {
        DBG_FTP("\nRetrEnvSpace: [%ua]", i);
		cp=sys_getienv(i);
		if (cp) {
            DBG_FTP_ENV("[%ub]", i);
			cp2=sys_getenv(cp);
			if (!cp2) {
                DBG_FTP_ENV("[%uc]", i);
				cp2 = "";
            }
			sprintf(buffer, "%-20s  %s\r\n", cp, cp2);
			FTPSend(s, buffer, 0);
		}
    }
	return TRUE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
void RetrMemSpace(tcp_Socket *s, Item *buffer) {

    flash_Addr  Address;
    int len, read, sent = 0;
    char databuffer[1024];
    char *pbuffer = databuffer;

    memcpy(&Address, buffer->pData, sizeof(Address));

    if (Address.start < Address.end) {
        len = Address.end - Address.start;
        if (!(len % (INDICATE_WRITE>>1)))
            DebugPrintf(".");
        DBG_FTP("[RetrMemSpace] from 0x%x to 0x%x len %d\n", Address.start, Address.end, len);

        read = Flash->Read(Address.start, (unsigned char *)pbuffer, len > 1024 ? 1024 : len);
        if (read > 0)
            sent = FTPSend(s, pbuffer, read);

        DBG_FTP("[RetrMemSpace] send %d len %d\n", sent, len);
        Address.start += sent;

        if (sent < 0) {         /*--- vermutlich Verbindung abgebrochen ---*/
            Enqueue_Message(&ftp_Cmd_Queue, 0, RETR_MEMORY_FAILED, 0, 0);
        } else if (sent == len) {      /*--- fertig! ---*/
            Enqueue_Message(&ftp_Cmd_Queue, 0, RETR_SUCCESS, 0, 0);
        } else if ((Address.end - Address.start) > 0) {          /*--- es gibt noch was zu senden ---*/
            Enqueue_Message(&ftp_Data_Queue, 0, RETR_MEMORY, (unsigned char *)&Address, sizeof(Address));
        } 
    }

}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int SendConfigData(tcp_Socket *s, Item *buffer) {

    flash_Addr  Address;
    int len, read, sent = -1;
    char databuffer[1024];
    char *pbuffer = databuffer;

    memcpy(&Address, buffer->pData, sizeof(Address));

    if ((Address.start < (FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE)) || 
        (Address.start > (FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE + URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE))) {
        Enqueue_Message(&ftp_Cmd_Queue, 0, RETR_MEMORY_FAILED, 0, 0);
    }

    if (Address.start < Address.end) {
        len = Address.end - Address.start;
        /*--- if (!(len % (INDICATE_WRITE>>1))) ---*/
            /*--- DebugPrintf("."); ---*/
        DBG_FTP("[SendConfigData] from 0x%x to 0x%x len %d\n", Address.start, Address.end, len);
        read = Flash->Read(Address.start, (unsigned char *)pbuffer, len > 1024 ? 1024 : len);
        if (read > 0)
            sent = FTPSend(s, pbuffer, read);

        DBG_FTP("[SendConfigData] send %d len %d\n", sent, len);
        Address.start += sent;

        if (sent < 0) {          /*--- vermutlich Verbindung abgebrochen ---*/
            Enqueue_Message(&ftp_Cmd_Queue, 0, RETR_MEMORY_FAILED, 0, 0);
        } else if (sent == len) {      /*--- fertig! ---*/
            Enqueue_Message(&ftp_Cmd_Queue, 0, RETR_SUCCESS, 0, 0);
        } else if ((Address.end - Address.start) > 0) {     /*--- es gibt noch was zu senden ---*/
            Enqueue_Message(&ftp_Data_Queue, 0, RETR_MEMORY, (unsigned char *)&Address, sizeof(Address));
        }
    }
    return TRUE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void FTPCommandLine(int argc, char *argv[], tcp_Socket *s) {

    static char     username[USERNAME_LEN];

	short           ncmd;
#define BUFFER_LEN  1024
    char            buffer[BUFFER_LEN];
    unsigned short  port, message = 0;
    unsigned int    mtd_index = 0;
    char            *cp = NULL, *answer = buffer;
    char            *error_argv = NULL;

    DBG_FTP("[FTPCommandLine] argc %d ServerStatus %d\n", argc, ftpServerStatus);

	for (ncmd = TOK_ABOR; ncmd < TOK_ERROR; ncmd++) {
        DBG_FTP("search cmd %s\n", commandList[ncmd].commandName);
		if (strcmp(argv[0], commandList[ncmd].commandName) == 0) {
			if ((commandList[ncmd].argFlag != argc)) {
                switch (ncmd) {
                    case TOK_STOR:
                        DBG_FTP("{continue}");
                        continue;
                    case TOK_USER:
                    case TOK_PASS:
                        answer = USER_PWD_MSG;
                        break;
                    default:
                        answer = SYNTAX_ERROR_MSG;
                        break;
                }
				FTPSend(s, answer, 0);
				return;
			} 
			break;
		}
	}

	if (((ncmd != TOK_USER) && (ncmd != TOK_PASS)) && (ftpServerStatus == STATUS_LOGIN)) {
        DBG_FTP(" no USER\n");
        if (ncmd == TOK_REBOOT)
            rebootFlag = TRUE;
        else
            FTPSend(s, USER_PWD_MSG, 0);
		return;
	}
    
	switch(ncmd) {
        case TOK_ABOR:
            DBG_FTP("(ABORT)\n");
			if ((ftpServerStatus > STATUS_IDLE) && (ftp_data.state != CLOSED)) {
    			/*--- tcp_Abort(&ftp_data); ---*/
                tcp_Close(&ftp_data);
				FTPSend(s, CLOSED_MSG, 0);
            }
            FTPSend(s, TRANSFER_MSG, 0);
            tcp_Close(s);
            return;

        case TOK_BYE: 
        case TOK_QUIT:
        case TOK_REBOOT:
            DBG_FTP("(BYE QUIT REBOOT)\n");
            if (ftp_data.state < SYNSENT) { 
                FTPSend(s, QUIT_MSG, 0);
                tcp_Close(s);
                if (ncmd == TOK_REBOOT)
                    /*--- wird die Verbindung geschlossen, rebootet die Anlage ---*/
                    rebootFlag = TRUE;
                return;
            } else                          
                answer = CLOSE_DATA_FIRST_MSG;
            break;
            
        case TOK_USER:
            DBG_FTP("(USER)\n");
            ftpServerStatus = STATUS_LOGIN;
            memset(username, 0, USERNAME_LEN);
            strncpy(username, argv[1], (USERNAME_LEN-1));
            sprintf(answer, PASSWORD_REQ_MSG, username);
            break;

        case TOK_PASS:
            DBG_FTP("(PASS)\n");
            if (*username == 0) {
                answer = USER_PWD_MSG;
                break;
            } else if ((strcmp(username, "adam2") == 0) && (strcmp(argv[1], "adam2") == 0)) {
                ftpServerStatus = STATUS_IDLE;
                sprintf(answer, USER_LOGIN_MSG, username);
                break;
            } else 
                answer = USER_PWD_MSG;
            break;

        case TOK_SYST:
            DBG_FTP("(SYST)\n");
            sprintf(answer, VERSION_MSG, 
                    AVM_Urlader_MajorRev, AVM_Urlader_MinorRev, feature_high, feature_low);
            break;

        case TOK_PASV:
        case TOK_PASW:
            /*--- wir suchen uns einen zufälligen Port ---*/
            /*--- tcp_Listen nur aufgerufen werden, wenn keine Datenverbindung besteht ---*/
            if (ftp_data.state == CLOSED) {
#ifdef DEBUG_FTP
                port = 2000;
#else
    		    port = 1024 + Rnd();
#endif
                tcp_Listen(&ftp_data, port, &ftp_Data_Queue);
            } else {
                port = wfix(ftp_data.rcv.port);
            }
#if defined(BIG_ENDIAN)
			sprintf(answer, PASSIVE_MSG,
                    ((net_IpAddr >> 24) & 0xff),
                    ((net_IpAddr >> 16) & 0xff),
                    ((net_IpAddr >>  8) & 0xff),
                    ((net_IpAddr >>  0) & 0xff), 
                    ((port >> 8) & 0xFF),   
                    ((port >> 0) & 0xFF));
#elif defined(LITTLE_ENDIAN)
			sprintf(answer, PASSIVE_MSG,
                    ((net_IpAddr >>  0) & 0xff),
                    ((net_IpAddr >>  8) & 0xff),
                    ((net_IpAddr >> 16) & 0xff),
                    ((net_IpAddr >> 24) & 0xff), 
                    ((port >> 8) & 0xFF),
                    ((port >> 0) & 0xFF));
#else
#error "no Endian defined"
#endif /*--- #if defined(LITTLE_ENDIAN) ---*/
            DBG_FTP("(PASV) %s\n", answer);
			ftpServerStatus = STATUS_PASSIVE;
            break;

        case TOK_CHECK:
        case TOK_STOR:
        case TOK_STORMEM:
        case TOK_RETR:
            DBG_FTP("(STOR CHECK)\nncmd=%s\n", ncmd == TOK_CHECK ? "TOK_CHECK" : "TOK_STOR");
    		if (ftpMedia == MEDIA_NONE) {			
                answer = MEDIA_TYPE_MSG;
                break;
            }

            answer = NULL;              /*--- eine default- Anwort setzen ---*/
            /*--- zuerst den Sonderfall RETR env behandeln ---*/
            if (ncmd == TOK_RETR) {
                int len = 0;
                unsigned char *pdata = NULL;
                if (strcmp(argv[1], "env") == 0) {
                    DBG_FTP("(RETR) env\n");
                    message = RETR_ENV;
                } else if (strcmp(argv[1], "count") == 0) {
                    DBG_FTP("(RETR) count\n");
                    message = RETR_COUNT;
                } else if (strcmp(argv[1], "codec0") == 0) {
                    DBG_FTP("(RETR) codec0\n");
                    message = RETR_CODEC0;
                } else if (strcmp(argv[1], "codec1") == 0) {
                    DBG_FTP("(RETR) codec0\n");
                    message = RETR_CODEC1;
                } else if (strcmp(argv[1], "CONFIG") == 0) {
                    DBG_FTP("(RETR) CONFIG\n");
                    message = RETR_MEMORY;
                    flash_Address.start = FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE;
                    flash_Address.end = flash_Address.start + URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE;
                    pdata = (unsigned char *)&flash_Address;
                    len = sizeof(flash_Address);
                }
                /*--- die Message nimmt den Umweg über die ftp_Cmd_Queue, um dort den Status zu setzen ---*/
                if (message) {
                    Enqueue_Message(&ftp_Cmd_Queue, &ftp_Data_Queue, message, pdata, len);
                    break;
                }
            }

            switch (argc) {
                case 2:
                    /*--- wenn wir hier angekommen sind, dann muss argv[1] ein Speicherbereich (mtd[0..5]) sein ---*/
                    strncpy(buffer, argv[1], 3);
                    buffer[3] = 0;
                    mtd_index = argv[1][3] - '0';
                    if (strcmp(buffer, "mtd") || (mtd_index > MTD_COUNT)) {
                        error_argv = argv[1];
                        break;
                    }
#if defined(CONFIG_MIPS_VR9) || defined(CONFIG_MIPS_AR9)
#if defined(USE_SPI) && defined(USE_NAND)
                    /*--- DebugPrintf("[%s] mtd_index %d\n", __FUNCTION__, mtd_index); ---*/
                    restore_Flash = Flash;      /*--- die "alten" Pointer merken ---*/
                    if ((mtd_index < 2) || (mtd_index > 4)) {
                        /*--- DebugPrintf("{nand_flashStore}\n"); ---*/
                        ftp_StoreFlash = nand_flashStore;
                        Flash = get_flash_device(TYPE_NAND);
                    } else {
                        /*--- DebugPrintf("{flashStore}\n"); ---*/
                        ftp_StoreFlash = flashStore;
                        Flash = get_flash_device(TYPE_SPI);
                    }
                    /*--- DebugPrintf("[%s] set ftp_StoreFlash to %s\n", __FUNCTION__, ftp_StoreFlash == flashStore ? "flashStore":"nand_flashStore"); ---*/
#endif /*--- #if defined(USE_SPI) && defined(USE_NAND) ---*/
#endif /*--- #if defined(CONFIG_MIPS_VR9) || defined(CONFIG_MIPS_AR9) ---*/
                    /*--- falls doch mal der Urlader abhanden gekommen ist, ist die Configuration auch mit weg ---*/
                    /*--- so wird der Urlader neu geschrieben, mit der alten Konfiguration ---*/
                    if (urlader_config->version != URLADER_CONFIG_VERSION) {
                        urlader_config = &default_urlader_config;
                    }
                    flash_Address.start = urlader_mtds[mtd_index].start;
                    flash_Address.end = flash_Address.start + urlader_mtds[mtd_index].size - 1;
                    if (argv[1][4] == '+') {    /*--- bei Anlagen mit jffs soll dieses nicht immer gelöscht werden ---*/
                        unsigned int jffs_len;
                        cp = sys_getenv("jffs2_size");
                        if (myatox(cp, &jffs_len)) {
                            jffs_len = (jffs_len * (1<<16));    /*--- Blöcke à 64k ---*/
                            if (jffs_len < urlader_mtds[mtd_index].size)
                                flash_Address.end = flash_Address.end - jffs_len;
                        }
                    }
                    break;
                case 3:
                    {
                        unsigned int *address[2] = {&flash_Address.start, &flash_Address.end};
                        unsigned int i;
                        for(i=1;i<3;i++) {
                            if (myatox(argv[i], address[i-1]) == FALSE) {
                                error_argv = argv[i];
                                break;
                            }
                        }
                        /*--- falls eine Länge statt einer Endadresse angegeben wurde, Umrechnung versuchen ---*/
                        if (flash_Address.start > flash_Address.end)
                            flash_Address.end = flash_Address.start + flash_Address.end;
                        break;
                    }
            }

            if (error_argv) {
                answer = buffer;
                sprintf(answer, UNKNOWN_VAR_MSG, error_argv);
                DBG_FTP("%s", answer);
                break;
            }
                    
            switch (ncmd) {
                case TOK_CHECK:
                    DebugPrintf("check %s\n", argv[1]);
                    flash_Address.end += 1;     /*--- damit die crc wieder stimmt ---*/
                    Enqueue_Message(&flash_Queue, &ftp_Cmd_Queue, CRC_CHECK, 
                            (unsigned char *)&flash_Address, sizeof(flash_Address));
                    break;
                case TOK_STOR:
                case TOK_STORMEM:

                    /*--- der ftpMedia- Type ist hier MEDIA_FLASH oder MEDIA_SDRAM ---*/
                    if (ftpMedia == MEDIA_FLASH) {
                        if (argc == 3) {   /*--- schreiben ins Flash nur über mtd-Indizes ---*/
                            answer = SYNTAX_ERROR_MSG;
                            break;
                        }
                        if (mtd_index == 2) {
                            switch (argv[1][4]) {
#ifndef EEPROM  /*--- gibt es nicht im EEPROM ---*/
                                case 'c':
                                    Enqueue_Message(&ftp_Cmd_Queue, 0, CONFIG_URLADER, 0, 0);
                                    break;
                                case 'd':
                                    Delete_Default_Config = TRUE;   /*--- löschen der Configuration wird zugelassen ---*/
                                    /*--- break; ---*/      /*--- kein break ---*/
#endif
                                case '+':
                                    Enqueue_Message(&ftp_Cmd_Queue, 0, UPDATE_URLADER, 0, 0);
                                    break;
                                default:
                                    answer = STORE_FAILED_MSG;
                                    break;
                            }
#ifndef EEPROM  /*--- gibt es nicht im EEPROM ---*/
#if (defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)) && (defined(USE_SPI) || defined(USE_NAND))
                        } else if ((urlader_mtds[mtd_index].size) && (mtd_index != 2)) {        /*--- wir dürfen den Urlader nicht löschen ---*/
#else
                        } else if (urlader_mtds[mtd_index].size && (urlader_mtds[mtd_index].start != FLASH_BASE_ADDRESS)) {
#endif
                            /*--- nur wenn mtd.size != 0 und wir hier nicht den Urlader löschen kann geflasht werden ---*/
                            ftpServerStatus = STATUS_ERASE;
                            Enqueue_Message(&flash_Queue, &ftp_Cmd_Queue, SERASE, 
                                    (unsigned char *)&flash_Address, sizeof(flash_Address));
                            if ((mtd_index == MTD_TFFS_3) || (mtd_index == MTD_TFFS_4)) {
                                /*--- wenn die environmentvariablen neu geschrieben wurden muss das tffs ---*/
                                /*--- neu initialisiert werden, damit wir konsistent darauf zugreifen können ---*/
                                tffs_need_init = TRUE;
                            }
#endif
                        } else {
                            answer = STORE_FAILED_MSG;
                        }
                    } else {    /*--- ftpMedia == MEDIA_SDRAM ---*/
                        Enqueue_Message(&ftp_Cmd_Queue, 0, STOR_SDRAM, 0, 0);
                    } 
                    break;
                default:
                    answer = NOT_IMPLEMENTED_MSG;
                    break;
            }
            break;

        case TOK_TYPE:
            DBG_FTP("(TYPE)\n");
			if (strcmp(argv[1], "I") == 0)
				ftpType = TYPE_BINARY;
			else
				ftpType = TYPE_ASCII;
            sprintf(answer, TYPE_SET_MSG, (ftpType == TYPE_BINARY) ? "BINARY":"ASCII" );
            break;

        case TOK_MEDIA:
            DBG_FTP("(MEDIA)\n");
			if (strcmp(argv[1], "FLSH") == 0)
				ftpMedia = MEDIA_FLASH;
			else
				ftpMedia = MEDIA_SDRAM;			
			sprintf(answer, MEDIA_SET_MSG, (ftpMedia == MEDIA_FLASH) ? "MEDIA_FLASH":"MEDIA_SDRAM");
            break;

        case TOK_GETENV:
            DBG_FTP("(GETENV)\n");
			cp = sys_getenv(argv[1]);
			if (cp == NULL)
                answer = ENVIRONMENT_MSG;
			else {
				sprintf(answer, "%-20s  %s\r\n\r\n200 GETENV command successful\r\n", argv[1], cp);
			}
            break;

        case TOK_SETENV:
        case TOK_UNSETENV:
            switch (ncmd) {
                case TOK_SETENV:
                    DBG_FTP("(SETENV) %s to %s\n", argv[1], argv[2]);
                    answer = SETENV_SUCCESS_MSG;
                    /*--- temporär können weitere Kernelargrumente übergeben werden ---*/
                    if (!strcmp("kernel_args_tmp", argv[1])) {
                        int len = strlen(argv[2]);
                        if (len && (len < KERNEL_ARGS_LEN)) {
                            memcpy(kernel_args_tmp, argv[2], len);
                            break;
                        } 
                    }
                    if (sys_setenv(argv[1], argv[2]) != 0)
                        answer = ENVIRONMENT_MSG;
                    break;
                case TOK_UNSETENV:
                    DBG_FTP("(UNSETENV) %s\n", argv[1]);
                    if (sys_unsetenv(argv[1]) == 0) 
                        strcpy(answer, UNSETENV_SUCCESS_MSG);
                    else
                        answer = ENVIRONMENT_MSG;
                    break;
            }
            break;

        default:
            answer = NOT_IMPLEMENTED_MSG;
            break;
    }

    FTPSend(s, answer, 0);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void FTPCommandHandler(tcp_Socket *s, Item *buffer) {

    unsigned char *pData = buffer->pUserData;
    unsigned int  i = buffer->UserDataLen;

    /*--- hier kann die Funktion MakeCommandLine Argumente zusammenbasteln ---*/
    while (i-- && (ftp_cmdbufi < (sizeof(ftp_cmdbuf)-1))) {
        /*--- den Datenbuffer in den ftp_cmdbuf kopieren ---*/
        ftp_cmdbuf[ftp_cmdbufi] = *pData++;
        /*--- wenn ein Zeilenende dabei ist dann können wir versuchen die Anweisungen auszuführen ---*/
        if (ftp_cmdbuf[ftp_cmdbufi++] == LF) {
            ftp_cmdbuf[ftp_cmdbufi] = 0;    /*--- die Zeile terminieren ---*/
            DBG_FTP("[FTPCommandHandler] make Commandline %s\n", ftp_cmdbuf);
            if (MakeCommandLine(ftp_cmdbuf, &ftp_argc, ftp_argv, 0))  {  /*--- die argv erstellen mit '.' und ',' ---*/
                FTPCommandLine(ftp_argc, ftp_argv, s);                   /*--- ausführen ---*/
            }
            ftp_cmdbufi = 0;
        }
    }

    if (ftp_cmdbufi == (sizeof(ftp_cmdbuf)-1)) {
        DBG_FTP("[FTP]<CmdLine too long>\n");
        ftp_cmdbufi = 0;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int FTPServerInit(void) {

    ftp_cmdbufi = 0;
	tcp_Listen(&ftp_ctl, 21, &ftp_Cmd_Queue);
	return FTP_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int Urlader_Flash(void) {

    Item    *buffer;
    int     ret = FALSE;

    while ((buffer = Dequeue_Buffer(&urlader_Update_Queue)) != NULL) {
        if ((buffer->UserDataLen == 0) || (buffer->UserDataLen > 1460))
            DebugPrintf("[Urlader_Flash] UserDataLen %d\n", buffer->UserDataLen);
        ret = ftp_StoreFlash(buffer->pUserData, buffer->UserDataLen);
        Enqueue_Buffer(&free_Queue, buffer);
        if (ret == FALSE) {
            Free_Queue(&urlader_Update_Queue);
            break;
        }
    }
    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int urlader_Queue_Len(Queue *queue) {

    Item    *buffer = queue->head;
    int     len = 0;

    while (buffer) {
        len += buffer->UserDataLen;
        buffer = buffer->next;
    }
    return len;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int Check_Urlader(void) {

    Item    *buffer = urlader_Update_Queue.head;
    int     len;

    DBG_FTP("[Check_Urlader]\n");
    /*--- zuerst die Länge berechnen ---*/
    len = urlader_Queue_Len(&urlader_Update_Queue);
    if (len) {
        len -= 2*3*sizeof(unsigned int);            /*--- Header- Size und Tail- Size abziehen ---*/

        if (len == be_lfix(*((int *)&urlader_Update_Queue.head->pUserData[4]))) {
            while (buffer) {
                /*--- imageloader mit test=1 führt nur eine Checksummenberechnung durch ---*/
                if (imageloader(buffer->pUserData, buffer->UserDataLen, 1))
                    buffer = buffer->next;
                else {
                    return FALSE;
                }
            }

            /*--- der Urlader kommt im adam2_ram_load_format, wenn wir Header und Tail ---*/ 
            /*--- löschen kann einfacher geflasht werden ---*/
            urlader_Update_Queue.head->pUserData += 3*sizeof(unsigned int);
            urlader_Update_Queue.head->UserDataLen -= 3*sizeof(unsigned int);
            if (urlader_Update_Queue.tail->UserDataLen > 3*sizeof(unsigned int)) {
                urlader_Update_Queue.tail->UserDataLen -= 3*sizeof(unsigned int);
            } else {
                len = 3*sizeof(unsigned int) - urlader_Update_Queue.tail->UserDataLen;
                buffer = Dequeue_Buffer_Tail(&urlader_Update_Queue);
                Enqueue_Buffer(&free_Queue, buffer);
                urlader_Update_Queue.tail->UserDataLen -= len;
            }
            DBG_FTP("OK\n");
            return TRUE;
        }
    }
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int Check_Urlader_Config(void) {

    Item    *buffer = urlader_Update_Queue.head;
    int     len, ret = FALSE;
    struct _urlader_config_ *new_config;
    struct _urlader_config_ *prefill = (struct _urlader_config_ *)(FLASH_BASE_ADDRESS+URLADER_CONFIG_BASE);

    /*--- zuerst die Länge berechnen ---*/
    len = urlader_Queue_Len(&urlader_Update_Queue);

    buffer = urlader_Update_Queue.head;
    new_config = (struct _urlader_config_ *)buffer->pUserData;
    if (!(len > URLADER_CONFIG_SIZE)) {                                         /*--- Länge prüfen ---*/
        if (prefill->version == -1) {                                           /*--- prefill ist leer ---*/
            if (new_config->version == URLADER_CONFIG_VERSION) {                /*--- ConfigVersion ? ---*/
                flash_Address.start = FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE; /*--- flash_addressen setzen ---*/
                flash_Address.end   = flash_Address.start + URLADER_CONFIG_SIZE;

                Delete_Default_Config = TRUE;

                while (buffer) {
                    ret = ftp_StoreFlash(buffer->pUserData, buffer->UserDataLen);
                    buffer = buffer->next;
                    if (ret == FALSE)
                        break;
                }
                Delete_Default_Config = FALSE;
            } 
        }
    }
    Free_Queue(&urlader_Update_Queue);
    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ftp_Cmd_Poll(void) {

    Item    *buffer;
    char    tmp[256];
    char    *answer = 0;
    unsigned int crc_sum;

    if (ftp_Cmd_Queue.size) {
        buffer = Dequeue_Buffer(&ftp_Cmd_Queue);
        DBG_FTP("[ftp_Cmd_Poll] type %x\n", buffer->type);
        switch (buffer->type) {
            case APPL_OPEN:
                answer = SERVER_READY_MSG;
                timer_clear(TIMER_START);           /*--- den Timer zum laden des Kernels stoppen ---*/
                ftp_data.state = CLOSED;            /*--- ftp_data.state setzen, der Rest folgt beim tcp_Listen ---*/
                rebootFlag = FALSE;
                ftpMedia = MEDIA_NONE;
                ftpType = TYPE_NONE;
                ftpServerStatus = STATUS_LOGIN;
                break;
            case APPL_DATA:
                if (ftpServerStatus > STATUS_PASSIVE)
                    answer = BUSY_MSG;
                else
                    FTPCommandHandler(&ftp_ctl, buffer);
                /*--- die angekommenen Daten bestätigen ---*/
                /*--- der buffer muss an die TCP- Queue geschickt werden, um die Daten zu bestätigen (tcp-Windowsize) ---*/
                buffer->dest_Queue = &tcp_Queue;    /*--- eine langsame Methode ---*/
                break;
            case APPL_CLOSE:
                if (rebootFlag == TRUE) {
                    DebugPrintf("<Reboot Device>\n");
                    /*--- ja... nun sofort neu starten) ---*/
                    Enqueue_Timer(0, TIMER_REBOOT, timer_getvalue() + 100);
                }
                tcp_Close(&ftp_data);   /*--- die Daten- Verbindung schliessen, normalerweise nicht notwendig ---*/
                if (tffs_need_init == TRUE) {
                    tffs_need_init = FALSE;
                    EnvInit();          /*--- die Environmentvariablen wurden geschrieben, tffs neu initialisieren ---*/
                }
                FTPServerInit();        /*--- FTP_Server neu initialisieren ---*/
                break;
           case SERASE_FAILED:
                answer = FLASH_FAILED_MSG;
                break;
           case UPDATE_URLADER_FAILED:
                answer = URLADER_FAILED_MSG;
                break;
           case RETR_MEMORY_FAILED:
                answer = RETR_FAILED_MSG;
                break;
           case CRC_CHECK:
                memcpy(&crc_sum, buffer->pData, sizeof(crc_sum));
                sprintf(tmp, FLASH_CHECK_MSG, crc_sum);
                answer = tmp;
                break;
            case RETR_ENV:
            case RETR_COUNT:
            case RETR_CODEC0:
            case RETR_CODEC1:
            case RETR_MEMORY:
                if (ftpDataConnection()) {          /*--- es besteht eine Datenverbindung ? ---*/
                    ftpServerStatus = STATUS_DOWNLOAD;
                    /*--- die Messages werden an die ftp_Data_Queue weitergeleitet ---*/
                    buffer->dest_Queue = &ftp_Data_Queue;
                    if (ftpType == TYPE_BINARY)
                        answer = BINARY_MSG;
                    else
                        answer = ASCII_MSG;
                } else
                    answer = SOCKET_MSG;
                break;
            case SERASE_SUCCESS:
            case CONFIG_URLADER:
                DebugPrintf("\nflash ");            /*--- kein break ---*/
            case UPDATE_URLADER:
            case STOR_SDRAM:
                if (ftpDataConnection()) {          /*--- es besteht eine Datenverbindung ? ---*/
                    if (ftpType == TYPE_BINARY) 
                        answer = BINARY_MSG;
                    else 
                        answer = ASCII_MSG;
                    switch (buffer->type) {
                        case UPDATE_URLADER:
                            ftpServerStatus = STATUS_URLADER_UPLOAD;
                            break;
                        case CONFIG_URLADER:
                            ftpServerStatus = STATUS_URLADER_CONFIG;
                            break;
                        default:
                            ftpServerStatus = STATUS_UPLOAD;
                    }
                } else if (urlader_Update_Queue.size) { /*--- keine Datenverbindung -> Urladerupdate ---*/
                    if (Urlader_Flash() == TRUE) {
                        answer = TRANSFER_MSG;
                    } else
                        answer = URLADER_FAILED_MSG;
                } else 
                    answer = SOCKET_MSG;
                break;
            case RETR_SUCCESS:
                ftpServerStatus = STATUS_PASSIVE;
                tcp_flush(&ftp_data);       /*--- für Mario ---*/
                answer = TRANSFER_MSG;
                break;
            case TIMER_RUN_PROGRAM:
#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS) || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)
                FlushICache();
#endif
                run_program(ramAddress);
                break;
#ifdef DEBUG_FTP
            default:
                DBG_FTP("unknown buffer->type\n");
                while(1);
#endif
        }
        FTPSend(&ftp_ctl, answer, 0);
        Enqueue_Buffer(buffer->dest_Queue, buffer);
    }
    return ftp_Cmd_Queue.size;
}
           
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int update_windowsize = 0;
unsigned int ftp_Data_Poll(void) {

    Item    *buffer;
    int     ret;
    char    *answer = NULL;
    
    if (ftp_Data_Queue.size) {
        buffer = Dequeue_Buffer(&ftp_Data_Queue);
        buffer->dest_Queue = &free_Queue;   /*--- alle buffer kommen erstmal in die free_Queue ---*/
        /*--- DBG_FTP("[ftp_Data_Poll] type %x dlen %d\n", buffer->type, dlen); ---*/
        switch (buffer->type) {
            case APPL_OPEN:
                dlen = 0;
                break;
                
            case APPL_DATA:
                ret = TRUE;
                switch (ftpServerStatus) {
                    case STATUS_UPLOAD:
                        switch (ftpMedia) {
                            case MEDIA_FLASH:
                                ret = ftp_StoreFlash(buffer->pUserData, buffer->UserDataLen);
                                break;
                            case MEDIA_SDRAM:
                                ret = ramStore(buffer->pUserData, buffer->UserDataLen);
                                break;
                            default:
                                answer = MEDIA_TYPE_MSG;
                                break;
                        }
                        break;
                    case STATUS_URLADER_UPLOAD:
                    case STATUS_URLADER_CONFIG:
                        /*--- wir speichern die Buffer in der Update_Queue ---*/
                        buffer->dest_Queue = &urlader_Update_Queue;
                        break;
                    case STATUS_ERASE:
                        answer = BUSY_MSG;
                        break;
                    default:
                        ret = FALSE;
                        DBG_FTP("<FTP DataServer transfer Error %d>\n", ftpServerStatus);
                        break;
                }

                if (ftp_data.rcv.size && (ftp_data.rcv.size < MAX_SEG_SIZE)) {
                    /*--- DebugPrintf("{%s} rcv.size %d size %d\n", __FUNCTION__, ftp_data.rcv.size, ftp_Data_Queue.size); ---*/
                    update_windowsize = 1;
                }
                ftp_data.rcv.size += buffer->UserDataLen;     /*--- unsere Windowsize updaten ---*/

                /*--- flashStore() und ramStore() liefern TRUE zurück ---*/
                if (ret == FALSE) {
                    if (tcp_Close(&ftp_data) == TCP_SUCCESS) {
                        /*--- die Nachricht schicken wir nur einmal ---*/
                        FTPSend(&ftp_ctl, CLOSED_MSG, 0);
                        ftpServerStatus = STATUS_IDLE;				
                    }
                }
                break;
 
            case RETR_ENV:
            case RETR_MEMORY:
            case RETR_COUNT:
            case RETR_CODEC0:
            case RETR_CODEC1:
                if (ftpServerStatus == STATUS_DOWNLOAD) {
                    switch (buffer->type) {
                        case RETR_COUNT:
                            run_clock(&ftp_data);
                            Enqueue_Message(&ftp_Data_Queue, 0, RETR_WAIT, 0, 0);
                            break;
                        case RETR_CODEC0:
                            RetrCodec(&ftp_data, 0);
                            Enqueue_Message(&ftp_Data_Queue, 0, RETR_WAIT, 0, 0);
                            break;
                        case RETR_CODEC1:
                            RetrCodec(&ftp_data, 4);
                            Enqueue_Message(&ftp_Data_Queue, 0, RETR_WAIT, 0, 0);
                            break;
                        case RETR_ENV:
                            RetrEnvSpace(&ftp_data);	
                            Enqueue_Message(&ftp_Data_Queue, 0, RETR_WAIT, 0, 0);
                            break;
                        case RETR_MEMORY:
                            SendConfigData(&ftp_data, buffer);
                            break;
                    }
                }
                break;

            case RETR_WAIT:
                /*--- wenn alle daten gesendet und bestätigt wurden kann RETR_SUCCESS gesendet werden ---*/
                if (!ftp_data.snd.contain)
                    Enqueue_Message(&ftp_Cmd_Queue, 0, RETR_SUCCESS, 0, 0);
                else    /*--- buffer zirkulieren lassen bis alle daten gesendet sind ---*/
                    buffer->dest_Queue = &ftp_Data_Queue;   
                break;
               
            case APPL_CLOSE:
                ftp_ctl.push = 1;
                switch (ftpServerStatus) {
                    case STATUS_UPLOAD:
                        switch (ftpMedia) {
                            case MEDIA_FLASH:
                                answer = TRANSFER_MSG;
#if defined(USE_NAND)
                                nand_flush();  /*--- speziell beim NAND muss erst alles geschrieben werden ---*/
                                Flash = restore_Flash;
#endif
                                break;
                            case MEDIA_SDRAM:
                                ramAddress = imageloader((unsigned char *)ramAddress, dlen, 0);
                                if (ramAddress && (ramAddress != TRUE)) {
                                    answer = TRANSFER_MSG;
                                    Enqueue_Timer(&ftp_Cmd_Queue, TIMER_RUN_PROGRAM, timer_getvalue() + 500);
                                } else {
                                    DebugPrintf("[%s] <ERROR: no RAM address>\n", __FUNCTION__);
                                    answer = EXEC_FAILED_MSG;
                                }
                                break;
                        }
                        break;
                    case STATUS_URLADER_CONFIG:
                        if (Check_Urlader_Config()) {
                            answer = TRANSFER_MSG;
                        } else {
                            answer = STORE_FAILED_MSG;
                        }
                        break;
                    case STATUS_URLADER_UPLOAD:
                        if (Check_Urlader()) {
                            Enqueue_Message(&flash_Queue, &ftp_Cmd_Queue, SERASE, (unsigned char *)&flash_Address, sizeof(flash_Address));
                        } else {
                            Free_Queue(&urlader_Update_Queue);
                            Enqueue_Message(&ftp_Cmd_Queue, 0, UPDATE_URLADER_FAILED, 0, 0);
                        }
                        break;
                    case STATUS_DOWNLOAD:
                        break;
                    default:
                        break;
                }
                ftpServerStatus = STATUS_IDLE;
                break;
        }
        Enqueue_Buffer(buffer->dest_Queue, buffer);
        FTPSend(&ftp_ctl, answer, 0);
    }

    if (update_windowsize && (ftp_Data_Queue.size == 0) && (ftp_data.rcv.size == (WINDOW_PACKETS * MAX_SEG_SIZE))) {
        /*--- DebugPrintf("{%s} send flag rcv.size %d size %d\n", __FUNCTION__, ftp_data.rcv.size, ftp_Data_Queue.size); ---*/
        update_windowsize = 0;
        tcp_update_windowsize(&ftp_data);
    }


    return ftp_Data_Queue.size;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void Ftp_Init(void) {

    ftp_Cmd_Queue.head = ftp_Cmd_Queue.tail = NULL;
    ftp_Cmd_Queue.size = 0;
    ftp_Data_Queue.head = ftp_Data_Queue.tail = NULL;
    ftp_Data_Queue.size = 0;
    urlader_Update_Queue.head = urlader_Update_Queue.tail = NULL;
    urlader_Update_Queue.size = 0;
#ifdef QUEUE_NAME
    ftp_Cmd_Queue.name = "ftp_Cmd_queue";
    ftp_Data_Queue.name = "ftp_Data_queue";
    urlader_Update_Queue.name = "urlader_Update_queue";
#endif

    return;
}


