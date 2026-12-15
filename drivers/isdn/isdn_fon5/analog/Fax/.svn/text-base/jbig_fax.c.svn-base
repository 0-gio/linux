/*===========================================================================*\
JBIG nach ITU T.85

	Adapted:		17.06.1999	by	-sb-
	Last Update:	15.07.1999	by	-sb-
\*===========================================================================*/
#ifdef JBIG_T85

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "faxcapi.h"
#include "t30.h"
#include "modem.h"
#include "fdebug.h"
#include "revbyte.h"

#include "jbig_fax.h"

#define TPB2CX  0x195  /* contexts for TP special pixels */
#define TPB3CX  0x0e5
#define TPDCX   0xc3f

/* marker codes */
#define MARKER_STUFF    0x00
#define MARKER_RESERVE  0x01
#define MARKER_SDNORM   0x02
#define MARKER_SDRST    0x03
#define MARKER_ABORT    0x04
#define MARKER_NEWLEN   0x05
#define MARKER_ATMOVE   0x06
#define MARKER_COMMENT  0x07
#define MARKER_ESC      0xff


#define remove_zeros(s)	(s)->zeros_out_todo = 0

/*
 * the following array specifies for each combination of the 3
 * ordering bits, which ii[] variable represents which dimension
 * of s->sde_stripe.
 */
static const int Jindex[8][3] = {
  { 2, 1, 0 },    /* no ordering bit set */
  { -1, -1, -1},  /* SMID -> illegal combination */
  { 2, 0, 1 },    /* ILEAVE */
  { 1, 0, 2 },    /* SMID + ILEAVE */
  { 0, 2, 1 },    /* SEQ */
  { 1, 2, 0 },    /* SEQ + SMID */
  { 0, 1, 2 },    /* SEQ + ILEAVE */
  { -1, -1, -1 }  /* SEQ + SMID + ILEAVE -> illegal combination */
};

void	checkEOL	( T30PARAMS *tp, CSFF *pr );

/*===========================================================================*\
	Output function for one byte
\*===========================================================================*/
static void byte_output(T30PARAMS *tp, CSFF *tf, struct jbg_enc_state *s, int byte)
{
	if (byte == 0 && s->last_byte_out != 0xff) {
		s->zeros_out_todo++;
	}
	else {
		while (s->zeros_out_todo--) tp->EnqCode( tp, tf, 8, (unsigned)0x0000 );
		tp->EnqCode( tp, tf, 8, (unsigned)REVBYTE[byte & 0xff] << 8 );
		s->zeros_out_todo = 0;
	}
	s->last_byte_out = byte;
}


/*
 * The next functions implement the arithmedic encoder
 * required for JBIG. The same algorithm is also used in the arithmetic
 * variant of JPEG.
 */

static void arith_encode_init(struct jbg_arenc_state *s, unsigned reuse_st)
{
  unsigned i;

  if (!reuse_st)
    for (i = 0; i < 4096; s->st[i++] = 0);
  s->c = 0;
  s->a = 0x10000L;
  s->sc = 0;
  s->ct = 11;
  s->buffer = -1;    /* empty */

  return;
}


static void arith_encode_flush(T30PARAMS *tp, CSFF *tf, struct jbg_arenc_state *s)
{
  unsigned long temp;

  /* find the s->c in the coding interval with the largest
   * number of trailing zero bits */
  if ((temp = (s->a - 1 + s->c) & 0xffff0000L) < s->c)
    s->c = temp + 0x8000;
  else
    s->c = temp;
  /* send remaining bytes to output */
  s->c <<= s->ct;
  if (s->c & 0xf8000000L) {
    /* one final overflow has to be handled */
    if (s->buffer >= 0) {
      byte_output(tp, tf, s->file, s->buffer + 1);
      if (s->buffer + 1 == MARKER_ESC)
	byte_output(tp, tf, s->file, MARKER_STUFF);
    }
    /* output 0x00 bytes only when more non-0x00 will follow */
    if (s->c & 0x7fff800L)
      for (; s->sc; --s->sc)
	byte_output(tp, tf, s->file, 0x00);
  } else {
    if (s->buffer >= 0)
      byte_output(tp, tf, s->file, s->buffer);
    /* T.82 figure 30 says buffer+1 for the above line! Typo? */
    for (; s->sc; --s->sc) {
      byte_output(tp, tf, s->file, 0xff);
      byte_output(tp, tf, s->file, MARKER_STUFF);
    }
  }
  /* output final bytes only if they are not 0x00 */
  if (s->c & 0x7fff800L) {
    byte_output(tp, tf, s->file, ((unsigned)s->c >> 19) & 0xff);
    if (((s->c >> 19) & 0xff) == MARKER_ESC)
      byte_output(tp, tf, s->file, MARKER_STUFF);
    if (s->c & 0x7f800L) {
      byte_output(tp, tf, s->file, ((unsigned)s->c >> 11) & 0xff);
      if (((s->c >> 11) & 0xff) == MARKER_ESC)
	byte_output(tp, tf, s->file, MARKER_STUFF);
    }
  }

  return;
}


static void arith_encode(T30PARAMS *tp, CSFF *tf, struct jbg_arenc_state *s, unsigned cx, unsigned pix)
{
  extern const unsigned short jbg_lsz[];
  extern const unsigned char jbg_nmps[], jbg_nlps[];
  register unsigned lsz, ss;
  register unsigned char *st;
  unsigned long temp;

  assert(cx < 4096);
  st = s->st + cx;
  ss = *st & 0x7f;
  assert(ss < 113);
  lsz = jbg_lsz[ss];

  if (((pix << 7) ^ s->st[cx]) & 0x80) {
    /* encode the less probable symbol */
    if ((s->a -= lsz) >= lsz) {
      /* If the interval size (lsz) for the less probable symbol (LPS)
       * is larger than the interval size for the MPS, then exchange
       * the two symbols for coding efficiency, otherwise code the LPS
       * as usual: */
      s->c += s->a;
      s->a = lsz;
    }
    /* Check whether MPS/LPS exchange is necessary
     * and chose next probability estimator status */
    *st &= 0x80;
    *st ^= jbg_nlps[ss];
  } else {
    /* encode the more probable symbol */
    if ((s->a -= lsz) & 0xffff8000L)
      return;   /* A >= 0x8000 -> ready, no renormalization required */
    if (s->a < lsz) {
      /* If the interval size (lsz) for the less probable symbol (LPS)
       * is larger than the interval size for the MPS, then exchange
       * the two symbols for coding efficiency: */
      s->c += s->a;
      s->a = lsz;
    }
    /* chose next probability estimator status */
    *st &= 0x80;
    *st |= jbg_nmps[ss];
  }

  /* renormalization of coding interval */
  do {
    s->a <<= 1;
    s->c <<= 1;
    --s->ct;
    if (s->ct == 0) {
      /* another byte is ready for output */
      temp = s->c >> 19;
      if (temp & 0xffffff00L) {
	/* handle overflow over all buffered 0xff bytes */
	if (s->buffer >= 0) {
	  ++s->buffer;
	  byte_output(tp, tf, s->file, s->buffer);
	  if (s->buffer == MARKER_ESC)
	    byte_output(tp, tf, s->file, MARKER_STUFF);
	}
	for (; s->sc; --s->sc)
	  byte_output(tp, tf, s->file, 0x00);
	s->buffer = (unsigned)temp & 0xff;  /* new output byte, might overflow later */
	assert(s->buffer != 0xff);
	/* can s->buffer really never become 0xff here? */
      } else if (temp == 0xff) {
	/* buffer 0xff byte (which might overflow later) */
	++s->sc;
      } else {
	/* output all buffered 0xff bytes, they will not overflow any more */
	if (s->buffer >= 0)
	  byte_output(tp, tf, s->file, s->buffer);
	for (; s->sc; --s->sc) {
	  byte_output(tp, tf, s->file, 0xff);
	  byte_output(tp, tf, s->file, MARKER_STUFF);
	}
	s->buffer = (unsigned)temp;   /* buffer new output byte (can still overflow) */
      }
      s->c &= 0x7ffffL;
      s->ct = 8;
    }
  } while (s->a < 0x8000);

  return;
}


/*===========================================================================*\
	Creates the Header of a bi-level image entity (BIE)
\*===========================================================================*/
void JBIGMakeBIH( T30PARAMS *tp, CSFF *tf, struct jbg_enc_state *s )
{
  unsigned i;
  unsigned char bih[20];

  /* output BIH */
  bih[0] = 0;
  bih[1] = 0;
  bih[2] = 1;
  bih[3] = 0;
  bih[4] = (unsigned char) ( s->xd >> 24 );
  bih[5] = (unsigned char) ( (s->xd >> 16) & 0xff );
  bih[6] = (unsigned char) ( (s->xd >> 8) & 0xff );
  bih[7] = (unsigned char) ( s->xd & 0xff );
  bih[8] = (unsigned char) ( s->yd >> 24 );
  bih[9] = (unsigned char) ( (s->yd >> 16) & 0xff );
  bih[10] = (unsigned char) ( (s->yd >> 8) & 0xff );
  bih[11] = (unsigned char) ( s->yd & 0xff );
  bih[12] = (unsigned char) ( s->l0 >> 24 );
  bih[13] = (unsigned char) ( (s->l0 >> 16) & 0xff );
  bih[14] = (unsigned char) ( (s->l0 >> 8) & 0xff );
  bih[15] = (unsigned char) ( s->l0 & 0xff );
  bih[16] = (unsigned char) s->mx;
  bih[17] = (unsigned char) s->my;
  bih[18] = (unsigned char) s->order;
  bih[19] = (unsigned char) ( s->options & 0x7f );
  for (i=0; i<20; i++) tp->EnqCode ( tp, tf, 8, (unsigned)REVBYTE[bih[i] & 0xff] << 8 );
}

/*===========================================================================*\
	Initialize the JBIG-Stripe-Encoder
\*===========================================================================*/
void InitJBIGEncoder( struct jbg_enc_state *s )
{
  unsigned order;

  debug_S("!!! INIT T.85 Encoder !!!\n");

  s->xd = MAX_X;
  s->yd = 0xffffffff;

  s->l0 = 128;
  s->mx = 127;
  s->my = 0;
  s->order = 0;
  s->options = JBG_TPBON | JBG_VLENGTH;

/*---------------------------------------------------------------------------*/
  /* some sanity checks */
  s->order &= JBG_HITOLO | JBG_SEQ | JBG_ILEAVE | JBG_SMID;
  order = s->order & (JBG_SEQ | JBG_ILEAVE | JBG_SMID);
  if (Jindex[order][0] < 0)
    s->order = order = JBG_SMID | JBG_ILEAVE;
  if (s->mx > MX_MAX)
    s->mx = MX_MAX;
  s->my = 0;
  if (s->mx && s->mx < ((s->options & JBG_LRLTWO) ? 5U : 3U))
    s->mx = 0;

/*---------------------------------------------------------------------------*/
  s->zeros_out_todo	= 0;
  s->last_byte_out	= 0;
  s->stripe_pos		= 0;
  s->line_pos		= 0;
  s->byte_pos		= 0;
  s->bit_pos		= 0;
  memset(DATA_L3(s), 0, sizeof(unsigned char)*MAX_X_BYTES);
}

/*===========================================================================*\
	Encodes one line
\*===========================================================================*/
static void JBIGLineEncoder( T30PARAMS *tp, CSFF *tf, struct jbg_enc_state *s )
{
  unsigned char *hp, *p1, *q1;
  unsigned long line_h1, line_h2, line_h3;
  unsigned long j;
  unsigned long cmin, cmax, clmin, clmax;
  unsigned t, tmax;
  struct jbg_arenc_state *se;
/*---------- ext. for mx > 23 -----------------------------------------------*/
  unsigned shift=0;
  unsigned long line_1b, line_1c, line_1d, line_1e;
  unsigned long *pline=&line_h1;
/*---------------------------------------------------------------------------*/

  se = &(s->s);
  /* pointer to first image byte of highres stripe */
  hp = DATA_L3(s);

  if (s->line_pos == 0) {
	  /* current line number in highres image */
	  s->y = s->stripe_pos * s->l0;

	  /* initialize arithmetic encoder */
	  arith_encode_init(se, s->stripe_pos != 0);
	  se->file = s;

	  /* initialize adaptive template movement algorithm */
	  s->c_all = 0;
	  for (t = 0; t <= s->mx; t++)
		s->c[t] = 0;
	  if (s->stripe_pos == 0)
		s->tx = 0;
	  s->new_tx = -1;
	  s->at_determined = 0;  /* we haven't yet decided the template move */
	  if (s->mx == 0)
		s->at_determined = 1;

	  /* initialize typical prediction */
	  if (s->stripe_pos == 0)
		s->ltp_old = 0;
	  else {
		s->ltp_old = 1;
		p1 = hp - MAX_X_BYTES;
		if (s->y > 1) {
		  q1 = p1 - MAX_X_BYTES;
		  while (p1 < hp && (s->ltp_old = (*p1++ == *q1++)) != 0);
		} else
		  while (p1 < hp && (s->ltp_old = (*p1++ == 0)) != 0);
	  }

	  /* initialize 'loop' */
	  s->i = 0;
  }

    /*
     *  Encode layer
     */

    if (s->i < s->l0 && s->y < MAX_Y) {

      /* check whether it is worth to perform an ATMOVE */
      if (!s->at_determined && s->c_all > 2048) {
	cmin = clmin = 0xffffffffL;
	cmax = clmax = 0;
	tmax = 0;
	for (t = (s->options & JBG_LRLTWO) ? 5 : 3; t <= s->mx; t++) {
	  if (s->c[t] > clmax) clmax = s->c[t];
	  if (s->c[t] < clmin) clmin = s->c[t];
	  if (s->c[t] > s->c[tmax]) tmax = t;
	}
	cmin = (s->c[0] < clmin) ? s->c[0] : clmin;
	cmax = (s->c[0] > clmax) ? s->c[0] : clmax;
	/* #sb: clmin,clmax <-> cmin,cmax waren laut T.82 vertauscht */
	if (s->c_all - cmax < (s->c_all >> 3) &&
	    cmax - s->c[s->tx] > s->c_all - cmax &&
	    cmax - s->c[s->tx] > (s->c_all >> 4) &&
	    cmax - (s->c_all - s->c[s->tx]) > s->c_all - cmax &&
	    cmax - (s->c_all - s->c[s->tx]) > (s->c_all >> 4) &&
	    cmax - cmin > (s->c_all >> 2) &&
	    (s->tx || clmax - clmin > (s->c_all >> 3))) {
	  /* we have decided to perform an ATMOVE */
	  s->new_tx = tmax;
	}
	s->at_determined = 1;
      }

      /* typical prediction */
      if (s->options & JBG_TPBON) {
	unsigned ltp = 1;
	p1 = hp;
	if (s->y > 0) {
	  q1 = hp - MAX_X_BYTES;
	  while (q1 < hp && (ltp = (*p1++ == *q1++)) != 0);
	} else
	  while (p1 < hp + MAX_X_BYTES && (ltp = (*p1++ == 0)) != 0);
	arith_encode(tp, tf, se, (s->options & JBG_LRLTWO) ? TPB2CX : TPB3CX,
		     ltp == s->ltp_old);
	s->ltp_old = ltp;
	if (ltp) {
	  /* skip next line */
	  goto ltp_continue;
	}
      }

      /*
       * Layout of the variables line_h1, line_h2, line_h3, which contain
       * as bits the neighbour pixels of the currently coded pixel X:
       *
       *          76543210765432107654321076543210     line_h3
       *          76543210765432107654321076543210     line_h2
       *  76543210765432107654321X76543210             line_h1
       */

      line_h1 = line_h2 = line_h3 = 0;
      if (s->y > 0) line_h2 = (long)*(hp - MAX_X_BYTES) << 8;
      if (s->y > 1) line_h3 = (long)*(hp - MAX_X_BYTES - MAX_X_BYTES) << 8;

/*---------- ext. for mx > 23 -----------------------------------------------*/
	  line_1b = line_1c = line_1d = line_1e = 0;
	  if (s->tx) {
		  shift = s->tx + 8;
		  pline = &line_h1;
  			   if (shift >= 128) { pline = &line_1e; shift -= 128; }
  		  else if (shift >=  96) { pline = &line_1d; shift -=  96; }
		  else if (shift >=  64) { pline = &line_1c; shift -=  64; }
		  else if (shift >=  32) { pline = &line_1b; shift -=  32; }
	  }
/*---------------------------------------------------------------------------*/

      /* encode line */
      for (j = 0; j < MAX_X; hp++) {
	line_h1 |= *hp;
	if (j < MAX_X - 8 && s->y > 0) {
	  line_h2 |= *(hp - MAX_X_BYTES + 1);
	  if (s->y > 1)
	    line_h3 |= *(hp - MAX_X_BYTES - MAX_X_BYTES + 1);
	}
	if (s->options & JBG_LRLTWO) {
	  /* two line template */
	  do {
		if (s->tx) {
/*---------- ext. for mx > 23 -----------------------------------------------*/
		  line_1e = (line_1e << 1) | (line_1d >> 31)&1;
		  line_1d = (line_1d << 1) | (line_1c >> 31)&1;
		  line_1c = (line_1c << 1) | (line_1b >> 31)&1;
		  line_1b = (line_1b << 1) | (line_h1 >> 31)&1;
/*---------------------------------------------------------------------------*/
		  line_h1 <<= 1;  line_h2 <<= 1;  line_h3 <<= 1;
	      arith_encode(tp, tf, se, (unsigned)(((line_h2 >> 10) & 0x3e0) |
				(((*pline >> shift) & 0x001) << 4) |
				((line_h1 >>  9) & 0x00f)),
				(unsigned)(line_h1 >> 8) & 1);
		}
		else {
	      line_h1 <<= 1;  line_h2 <<= 1;  line_h3 <<= 1;
	      arith_encode(tp, tf, se, (unsigned)(((line_h2 >> 10) & 0x3f0) |
				((line_h1 >>  9) & 0x00f)),
				(unsigned)(line_h1 >> 8) & 1);
		}
	    /* statistics for adaptive template changes */
	    if (!s->at_determined && j >= s->mx && j < MAX_X-2) {
		  unsigned tmx = s->mx;
/*---------- ext. for mx > 23 -----------------------------------------------*/
		  unsigned long tln1 = line_h1 >> 8;
		  if (tmx >= 120) {
			  for (t = 120; t <= tmx; t++)
				s->c[t] += !(((line_1e >> (t-120)) ^ tln1) & 0x1);
			  tmx = 119;
		  }
		  if (tmx >= 88) {
			  for (t = 88; t <= tmx; t++)
				s->c[t] += !(((line_1d >> (t-88)) ^ tln1) & 0x1);
			  tmx = 87;
		  }
		  if (tmx >= 56) {
			  for (t = 56; t <= tmx; t++)
				s->c[t] += !(((line_1c >> (t-56)) ^ tln1) & 0x1);
			  tmx = 55;
		  }
		  if (tmx >= 24) {
			  for (t = 24; t <= tmx; t++)
				s->c[t] += !(((line_1b >> (t-24)) ^ tln1) & 0x1);
			  tmx = 23;
		  }
/*---------------------------------------------------------------------------*/
	      s->c[0] += !(((line_h2 >> 6) ^ line_h1) & 0x100);
		  for (t = 5; t <= tmx; t++)
			s->c[t] += !(((line_h1 >> t) ^ line_h1) & 0x100);
	      ++s->c_all;
	    }
	  } while (++j & 7 && j < MAX_X);
	} else {
	  /* three line template */
	  do {
/*---------- ext. for mx > 23 -----------------------------------------------*/
		line_1e = (line_1e << 1) | (line_1d >> 31)&1;
		line_1d = (line_1d << 1) | (line_1c >> 31)&1;
		line_1c = (line_1c << 1) | (line_1b >> 31)&1;
		line_1b = (line_1b << 1) | (line_h1 >> 31)&1;
/*---------------------------------------------------------------------------*/
		line_h1 <<= 1;  line_h2 <<= 1;  line_h3 <<= 1;
		if (s->tx)
	      arith_encode(tp, tf, se, (unsigned)(((line_h3 >>  8) & 0x380) |
				((line_h2 >> 12) & 0x078) |
				(((*pline >> shift) & 0x001) << 2) |
				((line_h1 >>  9) & 0x003)),
				(unsigned)(line_h1 >> 8) & 1);
		else
	      arith_encode(tp, tf, se, (unsigned)(((line_h3 >>  8) & 0x380) |
				((line_h2 >> 12) & 0x07c) |
				((line_h1 >>  9) & 0x003)),
				(unsigned)(line_h1 >> 8) & 1);
	    /* statistics for adaptive template changes */
	    if (!s->at_determined && j >= s->mx && j < MAX_X-2) {
		  unsigned tmx = s->mx;
/*---------- ext. for mx > 23 -----------------------------------------------*/
		  unsigned long tln1 = line_h1 >> 8;
		  if (tmx >= 120) {
			  for (t = 120; t <= tmx; t++)
				s->c[t] += !(((line_1e >> (t-120)) ^ tln1) & 0x1);
			  tmx = 119;
		  }
		  if (tmx >= 88) {
			  for (t = 88; t <= tmx; t++)
				s->c[t] += !(((line_1d >> (t-88)) ^ tln1) & 0x1);
			  tmx = 87;
		  }
		  if (tmx >= 56) {
			  for (t = 56; t <= tmx; t++)
				s->c[t] += !(((line_1c >> (t-56)) ^ tln1) & 0x1);
			  tmx = 55;
		  }
		  if (tmx >= 24) {
			  for (t = 24; t <= tmx; t++)
				s->c[t] += !(((line_1b >> (t-24)) ^ tln1) & 0x1);
			  tmx = 23;
		  }
/*---------------------------------------------------------------------------*/
	      s->c[0] += !(((line_h2 >> 6) ^ line_h1) & 0x100);
		  for (t = 3; t <= tmx; t++)
			s->c[t] += !(((line_h1 >> t) ^ line_h1) & 0x100);
	      ++s->c_all;
	    }
	  } while (++j & 7 && j < MAX_X);
	} /* if (s->options & JBG_LRLTWO) */
      } /* for (j = ...) */

ltp_continue:
		/* increase 'loop' counter */
		s->i++;
		s->y++;

    } /* for (i = ...) */

	if (s->i == s->l0 || s->y == MAX_Y) {

	  arith_encode_flush(tp, tf, se);
	  remove_zeros(s);
	  byte_output(tp, tf, s, MARKER_ESC);
	  byte_output(tp, tf, s, MARKER_SDNORM);

	  /* add ATMOVE */
	  if (s->new_tx != -1) {
#ifdef FDEBUG
		  { char str[100]; sprintf( str, ">>> T85enc: atmove tx %d <<<\n", s->new_tx ); debug_S(str);}
#endif
		  /* ATMOVE will become active at the first line of the next stripe */
		  s->tx = s->new_tx;
		  byte_output(tp, tf, s, MARKER_ESC);
		  byte_output(tp, tf, s, MARKER_ATMOVE);
		  byte_output(tp, tf, s, 0);
		  byte_output(tp, tf, s, 0);
		  byte_output(tp, tf, s, 0);
		  byte_output(tp, tf, s, 0);
		  byte_output(tp, tf, s, s->tx);
		  byte_output(tp, tf, s, 0);
	  }

	}
}

/*===========================================================================*\
	'color, len' nach '000..0' bzw. '111..1'
\*===========================================================================*/
void sff2jbig(T30PARAMS *tp, CSFF *tf, int color, int len)
{
	struct jbg_enc_state *sp = &tp->se;

/*---------- end the current stripe -----------------------------------------*/
	if (color == -1 && len == -1) {
		unsigned long lines;
/*
		if (sp->byte_pos > 0 || sp->bit_pos > 0) {
			JBIGLineEncoder(tp, tf, sp);
			memmove(DATA_L1(sp), DATA_REF(sp), sizeof(unsigned char)*MAX_X_BYTES*2);
			memset(DATA_L3(sp), 0, sizeof(unsigned char)*MAX_X_BYTES);
			if (++(sp->line_pos) == sp->l0) {
				sp->stripe_pos++;
				sp->line_pos = 0;
			}
			sp->byte_pos = 0;
			sp->bit_pos  = 0;
		}

		lines = sp->stripe_pos * sp->l0 + sp->line_pos;

		if (sp->line_pos > 0) {
			while (sp->line_pos++ != sp->l0) {
				JBIGLineEncoder(tp, tf, sp);
				memmove(DATA_L1(sp), DATA_REF(sp), sizeof(unsigned char)*MAX_X_BYTES*2);
				memset(DATA_L3(sp), 0, sizeof(unsigned char)*MAX_X_BYTES);
			}
			sp->stripe_pos++;
			sp->line_pos = 0;
		}
*/
		debug_KS( tp->bKanal, "EOP_T85\n" );
		if (sp->line_pos > 0) {
			arith_encode_flush(tp, tf, &(sp->s));
			remove_zeros(sp);
			byte_output(tp, tf, sp, MARKER_ESC);
			byte_output(tp, tf, sp, MARKER_SDNORM);
		}
		byte_output(tp, tf, sp, MARKER_ESC);
		byte_output(tp, tf, sp, MARKER_NEWLEN);
		lines = sp->stripe_pos * sp->l0 + sp->line_pos;
		byte_output(tp, tf, sp, (int)(lines >> 24) & 0xff);
		byte_output(tp, tf, sp, (int)(lines >> 16) & 0xff);
		byte_output(tp, tf, sp, (int)(lines >>  8) & 0xff);
		byte_output(tp, tf, sp, (int) lines        & 0xff);
		byte_output(tp, tf, sp, MARKER_ESC);
		byte_output(tp, tf, sp, MARKER_SDRST);
	}

	else {

/*---------- Sicherheitscheck -----------------------------------------------*/
		if (sp->byte_pos*8 + sp->bit_pos + len > MAX_X)
			len = MAX_X - (sp->byte_pos*8 + sp->bit_pos);

/*---------- faxdata mit Bits entsprechend len fuellen ----------------------*/
		if (color) {
			if ((unsigned)len < 8 - sp->bit_pos) {
				sp->bit_pos += len;
				DATA_L3(sp)[sp->byte_pos] |=
					(unsigned char)( ((1 << len) - 1) << (8 - sp->bit_pos) );
			}
			else {
				if (sp->bit_pos) {
					DATA_L3(sp)[sp->byte_pos++] |=
						(unsigned char)( (1 << (8 - sp->bit_pos)) - 1 );
					len -= 8 - sp->bit_pos;
				}
				for (; len>=8; len-=8) DATA_L3(sp)[sp->byte_pos++] = 0xff;
				sp->bit_pos = len;
				DATA_L3(sp)[sp->byte_pos] |=
					(unsigned char)( ((1 << len) - 1) << (8 - sp->bit_pos) );
			}
		}
		else {
			if ((unsigned)len < 8 - sp->bit_pos) {
				sp->bit_pos += len;
			}
			else {
				if (sp->bit_pos) {
					len -= 8 - sp->bit_pos;
					sp->byte_pos++;
				}
				sp->byte_pos += len >> 3;
				len -= len & 0xfffffff8;
				sp->bit_pos = len;
			}
		}

/*---------- encode line ----------------------------------------------------*/
		if (sp->byte_pos == MAX_X_BYTES) {
			sp->byte_pos = 0;
			sp->bit_pos  = 0;
			JBIGLineEncoder(tp, tf, sp);
			memmove(DATA_L1(sp), DATA_REF(sp), sizeof(unsigned char)*MAX_X_BYTES*2);
			memset(DATA_L3(sp), 0, sizeof(unsigned char)*MAX_X_BYTES);
			if (++(sp->line_pos) == sp->l0) {
				sp->stripe_pos++;
				sp->line_pos = 0;
			}
		}

	}
}


/*
 * The next functions implement the arithmedic decoder
 * required for JBIG. The same algorithm is also used in the arithmetic
 * variant of JPEG.
 */

static void arith_decode_init(struct jbg_ardec_state *s, unsigned reuse_st)
{
  unsigned i;

  if (!reuse_st)
    for (i = 0; i < 4096; s->st[i++] = 0);
  s->c = 0;
  s->a = 1;
  s->ct = 0;
  s->result = JBG_OK;
  s->startup = 1;
  return;
}

static int arith_decode(struct jbg_ardec_state *s, unsigned cx)
{
  extern const unsigned short jbg_lsz[];
  extern const unsigned char jbg_nmps[], jbg_nlps[];
  register unsigned lsz, ss;
  register unsigned char *st;
  int pix;

  /* renormalization */
  while (s->a < 0x8000 || s->startup) {
    if (s->ct < 1 && s->result != JBG_READY) {
      /* first we have to move a new byte into s->c */
      if (s->pscd_ptr >= s->pscd_end) {
	s->result = JBG_MORE;
	return -1;
      }
      if (*s->pscd_ptr == 0xff)
	if (s->pscd_ptr + 1 >= s->pscd_end) {
	  s->result = JBG_MARKER;
	  return -1;
	} else {
	  if (*(s->pscd_ptr + 1) == MARKER_STUFF) {
	    s->c |= 0xffL << (8 - s->ct);
	    s->ct += 8;
	    s->pscd_ptr += 2;
	    s->result = JBG_OK;
	  } else
	    s->result = JBG_READY;
	}
      else {
	s->c |= (long)*(s->pscd_ptr++) << (8 - s->ct);
	s->ct += 8;
	s->result = JBG_OK;
      }
    }
    s->c <<= 1;
    s->a <<= 1;
    --s->ct;
    if (s->a == 0x10000L)
      s->startup = 0;
  }

  st = s->st + cx;
  ss = *st & 0x7f;
  assert(ss < 113);
  lsz = jbg_lsz[ss];

  if ((s->c >> 16) < (s->a -= lsz))
    if (s->a & 0xffff8000L)
      return *st >> 7;
    else {
      /* MPS_EXCHANGE */
      if (s->a < lsz) {
	pix = 1 - (*st >> 7);
	/* Check whether MPS/LPS exchange is necessary
	 * and chose next probability estimator status */
	*st &= 0x80;
	*st ^= jbg_nlps[ss];
      } else {
	pix = *st >> 7;
	*st &= 0x80;
	*st |= jbg_nmps[ss];
      }
    }
  else {
    /* LPS_EXCHANGE */
    if (s->a < lsz) {
      s->c -= s->a << 16;
      s->a = lsz;
      pix = *st >> 7;
      *st &= 0x80;
      *st |= jbg_nmps[ss];
    } else {
      s->c -= s->a << 16;
      s->a = lsz;
      pix = 1 - (*st >> 7);
      /* Check whether MPS/LPS exchange is necessary
       * and chose next probability estimator status */
      *st &= 0x80;
      *st ^= jbg_nlps[ss];
    }
  }

  return pix;
}


/*
 * The constructor for a decoder
 */
void InitJBIGDecoder(struct jbg_dec_state *s)
{
/*---------- T.85 basic values ----------------------------------------------*/
  s->xd = MAX_X;
  s->yd = 0xffffffff;

  s->l0 = 128;
  s->mx = 127;
  s->my = 0;
  s->order = 0;
  s->options = JBG_TPBON | JBG_VLENGTH;
/*---------------------------------------------------------------------------*/

  s->bie_len = 0;
  s->buf_len = 0;

  s->NoMoreDecoding = 0;
  s->WaitBufLen = 0;
  s->WaitNewlen = 0;
  s->NewlenFound = 0;
}


/*
 * Decode the new len PSDC bytes to which data points and add them to
 * the current stripe. Return the number of bytes which have actually
 * been read (this will be less than len if a marker segment was
 * part of the data or if the final byte was 0xff were this code
 * can not determine, whether we have a marker segment.
 */
static size_t decode_pscd(T30PARAMS *tp, CSFF *pr, struct jbg_dec_state *s,
						  unsigned char *data, size_t len)
{
  unsigned long y;
  unsigned char *hp, *p1, *q1;
  unsigned long line_h1, line_h2, line_h3;
  struct jbg_ardec_state *se;
  unsigned long x;
  unsigned n;
  int pix, slntp, shift, tx;
  unsigned rl_color=0, rl_len=0;
/*---------- ext. for mx > 32 -----------------------------------------------*/
  unsigned long line_1b, line_1c, line_1d;
  unsigned long *pline;
/*---------------------------------------------------------------------------*/

  /* forward data to arithmetic decoder */
  se = &(s->s);
  se->pscd_ptr = data;
  se->pscd_end = data + len;

  /* current line number in image */
  y = s->stripe * s->l0 + s->i;
  /* pointer to image bytes */
  hp = DATA_L3(s) + (s->x >> 3);

  /* restore a few local variables */
  line_h1 = s->line_h1;
  line_h2 = s->line_h2;
  line_h3 = s->line_h3;
  x = s->x;
  rl_color = s->rl_color;
  rl_len   = s->rl_len;
  line_1b = s->line_1b;
  line_1c = s->line_1c;
  line_1d = s->line_1d;

  if (s->x == 0 && s->i == 0 &&
      (s->stripe == 0 || s->reset)) {
    s->tx = s->ty = 0;
    if (s->pseudo)
      s->lntp = 1;
  }

    /*
     *  Decode lowest resolution layer
     */

    for (; s->i < s->l0 && y < s->yd; s->i++, y++) {

      /* adaptive template changes */
      if (x == 0)
	for (n = 0; n < s->at_moves; n++)
	  if (s->at_line[n] == s->i) {
	    s->tx = s->at_tx[n];
	    s->ty = s->at_ty[n];
	  }
      tx = s->tx;
/*---------- ext. for mx > 32 -----------------------------------------------*/
      shift =  tx - ((s->options & JBG_LRLTWO) ? 5-2 : 3-2);
	  pline = &line_h1;
		   if (tx > 96) { pline = &line_1d; shift -= 96; }
	  else if (tx > 64) { pline = &line_1c; shift -= 64; }
	  else if (tx > 32) { pline = &line_1b; shift -= 32; }
/*---------------------------------------------------------------------------*/

      /* typical prediction */
      if (s->options & JBG_TPBON && s->pseudo) {
	slntp = arith_decode(se, (s->options & JBG_LRLTWO) ? TPB2CX : TPB3CX);
	if (se->result == JBG_MORE || se->result == JBG_MARKER)
	  goto leave_fkt;
	s->lntp =
	  !(slntp ^ s->lntp);
	if (s->lntp) {
	  /* this line is 'not typical' and has to be coded completely */
	  s->pseudo = 0;
	} else {
	  /* this line is 'typical' (i.e. identical to the previous one) */
	  p1 = hp;
	  if (s->i == 0 && (s->stripe == 0 || s->reset)) {
	    while (p1 < hp + MAX_X_BYTES) *p1++ = 0;
		RXencodeRun(tp, pr, !0, MAX_X);
	  } else {
	    q1 = hp - MAX_X_BYTES;
		while (q1 < hp) {
			/* #sb: letzte Line nochmal ausgeben...!!! */
			int bit;
			for (bit=7; bit>=0; bit--) {
				pix = ((unsigned)*q1 >> bit) & 1;
				if ( rl_color == (unsigned)pix ) rl_len++;
				else {
					if (rl_len) {
						if( rl_color ) pr->EmptyLine = 0;
						RXencodeRun(tp, pr, !rl_color, rl_len);
						pr->run1 += rl_len;
					} else if( x == 0 ) RXencodeRun(tp, pr, !0, 0 );
					rl_color = pix;
					rl_len = 1;
				}
				x++;
			}
			*p1++ = *q1++;
		}
	  }
	  goto continue_lntp;
	}
      }

      /*
       * Layout of the variables line_h1, line_h2, line_h3, which contain
       * as bits the neighbour pixels of the currently decoded pixel X:
       *
       *                     76543210 76543210 76543210 76543210     line_h3
       *                     76543210 76543210 76543210 76543210     line_h2
       *   76543210 76543210 76543210 76543210 X                     line_h1
       */

      if (x == 0) {
	line_h1 = line_h2 = line_h3 = 0;
	line_1b = line_1c = line_1d = 0;
	if (s->i > 0 || (y > 0 && !s->reset))
	  line_h2 = (long)*(hp - MAX_X_BYTES) << 8;
	if (s->i > 1 || (y > 1 && !s->reset))
	  line_h3 = (long)*(hp - MAX_X_BYTES - MAX_X_BYTES) << 8;
      }

      /*
       * Another tiny JBIG standard bug:
       *
       * While implementing the line_h3 handling here, I discovered
       * another problem with the ITU-T T.82(1993 E) specification.
       * This might be a somewhat pathological case, however. The
       * standard is unclear about how a decoder should behave in the
       * following situation:
       *
       * Assume we are in layer 0 and all stripes are single lines
       * (L0=1 allowed by table 9). We are now decoding the first (and
       * only) line of the third stripe. Assume, the first stripe was
       * terminated by SDRST and the second stripe was terminated by
       * SDNORM. While decoding the only line of the third stripe with
       * the three-line template, we need access to pixels from the
       * previous two stripes. We know that the previous stripe
       * terminated with SDNROM, so we access the pixel from the
       * second stripe. But do we have to replace the pixels from the
       * first stripe by background pixels, because this stripe ended
       * with SDRST? The standard, especially clause 6.2.5 does never
       * mention this case, so the behaviour is undefined here. My
       * current implementation remembers only the marker used to
       * terminate the previous stripe. In the above example, the
       * pixels of the first stripe are accessed despite the fact that
       * this stripe ended with SDRST. An alternative (only slightly
       * more complicated) implementation would be to remember the end
       * marker (SDNORM or SDRST) of the previous two stripes in a
       * plane/layer and to act accordingly when accessing the two
       * previous lines. What am I supposed to do here?
       *
       * As the standard is unclear about the correct behaviour in the
       * situation of the above example, I strongly suggest to avoid
       * the following situation while encoding data with JBIG:
       *
       *   LRLTWO = 0, L0=1 and both SDNORM and SDRST appear in layer 0.
       *
       * I guess that only a very few if any encoders will switch
       * between SDNORM and SDRST, so let us hope that this ambiguity
       * in the standard will never cause any interoperability
       * problems.
       */

      /* decode line */
      while (x < MAX_X) {
	if ((x & 7) == 0) {
	  if (x < MAX_X - 8 &&
	      (s->i > 0 || (y > 0 && !s->reset))) {
	    line_h2 |= *(hp - MAX_X_BYTES + 1);
	    if (s->i > 1 || (y > 1 && !s->reset))
	      line_h3 |= *(hp - MAX_X_BYTES - MAX_X_BYTES + 1);
	  }
	}
	if (s->options & JBG_LRLTWO) {
	  /* two line template */
	  do {
		if (tx) {
	      pix = arith_decode(se, (unsigned)(((line_h2 >> 9) & 0x3e0) |
				      (((*pline >> (shift+2)) & 0x001) << 4) |
				      (line_h1 & 0x00f)));
		  if (se->result == JBG_MORE || se->result == JBG_MARKER)
			goto leave_fkt;

/*---------- ext. for mx > 32 -----------------------------------------------*/
		  line_1d = (line_1d << 1) | (line_1c >> 31)&1;
		  line_1c = (line_1c << 1) | (line_1b >> 31)&1;
		  line_1b = (line_1b << 1) | (line_h1 >> 31)&1;
/*---------------------------------------------------------------------------*/
		}
		else {
	      pix = arith_decode(se, (unsigned)(((line_h2 >> 9) & 0x3f0) |
				      (line_h1 & 0x00f)));
		  if (se->result == JBG_MORE || se->result == JBG_MARKER)
			goto leave_fkt;
		}

	    line_h1 = (line_h1 << 1) | pix;
	    line_h2 <<= 1;
if ((unsigned)pix == rl_color) rl_len++;
else {
	if (rl_len) {
		if( rl_color ) pr->EmptyLine = 0;
		RXencodeRun(tp, pr, !rl_color, rl_len);
		pr->run1 += rl_len;
	} else if( x == 0 ) RXencodeRun(tp, pr, !0, 0 ); // debug_S( "W0 eingefügt !!!" ); 
	rl_color = pix;
	rl_len = 1;
}
	  } while ((++x & 7) && x < MAX_X);
	} else {
	  /* three line template */
	  do {
		if (tx) {
	      pix = arith_decode(se, (unsigned)(((line_h3 >>  7) & 0x380) |
				      ((line_h2 >> 11) & 0x078) |
				      (((*pline >> shift) & 0x001) << 2) |
				      (line_h1 & 0x003)));
		  if (se->result == JBG_MORE || se->result == JBG_MARKER)
			goto leave_fkt;

/*---------- ext. for mx > 32 -----------------------------------------------*/
		  line_1d = (line_1d << 1) | (line_1c >> 31)&1;
		  line_1c = (line_1c << 1) | (line_1b >> 31)&1;
		  line_1b = (line_1b << 1) | (line_h1 >> 31)&1;
/*---------------------------------------------------------------------------*/
		}
		else {
	      pix = arith_decode(se, (unsigned)(((line_h3 >>  7) & 0x380) |
				      ((line_h2 >> 11) & 0x07c) |
				      (line_h1 & 0x003)));
		  if (se->result == JBG_MORE || se->result == JBG_MARKER)
			goto leave_fkt;
		}

	    line_h1 = (line_h1 << 1) | pix;
	    line_h2 <<= 1;
	    line_h3 <<= 1;

if ((unsigned)pix == rl_color) rl_len++;
else {
	if (rl_len) {
		if( rl_color ) pr->EmptyLine = 0;
		RXencodeRun(tp, pr, !rl_color, rl_len);
		pr->run1 += rl_len;
	}  else if( x == 0 ) RXencodeRun(tp, pr, !0, 0 ); // debug_S( "W0 eingefügt !!!" )
	rl_color = pix;
	rl_len = 1;
}
	  } while ((++x & 7) && x < MAX_X);
	} /* if (s->options & JBG_LRLTWO) */
	*hp++ = (unsigned char)line_h1;
      } /* while */

continue_lntp:
 if( rl_color && rl_len ) pr->EmptyLine = 0;
 RXencodeRun(tp, pr, !rl_color, rl_len);
 pr->run1 += rl_len;
 checkEOL(tp, pr);
 memmove(DATA_L1(s), DATA_REF(s), sizeof(unsigned char)*MAX_X_BYTES*2);
 rl_color = 0; rl_len = 0;
      x = 0;
      s->pseudo = 1;
	  hp = DATA_L3(s);
    } /* for (i = ...) */

 leave_fkt:

  /* save a few local variables */
  s->line_h1 = line_h1;
  s->line_h2 = line_h2;
  s->line_h3 = line_h3;
  s->x = x;
  s->rl_color = rl_color;
  s->rl_len   = rl_len;
  s->line_1b = line_1b;
  s->line_1c = line_1c;
  s->line_1d = line_1d;

  return se->pscd_ptr - data;
}


/*
 * Provide a new BIE fragment to the decoder.
 *
 * If cnt is not NULL, then *cnt will contain after the call the
 * number of actually read bytes. If the data was not complete, then
 * the return value will be JBG_EAGAIN and *cnt == len. In case this
 * function has returned with JBG_EOK, then it has reached the end of
 * a BIE but it can be called again with data from the next BIE if
 * there exists one in order to get to a higher resolution layer. In
 * case the return value was JBG_EOK_INTR then this function can be
 * called again with the rest of the BIE, because parsing the BIE has
 * been interrupted by a jbg_dec_maxsize() specification. In both
 * cases the remaining len - *cnt bytes of the previous block will
 * have to passed to this function again (if len > *cnt). In case of
 * any other return value than JBG_EOK, JBG_EOK_INTR or JBG_EAGAIN, a
 * serious problem has occured and the only function you should call
 * is jbg_dec_free() in order to remove the mess (and probably
 * jbg_strerror() in order to find out what to tell the user).
 */
static int jbg_dec_in(T30PARAMS *tp, CSFF *pr, struct jbg_dec_state *s,
					  unsigned char *data, size_t len, size_t *cnt)
{
  unsigned required_length;
  unsigned long x, y, l0;
  size_t dummy_cnt;

  if (!cnt) cnt = &dummy_cnt;
  *cnt = 0;
  if (len < 1) return JBG_EAGAIN;

  /* read in 20-byte BIH */
  if (s->bie_len < 20) {
    while (s->bie_len < 20 && *cnt < len)
      s->buffer[s->bie_len++] = data[(*cnt)++];
    if (s->bie_len < 20) return JBG_EAGAIN;
	if (s->buffer[0] != 0) return JBG_EFAX_T85;
	if (s->buffer[1] != 0) return JBG_EFAX_T85;
	if (s->buffer[2] != 1) return JBG_EFAX_T85;
    x = (((long) s->buffer[ 4] << 24) | ((long) s->buffer[ 5] << 16) |
		((long) s->buffer[ 6] <<  8) | (long) s->buffer[ 7]);
    y = (((long) s->buffer[ 8] << 24) | ((long) s->buffer[ 9] << 16) |
		((long) s->buffer[10] <<  8) | (long) s->buffer[11]);
	if (x != MAX_X) return JBG_EFAX_T85;
	s->xd = x;
//	if (y != 0xffffffff) return JBG_EFAX_T85; /* hp fax macht hier rotte */
//	s->yd = y;
	s->yd = 0xffffffff;
    l0 = (((long) s->buffer[12] << 24) | ((long) s->buffer[13] << 16) |
		 ((long) s->buffer[14] <<  8) | (long) s->buffer[15]);
	if (l0 < 1 || l0 > s->yd) return JBG_EFAX_T85;
	s->l0 = l0;
    s->mx = s->buffer[16];
    if (s->mx > MX_MAX) return JBG_EINVAL;
    s->my = s->buffer[17];
    if (s->my > 0) return JBG_EFAX_T85;
    s->order = s->buffer[18];
	if ( s->order & (JBG_HITOLO | JBG_SEQ | JBG_ILEAVE | JBG_SMID) )
		return JBG_EFAX_T85;
    if (Jindex[s->order & 7][0] < 0) return JBG_EINVAL;
    s->options = s->buffer[19];
	if ( s->options & (JBG_TPDON | JBG_DPON | JBG_DPPRIV | JBG_DPLAST) )
		return JBG_EFAX_T85;

	arith_decode_init(&(s->s), 0);
    s->comment_skip = 0;
    s->buf_len = 0;
    s->x = 0;
    s->i = 0;
    s->pseudo = 1;
    s->at_moves = 0;
	s->stripe = 0;
	s->rl_color = 0;
	s->rl_len = 0;
  }

  /*
   * BID processing loop
   */

  while (*cnt < len) {

    /* process floating marker segments */

    /* skip COMMENT contents */
    if (s->comment_skip) {
      *cnt += (size_t)s->comment_skip < len - *cnt ?
	(size_t)s->comment_skip : len - *cnt;
      continue;
    }

    /* load complete marker segments into s->buffer for processing */
    if (s->buf_len > 0) {
      assert(s->buffer[0] == MARKER_ESC);
      while (s->buf_len < 2 && *cnt < len)
	s->buffer[s->buf_len++] = data[(*cnt)++];
      if (s->buf_len < 2) continue;
      switch (s->buffer[1]) {
      case MARKER_COMMENT: required_length = 6; break;
      case MARKER_ATMOVE:  required_length = 8; break;
      case MARKER_NEWLEN:  required_length = 6; break;
      case MARKER_ABORT:
      case MARKER_SDNORM:
      case MARKER_SDRST:   required_length = 2; break;
      case MARKER_STUFF:
	/* forward stuffed 0xff to arithmetic decoder */
	s->buf_len = 0;
	decode_pscd(tp, pr, s, s->buffer, 2);
	continue;
      default:
	return JBG_EMARKER;
      }
      while (s->buf_len < required_length && *cnt < len)
	s->buffer[s->buf_len++] = data[(*cnt)++];
      if (s->buf_len < required_length) continue;
      /* now the buffer is filled with exactly one marker segment */
      switch (s->buffer[1]) {
      case MARKER_COMMENT:
	s->comment_skip =
	  (((long) s->buffer[2] << 24) | ((long) s->buffer[3] << 16) |
	   ((long) s->buffer[4] <<  8) | (long) s->buffer[5]);
	break;
      case MARKER_ATMOVE:
	if (s->at_moves < JBG_ATMOVES_MAX) {
	  s->at_line[s->at_moves] =
	    (((long) s->buffer[2] << 24) | ((long) s->buffer[3] << 16) |
	     ((long) s->buffer[4] <<  8) | (long) s->buffer[5]);
	  s->at_tx[s->at_moves] = (signed char) s->buffer[6];
	  s->at_ty[s->at_moves] = s->buffer[7];
#ifdef FDEBUG
	  { char str[100]; sprintf( str, ">>> T85dec: atmove tx %d <<<\n", s->at_tx[s->at_moves] ); debug_S(str);}
#endif
	  if (s->at_tx[s->at_moves] < - (int) s->mx ||
	      s->at_tx[s->at_moves] >   (int) s->mx ||
	      s->at_ty[s->at_moves] >   (int) s->my ||
	      (s->at_ty[s->at_moves] == 0 && s->at_tx[s->at_moves] < 0))
	    return JBG_EINVAL;
	  s->at_moves++;

	} else
	  return JBG_EINVAL;
	break;
      case MARKER_NEWLEN:
	y = (((long) s->buffer[2] << 24) | ((long) s->buffer[3] << 16) |
	     ((long) s->buffer[4] <<  8) | (long) s->buffer[5]);
	if (y > s->yd || !(s->options & JBG_VLENGTH))
	  return JBG_EINVAL;
	s->yd = y;
	/* Faxseite beendet */
#ifdef FDEBUG
{char str[100]; sprintf(str, "*** NEWLEN %lu Zeilen (yd)***\n", s->yd); debug_S(str);}
#endif
	  s->NoMoreDecoding = 1;
	  return JBG_EAGAIN;
	break;
      case MARKER_ABORT:
	return JBG_EABORT;

      case MARKER_SDNORM:
      case MARKER_SDRST:
	/* decode final pixels based on trailing zero bytes */
#ifdef FDEBUG
{char str[100]; sprintf(str, "*** SDNORM/SDRST %lu Zeilen ***\n", s->stripe * s->l0); debug_S(str);}
#endif
	decode_pscd(tp, pr, s, s->buffer, 2);

	arith_decode_init(&(s->s), s->buffer[1] != MARKER_SDRST);

	s->reset = (s->buffer[1] == MARKER_SDRST);

	/* prepare for next SDE */
	s->x = 0;
	s->i = 0;
	s->stripe++;
	s->pseudo = 1;
	s->at_moves = 0;

	s->buf_len = 0;

	break;
      }
      s->buf_len = 0;

    } else if (data[*cnt] == MARKER_ESC)
      s->buffer[s->buf_len++] = data[(*cnt)++];

    else {

      /* we have found PSCD bytes */
      *cnt += decode_pscd(tp, pr, s, data + *cnt, len - *cnt);
      if (*cnt < len && data[*cnt] != 0xff) {
	return JBG_EINVAL;
      }

    }
  }  /* of BID processing loop 'while (*cnt < len) ...' */

  return JBG_EAGAIN;
}

/*===========================================================================*\
	Decodes JBIG Fax
\*===========================================================================*/
void jbig2sff(T30PARAMS *tp, CSFF *pr,
			  struct jbg_dec_state *s, unsigned char *data, size_t len)
{
	int jbg_state;
	unsigned i;

#ifdef FDEBUG
	if (len < WAIT_BYTES) /* Zurueckhaltmechansimus funktioniert nicht einwandfrei */
		{char str[100]; sprintf(str, "*** JBIG F-F-F-FEHLER: len=%d ***\n", len); debug_S(str);}
#endif

	if (!s->NoMoreDecoding) {

/*---------- Neue Seitenlaenge vor Decodierungsende ermitteln ---------------*/
		for (i=0; i<len; i++) {
			if (s->WaitNewlen) {
				if (s->WaitNewlen == 5) {
					if (data[i] == MARKER_NEWLEN) {
						s->WaitNewlen--;
						s->new_yd = 0;
					}
					else s->WaitNewlen = 0;
				}
				else {
					s->new_yd |= (unsigned long)data[i] << (8*--s->WaitNewlen);
					if (!s->WaitNewlen) {
						s->yd = s->new_yd;
						s->NewlenFound = 1;
					}
				}
			}
			else if ( (data[i] == MARKER_ESC) ) s->WaitNewlen = 5;
		}

/*---------- zurueckgehaltene Bytes decodieren ------------------------------*/
		jbg_state = jbg_dec_in(tp, pr, s, s->WaitBuf, s->WaitBufLen, NULL);
		if (jbg_state != JBG_EAGAIN) {
#ifdef FDEBUG
	char str[100]; sprintf(str, "*** JBIG F-F-F-FEHLER WaitBuf, %d, WBlen %d, NLfound %d, NoMoreD %d ***\n", jbg_state, s->WaitBufLen, s->NewlenFound, s->NoMoreDecoding); debug_S(str);
#endif
			s->NoMoreDecoding = 1;
			return;
		}
/*---------- WAIT_BYTES Bytes zurueckhalten ---------------------------------*/
		if (!s->NewlenFound) {
			s->WaitBufLen = (len >= WAIT_BYTES) ? WAIT_BYTES : len;
			memcpy(s->WaitBuf, data+(len-s->WaitBufLen), s->WaitBufLen);
		}
		else s->WaitBufLen = 0;

/*---------- restliche Bytes decodieren -------------------------------------*/
		if (!s->NoMoreDecoding) {
			jbg_state = jbg_dec_in(tp, pr, s, data, len-s->WaitBufLen, NULL);
			if (jbg_state != JBG_EAGAIN) {
#ifdef FDEBUG
				char str[100]; sprintf(str, "*** JBIG F-F-F-FEHLER data, %d, WBlen %d, NLfound %d, NoMoreD %d ***\n", jbg_state, s->WaitBufLen, s->NewlenFound, s->NoMoreDecoding); debug_S(str);
#endif
				s->NoMoreDecoding = 1;
				return;
			}
		}

	}
}

/*===== end of file =====*/


#endif