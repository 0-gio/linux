#ifndef JBIG_FAX_H
#define JBIG_FAX_H

#include <stddef.h>

#define T85_BASIC		0x1
#define T85_OPTIONAL	0x2

#define WAIT_BYTES		32	/* Bytes, die beim Decoder zurueckgehalten werden, damit */
							/* nicht zuviele Zeile decodiert werden, bevor die       */
							/* tatsaechliche Zeilenzahl bekannt ist.                 */

#define MAX_Y			0xffffffff
#define MAX_X			1728
#define MAX_X_BYTES		(MAX_X/8)

#define MX_MAX  127    /* maximal supported mx offset for
						* adaptive template in the encoder */

#define DATA_L1(p)		((p)->faxdata)
#define DATA_L3(p)		((p)->faxdata+MAX_X_BYTES*2)
#define DATA_REF(p)		((p)->faxdata+MAX_X_BYTES)


/*
 * Maximum number of allowed ATMOVEs per stripe
 */

#define JBG_ATMOVES_MAX  64

/*
 * Option and order flags
 */

#define JBG_HITOLO     0x08
#define JBG_SEQ        0x04
#define JBG_ILEAVE     0x02
#define JBG_SMID       0x01

#define JBG_LRLTWO     0x40
#define JBG_VLENGTH    0x20
#define JBG_TPDON      0x10
#define JBG_TPBON      0x08
#define JBG_DPON       0x04
#define JBG_DPPRIV     0x02
#define JBG_DPLAST     0x01


/*
 * Possible error code return values
 */

#define JBG_EOK        0
#define JBG_EOK_INTR   1
#define JBG_EAGAIN     2
#define JBG_ENOMEM     3
#define JBG_EABORT     4
#define JBG_EMARKER    5
#define JBG_ENOCONT    6
#define JBG_EINVAL     7
#define JBG_EIMPL      8
#define JBG_EFAX_T85   9

/*
 * Status description of an arithmetic encoder
 */

struct jbg_enc_state;

struct jbg_arenc_state {
  unsigned char st[4096];    /* probability status for contexts, MSB = MPS */
  unsigned long c;                /* C register, base of coding intervall, *
                                   * layout as in Table 23                 */
  unsigned long a;      /* A register, normalized size of coding intervall */
  unsigned long sc; /* counter for buffered 0xff values which might overflow */
  unsigned ct; /* bit shift counter, determines when next byte will be written */
  int buffer;                /* buffer for most recent output byte != 0xff */
  struct jbg_enc_state *file;           /* parameter passed to byte_output */
};


/*
 * Status of a JBIG encoder
 */

struct jbg_enc_state {
  unsigned long xd, yd;    /* size of the input image (resolution layer d) */
  unsigned long l0;                /* number of lines per stripe at lowest *
                                    * resolution layer 0                   */
  unsigned char	faxdata[(2+1)*MAX_X_BYTES];
							  /* #sb: Data of one line + 2 reference lines */
  unsigned last_byte_out;
  unsigned long zeros_out_todo;
  unsigned long	stripe_pos;
  unsigned long	line_pos;
  unsigned bit_pos;
  unsigned byte_pos;
  unsigned order;                               /* SDE ordering parameters */
  unsigned options;                                 /* encoding parameters */
  unsigned mx, my;                           /* maximum ATMOVE window size */
  int tx;							/* x-offset of adaptive template pixel */
  struct jbg_arenc_state s;						 /* arithm. encoder status */

/*---------- static vars ----------------------------------------------------*/
  unsigned long i, y;
  unsigned long c_all, c[MX_MAX + 1];
  unsigned ltp_old;
  unsigned at_determined;
  int new_tx;
};


/*
 * Status description of an arithmetic decoder
 */

struct jbg_ardec_state {
  unsigned char st[4096];    /* probability status for contexts, MSB = MPS */
  unsigned long c;                /* C register, base of coding intervall, *
                                   * layout as in Table 25                 */
  unsigned long a;      /* A register, normalized size of coding intervall */
  int ct;     /* bit shift counter, determines when next byte will be read */
  unsigned char *pscd_ptr;               /* pointer to next PSCD data byte */
  unsigned char *pscd_end;                   /* pointer to byte after PSCD */
  enum {
    JBG_OK,                        /* symbol has been successfully decoded */
    JBG_READY,             /* no more bytes of this PSCD required, marker  *
				            * encountered, probably more symbols available */
    JBG_MORE,          /* more PSCD data bytes required to decode a symbol */
    JBG_MARKER   /* more PSCD data bytes required, ignored final 0xff byte */
  } result;                              /* result of previous decode call */
  int startup;                            /* controls initial fill of s->c */
};

 
/*
 * Status of a JBIG decoder
 */

struct jbg_dec_state {
  /* data from BIH */
  unsigned long xd, yd;     /* size of the full image (resolution layer d) */
  unsigned long l0;                /* number of lines per stripe at lowest *
								    * resolution layer 0                   */
  unsigned long stripe;
  unsigned order;                               /* SDE ordering parameters */
  unsigned options;                                 /* encoding parameters */
  unsigned mx, my;                           /* maximum ATMOVE window size */

  unsigned char	faxdata[(2+1)*MAX_X_BYTES];
							  /* #sb: Data of one line + 2 reference lines */

  /* status information */
  int tx, ty;									 /* x,y-offset of AT pixel */
  struct jbg_ardec_state s;					  /* arithmetic decoder status */
  unsigned reset;		  /* remembers if previous stripe ended with SDRST */
  unsigned long bie_len;                    /* number of bytes read so far */
  unsigned char buffer[20]; /* used to store BIH or marker segments fragm. */
  unsigned buf_len;                           /* number of bytes in buffer */
  unsigned long comment_skip;      /* remaining bytes of a COMMENT segment */
  unsigned long x;              /* x position of next pixel in current SDE */
  unsigned long i; /* line in current SDE (first line of each stripe is 0) */ 
  unsigned at_moves;           /* number of AT moves in the current stripe */
  unsigned long at_line[JBG_ATMOVES_MAX];           /* lines at which an   *
										             * AT move will happen */
  int at_tx[JBG_ATMOVES_MAX], at_ty[JBG_ATMOVES_MAX]; /* ATMOVE offsets in *
												       * current stripe    */
  unsigned long line_h1, line_h2, line_h3;     /* variables of decode_pscd */
  unsigned pseudo;    /* flag for TPBON/TPDON:  next pixel is pseudo pixel */
  int lntp;							   /* flag for TP: line is not typical */

/*---------------------------------------------------------------------------*/
  unsigned long line_1b, line_1c, line_1d;
  unsigned long new_yd;
  unsigned rl_color, rl_len;
  unsigned NoMoreDecoding;
  unsigned WaitNewlen;
  unsigned NewlenFound;
  unsigned WaitBufLen;
  unsigned char WaitBuf[WAIT_BYTES];
};


/* function prototypes */

struct t30params;
struct csff;

void sff2jbig( struct t30params *tp, struct csff *tf, int color, int len );
void InitJBIGEncoder( struct jbg_enc_state *s );
void JBIGMakeBIH( struct t30params *tp, struct csff *tf,
				  struct jbg_enc_state *s );

void InitJBIGDecoder(struct jbg_dec_state *s);
void jbig2sff( struct t30params *tp, struct csff *tf,
			   struct jbg_dec_state *s, unsigned char *data, size_t len);

#endif /* JBIG_FAX_H */
