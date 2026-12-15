/* -*- Mode: C; tab-width: 2; indent-tabs-mode: nil; c-basic-offset: 2 -*-
 * File: cfgmgr_cksum.h
 *
 * Created: Wed Aug 14 18:25:30 2002
 *
 * $Id: cksum.h 1.1 2003/12/10 09:56:37Z mpommerenke Exp $
 */

#ifndef CFGMGR_CKSUM_H
#define CFGMGR_CKSUM_H

unsigned long cs_calc_start(void);
unsigned long cs_calc_buf_sum(unsigned long crc, char *buf, int size);
unsigned long cs_calc_finish(unsigned long crc, int length);

#endif
