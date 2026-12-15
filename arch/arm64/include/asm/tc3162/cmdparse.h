// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _CMDPARSE_H_
#define _CMDPARSE_H_


typedef struct {
	char *name;
	int (*func)(int argc, char *argv[], void *p);
	int flags;
	int argcmin;
	char *argc_errmsg;
} cmds_t;

extern int cmd_reg_add(char *cmd_name, cmds_t *cmds_p);
extern int cmd_register(cmds_t *cmds_p);
extern int cmd_unregister(char *name);
extern int subcmd(const cmds_t tab[], int argc, char *argv[], void *p);

#endif /* _CMDPARSE_ */
