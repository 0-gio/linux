/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 1996-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2001-2003 Telogy Networks.	    						   */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

#ifndef ___ENV_H_ADAM2___
#define	___ENV_H_ADAM2___

#define SYS_USER_ENVIRONMENT_MAX_INDEX	256	
#define FLASH_ENV_ENTRY_SIZE    256
#define MAX_ENV_ENTRY   256 

int EnvInit(void);
int sys_unsetenv(char *var);

int sys_setenv(char *var,char *val);
char *sys_getenv(char *var);

char *sys_getienv(int sindex);
int sys_initenv(void);
void init_env(void);

typedef struct {
    char *name;
    char *val;
} t_env_var;

struct env_buffer {
    char name_buffer[64];
    char val_buffer[64];
};

struct kernel_args {
    int             argc;
    char            **argv;
    char            **envp;
    unsigned int    **configp;
};

extern t_env_var env_vars[];

#endif /* ___ENV_H_ADAM2___ */

