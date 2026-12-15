/*
 * libstub.c
 * Copyright (C) 2002, AVM GmbH. All rights reserved.
 *
 * This Software is  free software. You can redistribute and/or
 * modify such free software under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * The free software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this Software; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA, or see
 * http://www.opensource.org/licenses/lgpl-license.html
 *
 * Contact: AVM GmbH, Alt-Moabit 95, 10559 Berlin, Germany, email: info@avm.de
 */

#define sprintf		sprintk
#define	vsprintf	vsprintk

#define __NO_VERSION__
#include <linux/version.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#include <linux/module.h>
#endif
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include "libstub.h"
#include "heap.h"
#include "ca.h"

#define	_STRING_H	/* Prevent inclusion of <string.h> */
#include "cm.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void printl (char * fmt, ...);

#ifndef NDEBUG
# define assert(x)	(!(x)?printl (KERN_ERR TARGET ": assert failed" \
			" in %s(%d): %s\n", __FILE__, __LINE__, #x):((void) 0))
# define info(x)	(!(x)?printl (KERN_INFO TARGET ": info failed " \
			"in %s(%d): %s\n", __FILE__, __LINE__, #x):((void) 0))
#else
# define assert(x)	((void) 0)
# define info(x)	((void) 0)
#endif

#define	log(f, a...)	printl (KERN_INFO    TARGET ": " f, ##a)
#define warng(f, a...)	printl (KERN_WARNING TARGET ": WARNG: " f, ##a)
#define	error(f, a...)	printl (KERN_ERR     TARGET ": ERROR: " f, ##a)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern unsigned	CheckController (unsigned int base, unsigned int * info);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifndef NDEBUG
void __assert_fail (const char * a, const char * m, int l, const char * f) {

	error ("Assertion failed in %s(%d): %s\n", m, l, a);
	f = f;
} /* __assert_fail */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef void (* _cast) (functions_p);

static lib_interface_t *	interface;
static int 			attached	= 0;
static lib_callback_t		library		= {

	cm_start:			&CM_Start,
	cm_init:			&CM_Init,
	cm_activate:			&CM_Activate,
	cm_exit:			&CM_Exit,
	cm_handle_events:		&CM_HandleEvents,
	cm_schedule:			&CM_Schedule,
	cm_timer_irq_control:		&CM_TimerIrqControl,
	cm_register_ca_functions:	(_cast) &CM_RegisterDynamicCAFunctions,
	check_controller:		&CheckController,

#if defined (CONFIG_FBOX_FAX)
	lib_heap_init:			&heap_init,
	lib_heap_exit:			&heap_exit,
	lib_heap_alloc:			&heap_alloc,
	lib_heap_free:			&heap_free
#else
	lib_heap_init:			NULL,
	lib_heap_exit:			NULL,
	lib_heap_alloc:			NULL,
	lib_heap_free:			NULL
#endif
} ;

#if defined (BETA)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void beta_warning (unsigned short * c, char * buffer) {
	static char *		alfa = " ABCDEFGHIJKLMNOPQRSTUVWXYZ!-.?\n";
	unsigned short *	cp = c;
	unsigned short		code;
	unsigned short		length, i, max;
	int			bix;

	length = *(cp++);
	while (length > 0) {
		bix = 0;
		while (length > 0) {
			code = *(cp++);
			max = (length > 3) ? 3 : length;
			for (i = 0; i < max; i++) {
				buffer[bix++] = (alfa[(code >> 10) & 31]);
				code <<= 5;
				length--;
			}
		}
		buffer[bix] = (char) 0;
		log ("%s\n", buffer);
		length = *(cp++);
	}
} /* beta_warning */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
lib_callback_t * avm_lib_attach (lib_interface_t * lif) {
#if defined (BETA)
	static unsigned short message [] = {

		38,	0x739c, 0x739c, 0x739c, 0x739c, 0x739c, 0x739c,
		0x739c, 0x739c, 0x739c, 0x739c, 0x739c, 0x739c, 0x7380,
		38,	0x5c32, 0x392e, 0x1f60, 0x5109, 0x4c09, 0x4c01,
		0x0045, 0x5020, 0x1249, 0x58b2, 0x0059, 0x0036, 0x3760,
		38,	0x739c, 0x739c, 0x739c, 0x739c, 0x739c, 0x739c,
		0x739c, 0x739c, 0x739c, 0x739c, 0x739c, 0x739c, 0x7380,
		0
	} ;
	char 	buffer[40];
#endif
	extern int strcmp (const char *, const char *);

	assert (lif);
	if (attached) {
		error ("Attempt to attach 2nd driver.\n");
		return NULL;
	}
	if (strcmp (lif->name, TARGET)) {
		warng ("Driver and stack name do not match!\n");
	}
	attached = 1;
	interface = lif;
	log ("Driver '%s' attached to stack\n", lif->name);
#if defined (BETA)
	beta_warning (message, buffer);
#endif
	return &library;
} /* avm_lib_attach */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void avm_lib_detach (lib_interface_t * lif) {

	if (attached && (lif == interface)) {
		log ("Driver '%s' detached\n", lif->name);
		attached  = 0;
		interface = NULL;
	}
} /* avm_lib_detach */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void _EnterCritical (const char * f, int l) {

	assert (interface);
	(*interface->_enter_critical) (f, l);
} /* _EnterCritical */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void _LeaveCritical (const char * f, int l) {

	assert (interface);
	(*interface->_leave_critical) (f, l);
} /* _LeaveCritical */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void EnterCritical (void) {

	assert (interface);
	(*interface->enter_critical) ();
} /* EnterCritical */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void LeaveCritical (void) {

	assert (interface);
	(*interface->leave_critical) ();
} /* LeaveCritical */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void EnterCacheSensitiveCode (void) {

	assert (interface);
	(*interface->enter_cache_sensitive_code) ();
} /* EnterCacheSensitiveCode */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void LeaveCacheSensitiveCode (void) {

	assert (interface);
	(*interface->leave_cache_sensitive_code) ();
} /* LeaveCacheSensitiveCode */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CA_INIT (unsigned Len, register_t reg, release_t rel, down_t down) {

	assert (interface);
	(*interface->init) (Len, reg, rel, down);
} /* CA_INIT */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char * CA_PARAMS (void) {

	assert (interface);
	return (*interface->params) ();
} /* CA_PARAMS */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CA_GET_MESSAGE (unsigned char * Msg) {

	assert (Msg);
	assert (interface);
	return (*interface->get_message) (Msg);
} /* CA_GET_MESSAGE */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CA_PUT_MESSAGE (unsigned char * Msg) {

	assert (Msg);
	assert (interface);
	(*interface->put_message) (Msg);
} /* CA_PUT_MESSAGE */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char * CA_NEW_DATA_B3_IND (unsigned      ApplId,
                                    unsigned long NCCI,
                                    unsigned      Index) {

	assert (interface);
	return (*interface->get_data_block) (ApplId, NCCI, Index);
} /* CA_NEW_DATA_B3_IND */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CA_FREE_DATA_B3_REQ (unsigned ApplId, unsigned char * data) {

	assert (interface);
	(*interface->free_data_block) (ApplId, data);
} /* CA_FREE_DATA_B3_REQ */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CA_NEW_NCCI (unsigned ApplId, unsigned long NCCI, unsigned WindowSize, unsigned BlockSize)
{
	assert (interface);
	return (*interface->new_ncci) (ApplId, NCCI, WindowSize, BlockSize);
} /* CA_NEW_NCCI */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CA_FREE_NCCI (unsigned ApplId, unsigned long NCCI) {

	assert (interface);
	(*interface->free_ncci) (ApplId, NCCI);
} /* CA_FREE_NCCI */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CA_BLOCKSIZE (unsigned ApplId) {

	assert (interface);
	return (*interface->block_size) (ApplId);
} /* CA_BLOCKSIZE */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CA_WINDOWSIZE (unsigned ApplId) {

	assert (interface);
	return (*interface->window_size) (ApplId);
} /* CA_WINDOWSIZE */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CA_KARTE (void) {

	assert (interface);
	(*interface->card) ();
	return 0;
} /* CA_KARTE */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void * CA_APPLDATA (unsigned ApplId) {

	assert (interface);
	return (*interface->appl_data) (ApplId);
} /* CA_APPLDATA */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
_ApplsFirstNext CA_APPLDATA_FIRST (_ApplsFirstNext s) {

	assert (interface);
	return (_ApplsFirstNext) (*interface->appl_1st_data) ((appldata_t *) s);
} /* CA_APPLDATA_FIRST */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
_ApplsFirstNext CA_APPLDATA_NEXT (_ApplsFirstNext s) {

	assert (interface);
	return (_ApplsFirstNext) (*interface->appl_next_data) ((appldata_t *) s);
} /* CA_APPLDATA_NEXT */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void * CA_MALLOC (unsigned len) {

	assert (interface);
	return (*interface->malloc) (len);
} /* CA_MALLOC */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CA_FREE (void * p) {

	assert (interface);
	(*interface->free) (p);
} /* CA_FREE */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void * _CA_MALLOC (unsigned len, char * file, int line) {
	void * p;

	assert (interface);
	p = (*interface->malloc) (len);
//	log ("CA_MALLOC(%u) = 0x%p @ %s(%d)\n", len, p, file, line);
	return p;
} /* CA_MALLOC */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void _CA_FREE (void * p, char * file, int line) {

	assert (interface);
//	log ("CA_FREE(0x%p) @ %s(%d)\n", p, file, line);
	(*interface->free) (p);
} /* CA_FREE */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned long CA_MSEC (void) {

	assert (interface);
	return (*interface->msec) ();
} /* CA_MSEC */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CA_TIMER_NEW (unsigned nTimers) {

	assert (interface);
	return (*interface->timer_new) (nTimers);
} /* CA_TIMER_NEW */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CA_TIMER_DELETE (void) {

	assert (interface);
	(*interface->timer_delete) ();
} /* CA_TIMER_DELETE */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CA_TIMER_START (unsigned          index,
                    unsigned long     TimeoutValue,
                    unsigned long     _Param,
                    CA_RESTARTTIMER (*_Func)(unsigned long param))
{
	assert (interface);
	return (*interface->timer_start) (index, TimeoutValue, _Param, (timerfunc_t)_Func);
} /* CA_TIMER_START */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CA_TIMER_STOP (unsigned index) {

	assert (interface);
	return (*interface->timer_stop) (index);
} /* CA_TIMER_STOP */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CA_TIMER_POLL (void) {

	assert (interface);
	(*interface->timer_poll) ();
} /* CA_TIMER_POLL */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined (NDEBUG)
unsigned CA_SaveDataToDisk (void * data, unsigned len, void * func, void * ctx) {

	data = func = ctx = NULL;
	len  = 0;
	return 1;
} /* CA_SaveDataToDisk */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if (CONFIG_FBOX_UBIK2 == 0)
void CA_PRINTF (char *s, ...) {
#if !defined (NDEBUG)
	va_list args;

	va_start (args, s);
	assert (interface);
	(*interface->printf) (s, args);
	va_end (args);
#else
	s = s;
#endif
} /* CA_PRINTF */
#endif /*--- #if (CONFIG_FBOX_UBIK2 == 0) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined (NDEBUG)

void CA_PUTS (char * str) {

	assert (interface);
	(*interface->puts) (str);
} /* CA_PUTS */

void CA_PUTL (long l) {

	assert (interface);
	(*interface->putl) (l);
} /* CA_PUTL */

void CA_PUTI (int i) {

	assert (interface);
	(*interface->puti) (i);
} /* CA_PUTI */

void CA_PUTC (char c) {

	assert (interface);
	(*interface->putc) (c);
} /* CA_PUTC */

void CA_PUTNL (void) {

	assert (interface);
	(*interface->putnl) ();
} /* CA_PUTNL */

#endif

#if !defined(__linux__)
/*---------------------------------------------------------------------------*\
mbahr: Funktion wird wegen evtl. unaligned Zugriff auf MIPS/ARM im Kernelmode nicht funktionieren!!!
\*---------------------------------------------------------------------------*/
void * memcpy (void * d, const void * s, size_t n) {
	char *		pd = d;
	const char *	ps = s;
	unsigned	n4 = n >> 2;

	while (n4--) {
		*((unsigned long *) pd)++ = *((unsigned long *) ps)++;
	}
	if (0 != (n & 2)) {
		*((unsigned short *) pd)++ = *((unsigned short *) ps)++;
	}
	if (0 != (n & 1)) {
		*pd = *ps;
	}
	return d;
} /* memcpy */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void * memmove (void * d, const void * s, size_t n) {
	char       * pd = d;
	const char * ps = s;

	if (d <= s) {
		while (n--) {
			*pd++ = *ps++;
		}
	} else {
		pd += (n - 1);
		ps += (n - 1);
		while (n--) {
			*pd-- = *ps--;
		}
	}
	return d;
} /* memmove */

/*---------------------------------------------------------------------------*\
mbahr: Funktion wird wegen evtl. unaligned Zugriff auf MIPS/ARM im Kernelmode nicht funktionieren!!!
\*---------------------------------------------------------------------------*/
void * memset (void * m, int x, size_t n) {
	char *		pd = m;
	unsigned long	lx = 0x01010101UL * (x & 0xFF);
	unsigned	n4 = n >> 2;

	while (n4--) {
		*((unsigned long *) pd)++ = lx;
	}
	if (0 != (n & 2)) {
		*((unsigned short *) pd)++ = (unsigned short) lx;
	}
	if (0 != (n & 1)) {
		*pd++ = x;
	}
	return m;
} /* memset */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int memcmp (const void * s1, const void * s2, size_t n) {
	const char *	ps1  = s1;
	const char *	ps2  = s2;
	int		diff = 0;

	while (n-- && (0 == diff)) {
		diff = *ps1++ - *ps2++;
	}
	return diff;
} /* memcmp */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char * strcpy (char * d, const char * s) {
	char * pd = d;

	do {
		*pd++ = *s;
	} while (*s++);
	return d;
} /* strcpy */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char * strncpy (char * d, const char * s, int n) {
	char * pd = d;

	while (*s && (n-- > 0)) {
		*pd++ = *s++;
	}
	while (n-- > 0) {
		*pd++ = (char) 0;
	}
	return d;
} /* strncpy */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char * strcat (char * d, const char * s) {
	char * pd = d;

	while (*pd) {
		++pd;
	}
	do {
		*pd++ = *s;
	} while (*s++);
	return d;
} /* strcat */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int strncmp (const char * s1, const char * s2, int n) {
	int diff = 0;

	while ((n-- > 0) && *s1 && *s2 && !diff) {
		diff = *s1++ - *s2++;
	}
	return diff;
} /* strncmp */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int strcmp (const char * s1, const char * s2) {
	int diff;

	do {
		diff = *s1 - *s2;
	} while (*s1++ && *s2++ && !diff);
	return diff;
} /* strcmp */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
size_t strlen (const char * s) {
	const char * ps = s;

	while (*ps) {
		++ps;
	}
	return ps - s;
} /* strlen */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char * strchr(const char * s, int c )
{
    do {
      if ( *s == (char)c ) return (char *)s;
    } while ( *s++ );
    return (char *)0;
}
#endif/*--- #if !defined(__linux__) ---*/

#undef sprintf
#undef vsprintf

/*---------------------------------------------------------------------------*\
 * sprintf
\*---------------------------------------------------------------------------*/

#define isdigit(c)	(('0'<=(c))&&((c)<='9'))
#define tolower(c)	((('A'<=(c))&&((c)<='Z'))?((c)-'A'+'a'):(c))

#define	NOFLAG		0
#define	LJUSTIFY	1
#define	SIGN		2
#define	ZEROPAD		3
#define	BLANKPAD	4
#define	ADDHEX		5

static int get_flag (const char ** p) {

	switch (**p) {
		case ' ': (*p)++;
			  return BLANKPAD;
		case '0': (*p)++;
			  return ZEROPAD;
		case '-': (*p)++;
			  return LJUSTIFY;
		case '+': (*p)++;
			  return SIGN;
		case '#': (*p)++;
			  return ADDHEX;
		default : return NOFLAG;
	}
} /* get_flag */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned _atoi (const char * p, unsigned * mul) {
	unsigned v, r;

	if (*p == '\0') {
		*mul = 1;
		return 0;
	} else {
		assert (isdigit (*p));
		r = _atoi (p + 1, mul);
		v = ((unsigned) (*p - '0') * *mul) + r;
		*mul *= 10;
		return v;
	}
} /* _atoi */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned latoi (const char * p) {
	unsigned ret = 0;
	unsigned mul = 0;

	if (isdigit (*p)) {
		ret = _atoi (p, &mul);
	}
	return ret;
} /* latoi */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void uitoa (unsigned ui, char * buf, int base) {
	const char *	CHARS = "0123456789ABCDEF";
	char		buffer[32];
	int		i = 0;

	do {
		buffer[i++] = ui % base;
		ui /= base;
	} while ((i < 32) && (0 != ui));
	do {
		*buf++ = CHARS[ (int) buffer[--i] ];
	} while (i);
	*buf = (char) 0;
} /* uitoa */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void itoa (int i, char * buf, int base) {
	char * tmp = buf;

	if (i < 0) {
		*buf = '-';
		i = -i;
		tmp++;
	}
	uitoa ((unsigned) i, tmp, base);
} /* itoa */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned get_width (const char ** s) {
	char		buf[64];
	unsigned	width;
	char *		t;

	t = buf;
	while ((**s != '\0') && isdigit (**s)) {
		*t++ = **s;
		(*s)++;
	}
	*t = '\0';
	width = latoi (buf);
	return width;
} /* get_width */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void get_type_spec (const char ** s) {

	switch (**s) {
		case 'F':
		case 'N':
		case 'l': (*s)++; break;
		default : break;
	}
} /* get_type_spec */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void add_buf (char ** b, char * add, int f, unsigned width) {
#if !defined (NDEBUG)
	char		buf[1024];
#else
	char		buf[256];
#endif
	unsigned	l;

	memset (buf, '\0', sizeof (buf));
	l = strlen (add);
	if (l > width) width = l;

	switch (f) {
		case BLANKPAD:
			memset (buf, ' ', sizeof (buf) - 1);
			strcpy (buf + width - l, add);
			break;
		case ZEROPAD:
			memset (buf, '0', sizeof (buf) - 1);
			strcpy (buf + width - l, add);
			break;
		case LJUSTIFY:
			strcpy (buf, add);
			if (width > l) {
				memset (buf + l, ' ', width - l);
				buf[width] = (char) 0;
			}
			break;
		case SIGN:
			break;
		case ADDHEX:
			strcpy (buf, "0x");
			strcpy (buf + 2 + width - l, add);
			break;
		default:
			strcpy (buf, add);
			break;
	}
	strcpy (*b, buf);
	*b += strlen (buf);
} /* add_buf */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int vsprintf (char * buf, const char * s, va_list args) {
	char *		buf0 = buf;
	char		buffer[32];
	char *		tmp;
	int		flags;
	unsigned	width;

	while (*s) {
		if (*s == '%') {
			/*----- flag/width/typeSpec -----*/
			s++;
			flags = get_flag (&s);
			width = get_width (&s);
			get_type_spec (&s);

			switch (tolower (*s)) {
				case 'c':
					*buf++ = (char) va_arg (args, int);
					s++;
					break;
				case 's':
					tmp = (char *) va_arg (args, char *);
					add_buf (&buf, tmp, flags, width);
					s++;
					break;
				case 'u':
					uitoa (
						va_arg (args, unsigned int),
						buffer,
						10
					);
					add_buf (&buf, buffer, flags, width);
					s++;
					break;
				case 'd':
					itoa (va_arg (args, int), buffer, 10);
					add_buf (&buf, buffer, flags, width);
					s++;
					break;
				case 'p':
					if (0 == width) {
						width = 2 * sizeof (void *);
						flags |= ZEROPAD;
					}
				case 'x':
					uitoa (
						va_arg (args, unsigned int),
						buffer,
						16
					);
					add_buf (&buf, buffer, flags, width);
					s++;
					break;
				default:
					*buf++ = '%';
					if (*s != '\0') {
						*buf++ = *s++;
					}
					break;
			}
		} else {
			*buf++ = *s++;
		}
	}
	*buf = '\0';

	return buf - buf0;
} /* vsprintf */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int sprintf (char * buf, const char * format, ...) {
	va_list	marker;
	int	ret;

	va_start (marker, format);
	ret = vsprintf (buf, format, marker);
	va_end (marker);
	return ret;
} /* sprintf */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
