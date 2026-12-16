/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#ifndef _SHELL_H_
#define _SHELL_H_


int MakeCommandLine(char *line, int *argc, char *argv[], char extendet);
int ReadLine(char chr, char **line);

int check_fix_env(char *tag);

int printhelp(int argc, char *argv[]);
int rebootcmd(int argc, char *argv[]);
int dm(int argc, char *argv[]);
int cm(int argc, char *argv[]);
int dh(int argc, char *argv[]);
int ch(int argc, char *argv[]);
int db(int argc, char *argv[]);
int cb(int argc, char *argv[]);
int gpio(int argc, char *argv[]);
int erasecmd(int argc, char *argv[]);
int setmac(int argc, char *argv[]);
int mem_test(int argc, char *argv[]);
int printenvcmd(int argc, char *argv[]);
int setenvcmd(int argc, char *argv[]);
int unsetenvcmd(int argc, char *argv[]);
int fixenv(int argc, char *argv[]);
int gocommand(int argc, char *argv[]);
int run_program(unsigned int start_address);

int executeProgram(unsigned int start_address, int argc, char *argv[], int index_mtd_filesystem);

int set_urlader_config(int argc, char *argv[]); 

#define NO_WRITE_CHECK  0
#define WRITE_CHECK     1
#define JFFS2_CHECK     2
unsigned int check_address(unsigned int start, unsigned int end, unsigned int check_write, unsigned int obj_size);

#endif
