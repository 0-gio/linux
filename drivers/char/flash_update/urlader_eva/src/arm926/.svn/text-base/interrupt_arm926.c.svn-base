/*
 * (C) Copyright 2003
 * Texas Instruments <www.ti.com>
 *
 * (C) Copyright 2002
 * Sysgo Real-Time Solutions, GmbH <www.elinos.com>
 * Marius Groeger <mgroeger@sysgo.de>
 *
 * (C) Copyright 2002
 * Sysgo Real-Time Solutions, GmbH <www.elinos.com>
 * Alex Zuepke <azu@sysgo.de>
 *
 * (C) Copyright 2002-2004
 * Gary Jennejohn, DENX Software Engineering, <gj@denx.de>
 *
 * (C) Copyright 2004
 * Philippe Robin, ARM Ltd. <philippe.robin@arm.com>
 *
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.	 See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */

#include "sysdefs.h"
#include "support.h"
#include "sio.h"
#include "arm926.h"
#include "main.h"

struct _ArmVectors {
        unsigned int LoadPc[8];
        unsigned int Vectors[8];
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void _start(void);
extern void Undef_Function(void);
extern void Prefetch_Abort_Function(void);
extern void Data_Abort_Function(void);
extern void FastInterrupt_Function(void);

void Vectors_Init(void) {
    unsigned int Count;
    struct _ArmVectors *ArmVectors = (struct _ArmVectors *)0;

#ifdef NDEBUG
    for(Count = 0 ; Count < 8 ; Count++) {
        ArmVectors->LoadPc[Count]  = 0xE59FF018;   /*---- LDR pc, [pc, #Vector - . - 8] ---*/
    }
#else
    for(Count = 7 ; Count < 8 ; Count++) {
        ArmVectors->LoadPc[Count]  = 0xE59FF018;   /*---- LDR pc, [pc, #Vector - . - 8] ---*/
    }
#endif
    for(Count = 0 ; Count < 8 ; Count++) {
        switch(Count) {
            case 0:  /*--- Vector 0x00 RESET ---*/
                ArmVectors->Vectors[Count] = (unsigned int)_start;
                break;
            case 1:  /*--- Vector 0x04 ---*/
                ArmVectors->Vectors[Count] = (unsigned int)Undef_Function;
                break;
            case 2:  /*--- Vector 0x08 SWI ---*/
                ArmVectors->Vectors[Count] = (unsigned int)_start;
                break;
            case 3:  /*--- Vector 0x0C ---*/
                ArmVectors->Vectors[Count] = (unsigned int)Prefetch_Abort_Function;
                break;
            case 4:  /*--- Vector 0x10 ---*/
                ArmVectors->Vectors[Count] = (unsigned int)Data_Abort_Function;
                break;
            case 5:  /*--- Vector 0x14 ---*/
                ArmVectors->Vectors[Count] = (unsigned int)_start;
                break;
            case 6:  /*--- Vector 0x18 IRQ ---*/
                ArmVectors->Vectors[Count] = (unsigned int)_start;
                break;
            case 7:  /*--- Vector 0x1C FIQ ---*/
                ArmVectors->Vectors[Count] = (unsigned int)_start;
                break;
        }
    }
}

