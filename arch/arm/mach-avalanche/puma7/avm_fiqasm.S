/*------------------------------------------------------------------------------------------*\
 *   
 *   Copyright (C) 2016 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA 
\*------------------------------------------------------------------------------------------*/

#include <linux/linkage.h>
#include <asm/assembler.h>
#include <generated/asm-offsets.h>


/* ===   AVM FIQ   === */

	.data
	.global avm_fiq_stacks
	.align
avm_fiq_stacks:
	.long	0

	.text
	.global avm_fiq_handler_begin
	.global avm_fiq_handler_end


/* Initial vorbereitete Register:
 *  - SP : Stackpointer
 *  - R12: INTC_VIRT Basis
 *  - R11: FIQ C-Handler
 *  - R10: User-Ref
 */
ENTRY(avm_fiq_handler)

	/* Ack für den Interrupt, Interrupt-Nr jetzt in R9 */
	ldr	r9, [r12, #0x900]

	/* Test auf gültigen Index */
	tst    r9, #0x80000000

		/* Rote Info LED an
		ldrmi    r8, 2f
		movmi    r9, #0x20
		strmi    r9, [r8]*/

		/* Ruecksprung */
		bmi    1f

	/* Index holen */
	mov    r8, #0x400
	sub    r8, r8, #1
	and    r9, r9, r8			@ untere 10 bit mit 0x3FF herausfiltern

avm_fiq_handler_begin:
	/* pt_regs - Struktur vorbereiten */    
	sub	sp, sp, #(S_FRAME_SIZE + 8)	@ Platz schaffen fuer struct pt_regs
						@ und darunter fuer den SPSR von oben

	/* Das Prozessor-Status-Register des vorhergehenden Modus' auf den Stack retten*/
	mrs	r8, spsr
	str	r8, [sp]

	add	r8, sp, #0x04			@ R8 zeigt jetzt auf pt_regs

	/* pt_regs - Struktur fuellen */
	stmia   r8!, {r0-r7}			@ R0-R7 vom vorhergehenden Mode retten
	add	r8, r8, #0x14			@ private R8-R12 werden später hierhin gerettet
	stmia	r8!, {sp}			@ aktueller Stackpointer
	add	r8, r8, #0x04			@ LR des vorhergehenden Modus ist hier unbekannt
	stmia   r8!, {lr}			@ PC des unterbrochenen Kontext ist das LR des FIQs
	ldr	r0, [sp]
	str	r0, [r8]			@ CPSR des unterbrochenen Kontext ist das SPSR des FIQs
	sub	r8, r8, #0x20			@ R8 zeigt jetzt auf privaten FIQ Registerbereich R8-R12

	/* Zeiger auf die FIQ privaten Register in pt_regs auf den Stack retten */
	stmfd	sp!, {r8}


        /* --- Kern der FIQ-Routine ---

	/* Register
	 *  - R12: GIC CPU-IF Basis
	 *  - R11: FIQ C-Handler
	 *  - R10: User-Ref
	 *  - R9 : Interrupt-Nr
	 *  - R8 : Zeiger auf private Register R8-R12 in der pt_regs Struktur
	 */

	/* FIQ private Register in pt_regs sichern */
	stmia	r8, {r8-r12}

	/* Argumente für den Handler holen,
	 *  - R0: pt_regs
	 *  - R1: Interrupt-Nr
	 *  - R2: Nutzer-Ref
	 * C-Handler wird ueber R11 angesprungen
	 */

	add	r0, sp, #0x08			@ pt_regs
	mov	r1, r9				@ Interrupt-Nr
	mov	r2, r10				@ User-Ref

	/* Handler rufen */
	blx r11

	/* FIQ's private Register wieder herstellen */
	ldmfd   sp!, {r8,r9}			@ Zeiger auf private FIQ-regs in pt_regs (R8) sowie SPSR (R9) holen
	mov	r0, r9				@ SPSR retten
	ldmia	r8, {r8-r12}			@ jetzt koennen die Register R8-R12 geholt werden.
	sub	r8, r8, #0x20			@ R8 zeigt jetzt auf den geretteten Bereich R0-R7

	/* EOI für den Interrupt */
    	str r9, [r12, #0x24]

        /* ---------------------------- */


	/* Register des vorherigen Mode's wieder herstellen */
	msr	spsr_cxsf, r0
	ldmia	r8, {r0-r7}

	add	sp, sp, #0x4C			@ Stack fuer naechsten Einsprung zurueckstellen

	/* Sicherstellen, dass alle
	 *  - Speicherzugriffe
	 *  - Cache-,
	 *  - Branch predictor- und
	 *  - TLB-Verwaltungs-Operationen
	 *  beendet werden, bevor weitere Opcodes
	 *  zur Ausfuehrung kommen.
	dmb*/

	/* Ruecksprung vom FIQ */
	ldr	lr, [r8, #0x3C]

1:
	subs	pc, lr, #4

ENDPROC(avm_fiq_handler)

	/* Immediate Literale fuer den FIQ-Handler */
	.align
2:  .long   avm_fiq_stacks			@ Pointer auf den Stack-Bereich
avm_fiq_handler_end:

/* === AVM FIQ END === */


