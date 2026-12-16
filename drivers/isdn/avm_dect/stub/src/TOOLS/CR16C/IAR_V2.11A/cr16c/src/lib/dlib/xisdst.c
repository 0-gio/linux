/* _Isdst function */
#include <stdlib.h>
#include "xmtloc.h"
#include "xtls.h"
#include "xtime.h"
#include <yfuns.h>
_STD_BEGIN

typedef const char *_Isdst_dst_t;
typedef Dstrule *_Isdst_rules_t;

static void free_tls(void *ptr)
	{	/* free any storage pointed at by thread-local rules */
	_Isdst_rules_t *prules = (_Isdst_rules_t *)ptr;

	free(*prules);
	}

_TLS_DATA_DEF(static, _Isdst_dst_t, _Isdst_olddst, 0);
#if _DLIB_THREAD_SUPPORT == 3
_TLS_DATA_DEF_DT(, _Isdst_rules_t, _Isdst_rules, 0, free_tls);
#else
_TLS_DATA_DEF_DT(static, _Isdst_rules_t, _Isdst_rules, 0, free_tls);
#endif

int _Isdst(const struct tm *t)
	{	/* test whether Daylight Savings Time in effect */
	Dstrule *pr;
	_Isdst_dst_t *polddst = _TLS_DATA_PTR(_Isdst_dst_t, _Isdst_olddst);
	_Isdst_rules_t *prules = _TLS_DATA_PTR(_Isdst_rules_t, _Isdst_rules);
        char const * * ptzone = _TLS_DATA_PTR(char const *, _TzoneStr);
        char const * * pisdst = _TLS_DATA_PTR(char const *, _IsdstStr);

	if (*polddst != *pisdst)
		{	/* find current dst_rules */
		if ((*pisdst)[0] == '\0')
			{	/* look beyond time_zone info */
			int n;

			if ((*ptzone)[0] == '\0')
				*ptzone = __getzone();
			*pisdst = _Gettime(*ptzone, 3, &n);
			if ((*pisdst)[0] != '\0')
				--(*pisdst);	/* point to delimiter */
			}
		if ((pr = _Getdst((*pisdst))) == 0)
			return (-1);
		free(*prules);
		*prules = pr;
		*polddst = (*pisdst);
		}
	 {	/* check time against rules */
	int ans = 0;
	const int d0 = _Daysto(t->tm_year, 0);
	const int hour = t->tm_hour + 24 * t->tm_yday;
	const int wd0 = (365L * t->tm_year + d0 + WDAY) % 7 + 14;

	for (pr = *prules; pr->wday != (unsigned char)-1; ++pr)
		if (pr->year <= t->tm_year)
			{	/* found early enough year */
			int rday = _Daysto(t->tm_year, pr->mon) - d0
				 + pr->day;

			if (0 < pr->wday)
				{	/* shift to specific weekday */
				int wd = (rday + wd0 - pr->wday) % 7;

				rday += wd == 0 ? 0 : 7 - wd;
				if (pr->wday <= 7)
					rday -= 7;	/* strictly before */
				}
			if (hour < rday * 24 + pr->hour)
				return (ans);
			ans = pr->year == (pr + 1)->year ? !ans : 0;
			}
	return (ans);
	 }
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
