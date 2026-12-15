/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#ifndef _FTP_AR7_H_
#define _FTP_AR7_H_

typedef struct _FTPCommand {
	int     tokenId;
	char    *commandName;
	byte    argFlag;
} FTPCommand;

enum {
	TOK_ABOR, 
    TOK_BYE,
    TOK_QUIT, 
    TOK_PASV,
    TOK_PASW,
	TOK_USER,
    TOK_PASS, 
    TOK_SYST, 
    TOK_STOR, 
    TOK_STORMEM, 
    TOK_TYPE, 
    TOK_RETR, 
	TOK_MEDIA, 
    TOK_GETENV, 
    TOK_SETENV, 
	TOK_UNSETENV, 
    TOK_CHECK, 
    TOK_REBOOT, 
    TOK_ERROR
};

enum {
	STATUS_NONE, 
    STATUS_WELCOME, 
    STATUS_LOGIN, 
	STATUS_IDLE, 
	STATUS_PASSIVE,
    STATUS_ERASE,
    STATUS_URLADER_UPLOAD, STATUS_URLADER_CONFIG,
    STATUS_UPLOAD, STATUS_DOWNLOAD 
};

enum {
	MEDIA_NONE, 
	MEDIA_FLASH, 
	MEDIA_SDRAM
};

enum {
	TYPE_NONE, 
	TYPE_BINARY, 
	TYPE_ASCII
};

enum {
	CRASH_NONE = 0,
	CRASH_KERNEL,
	CRASH_FS
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void Ftp_Init(void);
int  FTPServerInit(void);
unsigned int ftp_Data_Poll(void);
unsigned int ftp_Cmd_Poll(void);

#endif      /*--- #ifndef _FTP_AR7_H_ ---*/
