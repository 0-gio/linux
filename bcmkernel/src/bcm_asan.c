/*
* <:copyright-BRCM:2025:DUAL/GPL:standard
* 
*    Copyright (c) 2025 Broadcom 
*    All Rights Reserved
* 
* Unless you and Broadcom execute a separate written software license
* agreement governing use of this software, this software is licensed
* to you under the terms of the GNU General Public License version 2
* (the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
* with the following added to such license:
* 
*    As a special exception, the copyright holders of this software give
*    you permission to link this software with independent modules, and
*    to copy and distribute the resulting executable under terms of your
*    choice, provided that you also meet, for each linked independent
*    module, the terms and conditions of the license of that module.
*    An independent module is a module which is not derived from this
*    software.  The special exception does not apply to any modifications
*    of the software.
* 
* Not withstanding the above, under no circumstances may you combine
* this software in any way with any other Broadcom software provided
* under a license other than the GPL, without Broadcom's express prior
* written consent.
* 
:>
*/

#include <linux/types.h>
#include <linux/string.h>
#include <linux/slab.h>

#include <linux/bcm_asan.h>

#ifndef BCM_SANITIZE_LIST
#define BCM_SANITIZE_LIST "blog_t", "flow_t"
#endif

//#define noasan ATTRIBUTE_NO_SANITIZE_ADDRESS
#define noasan  __attribute__ ((no_sanitize_address)) 


#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#ifndef MIN
#define	MIN(a, b)		(((a) < (b)) ? (a) : (b))
#endif /* MIN */

#ifndef MAX
#define	MAX(a, b)		(((a) > (b)) ? (a) : (b))
#endif /* MAX */

#define DISCARD_QUAL(ptr, type) ((type *)(uintptr_t)(ptr))

/*
 * #define bcm_strcpy_s(dst, count, src)            strncpy((dst), (src), (count))
 * Use bcm_strcpy_s instead as it is a safer option
 * bcm_strcat_s: Use bcm_strncat_s as a safer option
 *
 */

#define BCM_BIT(x)		(1 << (x))

/* ctype replacement */
#define _BCM_U	0x01	/* upper */
#define _BCM_L	0x02	/* lower */
#define _BCM_D	0x04	/* digit */
#define _BCM_C	0x08	/* cntrl */
#define _BCM_P	0x10	/* punct */
#define _BCM_S	0x20	/* white space (space/lf/tab) */
#define _BCM_X	0x40	/* hex digit */
#define _BCM_SP	0x80	/* hard space (0x20) */

extern const unsigned char bcm_ctype[];
#define bcm_ismask(x)	(bcm_ctype[(int)(unsigned char)(x)])

#define bcm_isalnum(c)	((bcm_ismask(c)&(_BCM_U|_BCM_L|_BCM_D)) != 0)
#define bcm_isalpha(c)	((bcm_ismask(c)&(_BCM_U|_BCM_L)) != 0)
#define bcm_iscntrl(c)	((bcm_ismask(c)&(_BCM_C)) != 0)
#define bcm_isdigit(c)	((bcm_ismask(c)&(_BCM_D)) != 0)
#define bcm_isgraph(c)	((bcm_ismask(c)&(_BCM_P|_BCM_U|_BCM_L|_BCM_D)) != 0)
#define bcm_islower(c)	((bcm_ismask(c)&(_BCM_L)) != 0)
#define bcm_isprint(c)	((bcm_ismask(c)&(_BCM_P|_BCM_U|_BCM_L|_BCM_D|_BCM_SP)) != 0)
#define bcm_ispunct(c)	((bcm_ismask(c)&(_BCM_P)) != 0)
#define bcm_isspace(c)	((bcm_ismask(c)&(_BCM_S)) != 0)
#define bcm_isupper(c)	((bcm_ismask(c)&(_BCM_U)) != 0)
#define bcm_isxdigit(c)	((bcm_ismask(c)&(_BCM_D|_BCM_X)) != 0)
#define bcm_tolower(c)	(bcm_isupper((c)) ? ((c) + 'a' - 'A') : (c))
#define bcm_toupper(c)	(bcm_islower((c)) ? ((c) + 'A' - 'a') : (c))

// lift from bcmutils.c

const unsigned char bcm_ctype[] = {

	_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,			/* 0-7 */
	_BCM_C, _BCM_C|_BCM_S, _BCM_C|_BCM_S, _BCM_C|_BCM_S, _BCM_C|_BCM_S, _BCM_C|_BCM_S, _BCM_C,
	_BCM_C,	/* 8-15 */
	_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,			/* 16-23 */
	_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,_BCM_C,			/* 24-31 */
	_BCM_S|_BCM_SP,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,		/* 32-39 */
	_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,			/* 40-47 */
	_BCM_D,_BCM_D,_BCM_D,_BCM_D,_BCM_D,_BCM_D,_BCM_D,_BCM_D,			/* 48-55 */
	_BCM_D,_BCM_D,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,			/* 56-63 */
	_BCM_P, _BCM_U|_BCM_X, _BCM_U|_BCM_X, _BCM_U|_BCM_X, _BCM_U|_BCM_X, _BCM_U|_BCM_X,
	_BCM_U|_BCM_X, _BCM_U, /* 64-71 */
	_BCM_U,_BCM_U,_BCM_U,_BCM_U,_BCM_U,_BCM_U,_BCM_U,_BCM_U,			/* 72-79 */
	_BCM_U,_BCM_U,_BCM_U,_BCM_U,_BCM_U,_BCM_U,_BCM_U,_BCM_U,			/* 80-87 */
	_BCM_U,_BCM_U,_BCM_U,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_P,			/* 88-95 */
	_BCM_P, _BCM_L|_BCM_X, _BCM_L|_BCM_X, _BCM_L|_BCM_X, _BCM_L|_BCM_X, _BCM_L|_BCM_X,
	_BCM_L|_BCM_X, _BCM_L, /* 96-103 */
	_BCM_L,_BCM_L,_BCM_L,_BCM_L,_BCM_L,_BCM_L,_BCM_L,_BCM_L, /* 104-111 */
	_BCM_L,_BCM_L,_BCM_L,_BCM_L,_BCM_L,_BCM_L,_BCM_L,_BCM_L, /* 112-119 */
	_BCM_L,_BCM_L,_BCM_L,_BCM_P,_BCM_P,_BCM_P,_BCM_P,_BCM_C, /* 120-127 */
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,		/* 128-143 */
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,		/* 144-159 */
	_BCM_S|_BCM_SP, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P,
	_BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P,	/* 160-175 */
	_BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P,
	_BCM_P, _BCM_P, _BCM_P, _BCM_P, _BCM_P,	/* 176-191 */
	_BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U,
	_BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U,	/* 192-207 */
	_BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_P, _BCM_U, _BCM_U, _BCM_U,
	_BCM_U, _BCM_U, _BCM_U, _BCM_U, _BCM_L,	/* 208-223 */
	_BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L,
	_BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L,	/* 224-239 */
	_BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_P, _BCM_L, _BCM_L, _BCM_L,
	_BCM_L, _BCM_L, _BCM_L, _BCM_L, _BCM_L /* 240-255 */
};

uint64_t
bcm_strtoull(const char *cp, char **endp, uint base)
{
	uint64_t result, last_result = 0, value;
	bool minus;

	minus = FALSE;

	while (bcm_isspace(*cp))
		cp++;

	if (cp[0] == '+')
		cp++;
	else if (cp[0] == '-') {
		minus = TRUE;
		cp++;
	}

	if (base == 0) {
		if (cp[0] == '0') {
			if ((cp[1] == 'x') || (cp[1] == 'X')) {
				base = 16;
				cp = &cp[2];
			} else {
				base = 8;
				cp = &cp[1];
			}
		} else
			base = 10;
	} else if (base == 16 && (cp[0] == '0') && ((cp[1] == 'x') || (cp[1] == 'X'))) {
		cp = &cp[2];
	}

	result = 0;

	while (bcm_isxdigit(*cp) &&
	       (value = bcm_isdigit(*cp) ? *cp-'0' : bcm_toupper(*cp)-'A'+10) < base) {
		result = result*base + value;
		/* Detected overflow */
		if (result < last_result && !minus) {
			if (endp) {
				/* Go to the end of current number */
				while (bcm_isxdigit(*cp)) {
					cp++;
				}
				*endp = DISCARD_QUAL(cp, char);
			}
			return (ulong)-1;
		}
		last_result = result;
		cp++;
	}

	if (minus)
		result = (ulong)(-(long)result);

	if (endp)
		*endp = DISCARD_QUAL(cp, char);

	return (result);
}

ulong
bcm_strtoul(const char *cp, char **endp, uint base)
{
	return (ulong) bcm_strtoull(cp, endp, base);
}

// ------ end of bcmutils.c

#define bcm_bprintf(b, fmt, ...)    pr_cont(fmt, ##__VA_ARGS__)

/*
 * tracked_data points to blocks of memory that contain instances of the tracked
 * structure type. For example, if you are tracking SCBs, these will have the
 * base and the end address of various "struct scb" pointers in memory. The name
 * is set during registration and used as a key. namelen is the length of the
 * name, including the terminating null character.
 */
typedef struct {
	uptr base;
	uptr end;
	const char *name;
	uint16_t namelen;
	bool occupied;
	bool st_chk;
} tracked_data;

typedef struct {
	uint16_t off;
	uint16_t sz;
	const char *name;
	uint16_t namelen;
} bucket_member;

#define MAX_TRACKED_MEMBERS 64
/*
 * When a unique data structure (denoted by 'name') is registered for the first
 * time, we create a dasan_bucket and allocate 8 bytes for each byte of the
 * tracked data structure. These 8 bytes, 'stats', correspond to load and store
 * stats of each byte of the data structure itself. The loads and stores
 * alternate in stats. So the layout is:
 * MSB ... store[2] load[2] store[1] load[1] store[0] load[0] (load[0] is LSB)
 */
typedef struct {
	const char *name;
	uint32_t len;
	bucket_member members[MAX_TRACKED_MEMBERS];
	uint16_t member_count;
	uint32_t *stats;
} dasan_bucket;

/*
 * At most MAX_TRACKED number of instances of any data structure kind is
 * tracked. This is to limit overhead and processing/looping.
 */
#define MAX_TRACKED 80

/*
 * You can track at most MAX_REGISTERED number of unique data structures. In
 * most cases, we will need 1 or 2. For example "scb primaries" and "scb
 * secondaries".
 */
#define MAX_REGISTERED 12

typedef struct {
	tracked_data tracked[MAX_TRACKED];
	dasan_bucket bucket[MAX_REGISTERED];
	uint16_t tracked_cnt;
	uint16_t registered_name_cnt;
	bool enabled;
	/*
	 * Using the BCM_SANITIZE_LIST env/make variable, passed to us as a
	 * macro, you can designate which type of things you want to track.
	 */
	const char *allowed[];
} dasan_info;

/* global context for dasan accounting */
dasan_info d = { .allowed = { BCM_SANITIZE_LIST, 0 } };

static dasan_bucket * noasan find_bucket(const char *name, uint16_t len)
{
	uint16_t i = 0;
	for (; i < d.registered_name_cnt; i++) {
		if (!strncmp(d.bucket[i].name, name, len)) {
			return &d.bucket[i];
		}
	}
	return NULL;
}

#define STATS_INDEX(off, t) (DASAN_MAX_TYPES * (off) + (t))

static void noasan update_bucket(dasan_bucket *b, uint32_t offset, dasan_type t)
{
	if (b->stats) {
		b->stats[STATS_INDEX(offset, t)]++;
	}
}

static void noasan dasan_report(uptr p, dasan_type t)
{
	uint16_t i = 0;
	if (!d.enabled) {
		return;
	}
	for (i = 0; i < MAX_TRACKED; i++) {
		if (!d.tracked[i].occupied) {
			continue;
		}
		if (p >= d.tracked[i].base && p < d.tracked[i].end) {
			dasan_bucket *b = find_bucket(d.tracked[i].name, d.tracked[i].namelen);
			if (b) {
				update_bucket(b, p - d.tracked[i].base, t);
				if (d.tracked[i].st_chk && (t ==  DASAN_STORE)) {
					do {} while (0);
				}
			}
			return;
		}
	}
}

static inline bool noasan registration_limit_reached(void)
{
	return d.registered_name_cnt == MAX_REGISTERED;
}

static inline bool noasan tracked_limit_reached(void)
{
	return d.tracked_cnt == MAX_TRACKED;
}

static inline bool noasan max_members_marked(dasan_bucket *b)
{
	return b->member_count == MAX_TRACKED_MEMBERS;
}

static void noasan alloc_stats(dasan_bucket *b, size_t len)
{
	b->stats = kcalloc(1, DASAN_MAX_TYPES * len * sizeof(*(b->stats)), GFP_KERNEL);
	if(b->stats == 0)
	    printk("%s() can't allocate size=%d!!!!\n", __FUNCTION__, (int)(DASAN_MAX_TYPES * len * sizeof(*(b->stats))));
	b->len = len;
}

static dasan_bucket * noasan register_name(const char *name, size_t len)
{
	dasan_bucket *b = &d.bucket[d.registered_name_cnt];

	if (len) {
		alloc_stats(b, len);
	}
	b->name = name;
	d.registered_name_cnt++;
	return b;
}

/* Return the number of rows printed, 0 or 1 */
static uint16_t noasan dump_row(struct bcmstrbuf *b, const char *container,
		const char *name, uint16_t reloffset,
		uint16_t offset, uint32_t val, char *access)
{
	if (val) {
		bcm_bprintf(b, "%10s | %24s | %2s | %5u | %5u | %10u\n",
				container, name, access, reloffset, offset, val);
		return 1;
	}
	return 0;
}

static const char * noasan get_name(dasan_bucket *b, uint16_t i, uint16_t *normalized_offset)
{
	/* if there is an offset at this offset, print its name */
	int16_t j = 0;
	for (; j < b->member_count; j++) {
		bucket_member *m = &b->members[j];

		if ((m->off <= i) && ((m->off + m->sz) > i)) {
			*normalized_offset = i - m->off;
			return m->name;
		}
	}
	*normalized_offset = i;
	return b->name;
}

static uint16_t noasan dump_bucket(struct bcmstrbuf *b, dasan_bucket *bkt, dasan_type t,
		uint16_t max_printable)
{
	static uint16_t i = 0;
	uint16_t j = 0, printed = 0;

	for (; i < bkt->len; i++) {
		const char *n;
		j = i;
		n = get_name(bkt, i, &j);
		if ((t == DASAN_LOAD) || (t == DASAN_MAX_TYPES)) {
			printed += dump_row(b, bkt->name, n, j, i,
					bkt->stats[STATS_INDEX(i, DASAN_LOAD)], "ld");
		}
		if ((t == DASAN_STORE) || (t == DASAN_MAX_TYPES)) {
			printed += dump_row(b, bkt->name, n, j, i,
					bkt->stats[STATS_INDEX(i, DASAN_STORE)], "st");
		}
		if (printed >= max_printable) {
			i++;
			return printed;
		}
	}
	/* reset the index if we printed everything we wanted to */
	i = 0;
	return printed;
}

static bool noasan already_marked(dasan_bucket *b, const char *mark, uint16_t marklen, uint16_t off)
{
	int16_t j = 0;
	for (; j < b->member_count; j++) {
		bucket_member *m = &b->members[j];

		if (marklen != m->namelen) {
			continue;
		}
		if (!strncmp(m->name, mark, marklen) && m->off == off) {
			return TRUE;
		}
	}
	return FALSE;
}

static bool noasan name_allowed(const char *n, uint16_t nl)
{
	uint8_t i = 0;

	/* command line supplied names start with user_ */
	if (!strncmp(n, "user_", sizeof("user_") - 1)) {
		return TRUE;
	}

	for (i = 0; d.allowed[i]; i++) {
		if (!strncmp(d.allowed[i], n, nl)) {
			return TRUE;
		}
	}
	return FALSE;
}

static void noasan print_separator(struct bcmstrbuf *b)
{
	int i = 0;
	for (; i < 72; i++) {
		bcm_bprintf(b, "-");
	}
	bcm_bprintf(b, "\n");
}

static void noasan print_tracked(struct bcmstrbuf *b)
{
	uint16_t i = 0;

	print_separator(b);
	bcm_bprintf(b, "%16s |   %16s |   %16s |   %s\n",
			"tracked: name", "base", "end", "st_chk");
	print_separator(b);

	for (i = 0; i < MAX_TRACKED; i++) {
		if (!d.tracked[i].occupied) {
			continue;
		}
		bcm_bprintf(b, "%16s | 0x%016lx | 0x%016lx | %d\n",
				d.tracked[i].name,
				d.tracked[i].base,
				d.tracked[i].end,
				d.tracked[i].st_chk);
	}
}

static void noasan print_registered(struct bcmstrbuf *b)
{
	uint16_t i = 0;

	print_separator(b);
	bcm_bprintf(b, "%16s | %10s | %10s | %10s\n",
			"registered: name", "len", "members", "tracking?");
	print_separator(b);

	for (i = 0; i < d.registered_name_cnt; i++) {
		bcm_bprintf(b, "%16s | %10u | %10u | %10s\n",
				d.bucket[i].name,
				d.bucket[i].len,
				d.bucket[i].member_count,
				d.bucket[i].stats ? "yes" : "no");
	}
}

static void noasan print_members(struct bcmstrbuf *b)
{
	uint16_t i = 0, j = 0;

	for (i = 0; i < d.registered_name_cnt; i++) {
		if (!d.bucket[i].member_count) {
			continue;
		}
		print_separator(b);
		bcm_bprintf(b, "%16s | %30s | %8s | %8s\n",
				"member:name", "name", "offset", "size");
		print_separator(b);

		for (j = 0; j < d.bucket[i].member_count; j++) {
			bcm_bprintf(b, "%16s | %30s | %8u | %8u\n",
					d.bucket[i].name,
					d.bucket[i].members[j].name,
					d.bucket[i].members[j].off,
					d.bucket[i].members[j].sz);
		}
	}
}

static uint16_t noasan first_free_index(void)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TRACKED && d.tracked[i].occupied; i++) {
	}
	return i;
}

/*
 * Public API: When an SCB is initialized in sysmem, register it with the DASAN
 * system.
 */
static void noasan _dasan_register(uptr base, size_t len, const char *name,
		uint16_t namelen, bool st_chk)
{
	dasan_bucket *b;
	uint16_t t;

	if (tracked_limit_reached() || !name_allowed(name, namelen)) {
		return;
	}

	if (!(b = find_bucket(name, namelen))) {
		if (registration_limit_reached()) {
			return;
		}
		register_name(name, len);
	} else {
		/*
		 * if offsets have been marked before any instance has been
		 * registered, we will have a name, but no length. So even when
		 * we find an initialized bucket, put down the length of the
		 * structure on an actual instance registration.
		 */
		if (!b->stats) {
			alloc_stats(b, len);
		}
	}

	t = first_free_index();

	d.tracked[t].base = base;
	d.tracked[t].end = base + len;
	d.tracked[t].name = name;
	d.tracked[t].occupied = TRUE;
	d.tracked[t].st_chk = st_chk;
	d.tracked[t].namelen = namelen;
	d.tracked_cnt++;
}

void noasan dasan_register(uptr base, size_t len, const char *name, uint16_t namelen)
{
	_dasan_register(base, len, name, namelen, FALSE);
}

void noasan dasan_register_st(uptr base, size_t len, const char *name, uint16_t namelen)
{
	_dasan_register(base, len, name, namelen, TRUE);
}

void noasan dasan_unregister(uptr base)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TRACKED; i++) {
		if (!d.tracked[i].occupied) {
			continue;
		}
		if (d.tracked[i].base == base) {
			 d.tracked[i].occupied = FALSE;
			 d.tracked_cnt--;
			 return;
		}
	}
}

void noasan dasan_mark_offset(uint16_t off, uint16_t sz, const char *name, uint16_t namelen,
		const char *mark, uint16_t marklen)
{
	dasan_bucket *b;

	if (!(b = find_bucket(name, namelen))) {
		if (registration_limit_reached()) {
			return;
		}
		/*
		 * you're allowed to mark offset before any instances have been
		 * registered.
		 */
		b = register_name(name, 0);
	}
	if (max_members_marked(b)) {
		return;
	}
	if (!already_marked(b, mark, marklen, off)) {
		b->members[b->member_count].off = off;
		b->members[b->member_count].sz = sz;
		b->members[b->member_count].name = mark;
		b->members[b->member_count].namelen = marklen;
		b->member_count++;
	}
}

void noasan dasan_set(bool enable)
{
	d.enabled = enable;
}

void noasan dasan_clr(char *name, uint16_t namelen)
{
	uint16_t i = 0;
	for (; i < d.registered_name_cnt; i++) {
		if (((name && !strncmp(d.bucket[i].name, name, namelen)) ||
			(!name && d.bucket[i].len)) && d.bucket[i].stats) {
			memset(d.bucket[i].stats, 0, DASAN_MAX_TYPES * d.bucket[i].len *
					sizeof(*(d.bucket[i].stats)));
		}
	}
}

void noasan dasan_dump_info(struct bcmstrbuf *b)
{
	bcm_bprintf(b, "Status: %s\n", d.enabled ? "enabled" : "disabled");

	if (d.tracked_cnt) {
		print_tracked(b);
	}

	if (d.registered_name_cnt) {
		print_registered(b);
		print_members(b);
	}
}

/*
 * How many rows can we print before we exhaust the dongle's 16K buffer?
 * Assume we don't exceed 80 characters per row because we're good citizens.
 * So the math is:
 * 16383 / 80 = 204
 * Reserve a couple of lines for bad math and the continuation character,
 * we have 202
 */
#define MAX_ROWS_PRINTABLE 0xffff
int noasan dasan_dump(struct bcmstrbuf *b, char *name, uint16_t namelen, dasan_type t)
{
	static uint16_t i = 0;
	uint16_t printed = 0;
	for (; i < d.registered_name_cnt; i++) {
		if (!namelen || !strncmp(d.bucket[i].name, name, namelen)) {
			printed += dump_bucket(b, &d.bucket[i], t, MAX_ROWS_PRINTABLE - printed);

			if (printed >= MAX_ROWS_PRINTABLE) {
				bcm_bprintf(b, "%c", 0xff);
				return 0;
			}
		}
	}

	i = 0;
	return 0;
}

/*
 * Standard ASAN API, in the __asan namespace
 */
#define __ASAN_FUNC(type, sz, TYPE)                           \
	void noasan __asan_report_##type##sz(void* p)                 \
	{                                                     \
		dasan_report((unsigned long)p, DASAN_##TYPE);                \
	}                                                     \
	void noasan __asan_##type##sz(void* p)                        \
	{                                                     \
		dasan_report((unsigned long)p, DASAN_##TYPE);                \
	}

__ASAN_FUNC(load, 1, LOAD);
__ASAN_FUNC(load, 2, LOAD);
__ASAN_FUNC(load, 4, LOAD);
__ASAN_FUNC(load, 8, LOAD);
__ASAN_FUNC(load, 16, LOAD);
__ASAN_FUNC(store, 1, STORE);
__ASAN_FUNC(store, 2, STORE);
__ASAN_FUNC(store, 4, STORE);
__ASAN_FUNC(store, 8, STORE);
__ASAN_FUNC(store, 16, STORE);

void noasan __asan_report_load_n(void* p, long int sz)
{
	dasan_report((unsigned long)p, DASAN_LOAD);
}

void noasan __asan_report_store_n(void* p, long int sz)
{
	dasan_report((unsigned long)p, DASAN_STORE);
}

void noasan __asan_loadN(void* p, long int sz)
{
	dasan_report((unsigned long)p, DASAN_LOAD);
}

void noasan __asan_storeN(void* p, long int sz)
{
	dasan_report((unsigned long)p, DASAN_STORE);
}

/* Stubs for unused __asan interface */
void noasan __asan_stack_free_0(uptr u, size_t sz) {}
void noasan __asan_stack_free_1(uptr u, size_t sz) {}
void noasan __asan_stack_free_2(uptr u, size_t sz) {}
void noasan __asan_stack_free_3(uptr u, size_t sz) {}
void noasan __asan_stack_free_4(uptr u, size_t sz) {}
void noasan __asan_stack_free_5(uptr u, size_t sz) {}
void noasan __asan_stack_free_6(uptr u, size_t sz) {}
void noasan __asan_stack_free_7(uptr u, size_t sz) {}
uptr noasan __asan_stack_malloc_0(size_t sz) { return 0; }
uptr noasan __asan_stack_malloc_1(size_t sz) { return 0; }
uptr noasan __asan_stack_malloc_2(size_t sz) { return 0; }
uptr noasan __asan_stack_malloc_3(size_t sz) { return 0; }
uptr noasan __asan_stack_malloc_4(size_t sz) { return 0; }
uptr noasan __asan_stack_malloc_5(size_t sz) { return 0; }
uptr noasan __asan_stack_malloc_6(size_t sz) { return 0; }
uptr noasan __asan_stack_malloc_7(size_t sz) { return 0; }
void noasan __asan_unpoison_stack_memory(void* addr, long int size) {}
void noasan __asan_version_mismatch_check_v8() {}
int __asan_option_detect_stack_use_after_return;
#if defined(CONFIG_BCM947622) || defined(CONFIG_BCM963178) || defined(CONFIG_BCM96766) || defined(CONFIG_BCM96764) || defined(CONFIG_BCM96756) || defined(CONFIG_BCM96855)
#else
void noasan __aeabi_unwind_cpp_pr0() {}
void noasan __aeabi_unwind_cpp_pr1() {}
#endif
void noasan __asan_init() {}
void noasan __asan_poison_stack_memory(void* addr, long int size) {}
void noasan __asan_register_globals(void* globals, long int n) {}
void noasan __asan_unregister_globals(void* a, long int b) {}
void noasan __asan_handle_no_return(void) {}
void noasan __asan_allocas_unpoison(void * a, size_t b) {}
void noasan __asan_alloca_poison(void * a, size_t b) {}

char *heatmap_help = 
        "   echo heatmap <opts> > /proc/driver/heatmap/cmd\n"
        "           -e               - Enable data struct hit counting\n"
        "           -d               - Disable data struct hit counting\n"
        "           -c               - Clear data struct hit counting\n"
        "           -i               - Dump internal information\n"
        "           -r <addr> <len>  - Register struct\n"
        "           -u <addr>        - Unregister struct\n"
        "           -t 0|1|2         - Type of access (0-load 1-store 2-both) to dump\n"
        "           -n <name>        - Limit dump to specified name struct\n";

int bcm_asan_dump_heatmap(char *buf, struct bcmstrbuf *b)
{
	dasan_type t = DASAN_MAX_TYPES;
	char *args = NULL, *next = NULL, *name = NULL;
	uint16_t namesz = 0, len = 0;
	uptr addr = 0;

	args = buf;

	while (args && *args) {
		/* enable and return, do not print */
		if (!strncmp(args, "-e", 2)) {
			dasan_set(TRUE);
			return 0;
		}
		/* disable and return, do not print */
		if (!strncmp(args, "-d", 2)) {
			dasan_set(FALSE);
			return 0;
		}
		/* clear and return, do not print */
		if (!strncmp(args, "-c", 2)) {
			dasan_clr(NULL, 0);
			return 0;
		}
		if (!strncmp(args, "-i", 2)) {
			dasan_dump_info(b);
			return 0;
		}
		if (!strncmp(args, "-r", 2)) {
			args = args + 2;
			addr =  bcm_strtoul(args, &next, 16);
			args = next;
			len = bcm_strtoul(args, &next, 10);

			/* advance args to the next token */
			while ((*(++args) != ' ') && (*args != '\0')) {
			}
			if (*args) {
				*args = '\0';
				args++;
				continue;
			} else {
				break;
			}
		}
		if (!strncmp(args, "-u", 2)) {
			args = args + 2;
			addr =  bcm_strtoul(args, &next, 16);
			args = next;
			if (addr) {
				dasan_unregister(addr);
			}
			return 0;
		}
		if (!strncmp(args, "-t", 2)) {
			args = args + 2;
			t = MIN(t, bcm_strtoul(args, &next, 10));
			args = next;
			continue;
		}
		if (!strncmp(args, "-n", 2)) {
			args = args + 3;
			name = args;
			/* advance args to the next token */
			while ((*(++args) != ' ') && (*args != '\0')) {
			}
			if (*args) {
				/* terminate 'name' and advance */
				*args = '\0';
				args++;
				continue;
			} else {
				/* name is already terminated */
				break;
			}
		}
		if (!strncmp(args, "-",1)) {
			pr_info("%s",heatmap_help);
			return 0;
		}
		/* check for the end of args */
		if (!strncmp(args, " ", 2)) {
			break;
		}
		args++;
	}
	if (name) {
		namesz = strlen(name) + 1;
	}

	if (addr && len) {
		if (name) {
			char *user_name;
			/* allocate permanent space for name, append user_ */
			namesz = namesz + strlen("user_");
			/* [coverity:leaked_storage] */
#if 0
			user_name = MALLOCZ(wlc->osh, namesz); /* will intentionally leak */
#else
			user_name = kcalloc(1, namesz, GFP_KERNEL); /* will intentionally leak */
#endif
			snprintf(user_name, namesz, "user_%s", name);
			dasan_register(addr, len, user_name, namesz);
		}
		return 0;
	}
	return dasan_dump(b, name, namesz, t);
}
EXPORT_SYMBOL(dasan_register);
EXPORT_SYMBOL(dasan_unregister);
EXPORT_SYMBOL(bcm_asan_dump_heatmap);
EXPORT_SYMBOL(__asan_init);
EXPORT_SYMBOL(__asan_load1);
EXPORT_SYMBOL(__asan_load2);
EXPORT_SYMBOL(__asan_load4);
EXPORT_SYMBOL(__asan_load8);
EXPORT_SYMBOL(__asan_load16);
EXPORT_SYMBOL(__asan_loadN);
EXPORT_SYMBOL(__asan_store1);
EXPORT_SYMBOL(__asan_store2);
EXPORT_SYMBOL(__asan_store4);
EXPORT_SYMBOL(__asan_store8);
EXPORT_SYMBOL(__asan_store16);
EXPORT_SYMBOL(__asan_storeN);
EXPORT_SYMBOL(__asan_handle_no_return);
EXPORT_SYMBOL(__asan_version_mismatch_check_v8);

// ---- proc file related
#include "proc_cmd.h"
#include <linux/proc_fs.h>

#define PROC_DIR           "driver/heatmap"
#define CMD_PROC_FILE      "cmd"

static struct proc_dir_entry *proc_dir;
static struct proc_dir_entry *cmd_proc_file;


static int bcm_asan_proc_cmd_heatmap(int argc, char *argv[])
{
    int ndx;

    for (ndx = 1; ndx < argc; ndx++)
        argv[ndx][-1] = ' ';

    return bcm_asan_dump_heatmap(argv[1], NULL);
}

static struct proc_cmd_ops command_entries[] = {
    { .name = "heatmap", .do_command	= bcm_asan_proc_cmd_heatmap},
};

static struct proc_cmd_table heatmap_command_table = {
    .module_name = "BCM_HEATMAP",
    .size = ARRAY_SIZE(command_entries),
    .ops = command_entries
};

static void bcm_asan_proc_exit(void)
{
    if (cmd_proc_file) 
    {
        remove_proc_entry(CMD_PROC_FILE, proc_dir);
        cmd_proc_file = NULL;
    }	
    if (proc_dir)
    {
        remove_proc_entry(PROC_DIR, NULL);
        proc_dir = NULL;
    }	
}

int __init bcm_asan_proc_init(void)
{
    int status = 0;

    proc_dir = proc_mkdir(PROC_DIR, NULL);
    if (!proc_dir) 
    {
        pr_err("Failed to create PROC directory %s.\n",
            PROC_DIR);
        goto error;
    }
    cmd_proc_file = proc_create_cmd(CMD_PROC_FILE, proc_dir,
        &heatmap_command_table);
    if (!cmd_proc_file) 
    {
        pr_err("Failed to create %s\n", CMD_PROC_FILE);
        goto error;
    }

    return status;

error:
    if (proc_dir)
        bcm_asan_proc_exit();

    status = -EIO;
    return status;
}

late_initcall(bcm_asan_proc_init);