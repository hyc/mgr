/* bit_blit() for the 68000
 *
 * Bitmaps are 1 bit deep, the most significant bit is on the left.  The code
 * works with 16 bit words, but it reads 32 bits at a time: the 68000 can do
 * that on each even address, and has one instruction to shift a long.
 *
 * All 16 functions have the form
 *
 *	dst = (dst & a) ^ x
 *
 * where a and x depend on the source bit only:
 *
 *	a = (src & a1) ^ a0;	x = (src & x1) ^ x0
 *
 * The functions that matter for the speed of a window system are done apart:
 * copy, copy inverse, and those without a source.
 */

#include "screen.h"
#include <stdio.h>
#include <string.h>

typedef unsigned short WORD;
typedef unsigned long LONG;

/* all ones if bit n of op is set */
#define ones(op,n)	(((op) >> (n)) & 1 ? 0xFFFF : 0)

/* repeat a statement n times, n > 0 */
#define REPEAT(n,stmt) {						\
	register int k = (n) >> 3;					\
	switch ((n) & 7) {						\
	case 7: stmt; case 6: stmt; case 5: stmt; case 4: stmt;		\
	case 3: stmt; case 2: stmt; case 1: stmt; }			\
	while (--k >= 0) {						\
		stmt; stmt; stmt; stmt; stmt; stmt; stmt; stmt;		\
	}								\
}

/* 16 x 16 bits = 32 bits, one instruction.  With a (long) here gcc 1.42 calls a
 * function.
 */
#define mul(a,b)	((short) (a) * (short) (b))

/*{{{  fill -- the functions that need no source*/
static void fill(d, line, bit, wide, high, a, x)
register WORD *d;		/* first word of the first line */
int line;			/* bytes in a line */
int bit;			/* first bit in the first word */
int wide, high;
int a, x;			/* 0 or 0xFFFF: dst = (dst & a) ^ x */
{
	register LONG lx;
	register int n;
	register WORD keep, flip;
	WORD rkeep, rflip;
	int words = (bit + wide + 15) >> 4;

	flip = 0xFFFF >> bit;
	rflip = 0xFFFF << (-(bit + wide) & 15);
	if (words == 1) flip &= rflip;
	keep = ~flip | a;
	flip &= x;

	if (words == 1) {
		do {
			*d = (*d & keep) ^ flip;
			d = (WORD *) ((char *) d + line);
		} while (--high > 0);
		return;
	}

	rkeep = ~rflip | a;
	rflip &= x;
	line -= words << 1;
	words -= 2;
	lx = x ? ~(LONG) 0 : 0;
	do {
		*d = (*d & keep) ^ flip;
		d++;
		if ((n = words >> 1) > 0) {
			register LONG *ld = (LONG *) d;

			if (a) {
				REPEAT(n, *ld = ~*ld; ld++)
			} else {
				REPEAT(n, *ld++ = lx)
			}
			d = (WORD *) ld;
		}
		if (words & 1) {
			*d = (*d & a) ^ x;
			d++;
		}
		*d = (*d & rkeep) ^ rflip;
		d++;
		d = (WORD *) ((char *) d + line);
	} while (--high > 0);
}
/*}}}  */
/*{{{  narrow -- up to 16 bits wide: characters, the mouse pointer*/
static void narrow(d, dline, dbit, s, sline, sbit, wide, high, op)
register WORD *d;
register int dline;
int dbit;
register WORD *s;
register int sline;
int sbit;
int wide;
register int high;
int op;
{
	register LONG v, mask, a1, x1;
	register int shift;
	LONG a0, x0;

	/* 8x8, 8x14, 8x16 characters in a window that starts on a byte */
	if (wide == 8 && ((dbit | sbit) & 7) == 0 && (op == 12 || op == 3)) {
		register char *db = (char *) d + (dbit >> 3);
		register char *sb = (char *) s + (sbit >> 3);

		if (op == 12) {
			do {
				*db = *sb;
				db += dline;
				sb += sline;
			} while (--high > 0);
		} else {
			do {
				*db = ~*sb;
				db += dline;
				sb += sline;
			} while (--high > 0);
		}
		return;
	}

	mask = (0xFFFF0000L << (16 - wide)) >> dbit;
	shift = sbit - dbit;

	if (dbit + wide <= 16) {
		/* It is in one word.  Never touch the next one: at the end of
		 * the screen that is not ours.
		 */
		register WORD wm = mask >> 16;
		register WORD wk = ~wm;

		shift = 16 - shift;		/* 1..31 */
		if (op == 12) {
			do {
				v = *(LONG *) s >> shift;
				*d = (*d & wk) | ((WORD) v & wm);
				d = (WORD *) ((char *) d + dline);
				s = (WORD *) ((char *) s + sline);
			} while (--high > 0);
			return;
		}
		a1 = (WORD) ones(op, 0) ^ ones(op, 1) ^ ones(op, 2) ^ ones(op, 3);
		a0 = (WORD) ones(op, 0) ^ ones(op, 1);
		x1 = (WORD) ones(op, 0) ^ ones(op, 2);
		x0 = (WORD) ones(op, 0);
		do {
			v = *(LONG *) s >> shift;
			*d = (*d & (WORD) ((((WORD) v & (WORD) a1) ^ (WORD) a0) | wk))
				^ (WORD) ((((WORD) v & (WORD) x1) ^ (WORD) x0) & wm);
			d = (WORD *) ((char *) d + dline);
			s = (WORD *) ((char *) s + sline);
		} while (--high > 0);
		return;
	}

	/* two words; the source is always in one long */
	if (op == 12) {
		a1 = ~mask;
		if (shift >= 0) {
			do {
				v = *(LONG *) s << shift;
				*(LONG *) d = (*(LONG *) d & a1) | (v & mask);
				d = (WORD *) ((char *) d + dline);
				s = (WORD *) ((char *) s + sline);
			} while (--high > 0);
		} else {
			shift = -shift;
			do {
				v = *(LONG *) s >> shift;
				*(LONG *) d = (*(LONG *) d & a1) | (v & mask);
				d = (WORD *) ((char *) d + dline);
				s = (WORD *) ((char *) s + sline);
			} while (--high > 0);
		}
		return;
	}
	a1 = ones(op, 0) ^ ones(op, 1) ^ ones(op, 2) ^ ones(op, 3);
	a0 = ones(op, 0) ^ ones(op, 1);
	x1 = ones(op, 0) ^ ones(op, 2);
	x0 = ones(op, 0);
	a1 |= a1 << 16;
	a0 |= a0 << 16;
	x1 |= x1 << 16;
	x0 |= x0 << 16;
	do {
		v = *(LONG *) s;
		if (shift >= 0) v <<= shift; else v >>= -shift;
		*(LONG *) d = (*(LONG *) d & (((v & a1) ^ a0) | ~mask))
					^ (((v & x1) ^ x0) & mask);
		d = (WORD *) ((char *) d + dline);
		s = (WORD *) ((char *) s + sline);
	} while (--high > 0);
}
/*}}}  */
/*{{{  copy -- more than 16 bits wide, function SRC*/
static void copy(d, dline, dbit, s, sline, sbit, wide, high)
register WORD *d;
int dline;
int dbit;
register WORD *s;
int sline;
int sbit;
int wide, high;
{
	register int n, shift;
	WORD lmask, rmask;
	int words = (dbit + wide + 15) >> 4;		/* >= 2 */

	lmask = 0xFFFF >> dbit;
	rmask = 0xFFFF << (-(dbit + wide) & 15);
	dline -= words << 1;
	sline -= words << 1;
	words -= 2;

	shift = sbit - dbit;
	if (shift == 0) {
		do {
			*d = (*d & ~lmask) | (*s++ & lmask);
			d++;
			if ((n = words >> 1) > 0) {
				register LONG *ld = (LONG *) d;
				register LONG *ls = (LONG *) s;

				REPEAT(n, *ld++ = *ls++)
				d = (WORD *) ld;
				s = (WORD *) ls;
			}
			if (words & 1) *d++ = *s++;
			*d = (*d & ~rmask) | (*s++ & rmask);
			d++;
			d = (WORD *) ((char *) d + dline);
			s = (WORD *) ((char *) s + sline);
		} while (--high > 0);
		return;
	}

	/* A word of the destination is in the long at s, after a shift. */
	if (shift < 0) {
		shift += 16;
		s--;
	}
	if (shift > 8) {
		shift = 16 - shift;		/* 1..7: to the right */
		do {
			*d = (*d & ~lmask) | ((WORD) (*(LONG *) s >> shift) & lmask);
			d++; s++;
			if ((n = words) > 0) {
				REPEAT(n, *d++ = *(LONG *) s >> shift; s++)
			}
			*d = (*d & ~rmask) | ((WORD) (*(LONG *) s >> shift) & rmask);
			d++; s++;
			d = (WORD *) ((char *) d + dline);
			s = (WORD *) ((char *) s + sline);
		} while (--high > 0);
	} else {
		do {				/* 1..8: to the left */
			*d = (*d & ~lmask) | ((*(LONG *) s << shift >> 16) & lmask);
			d++; s++;
			if ((n = words) > 0) {
				REPEAT(n, *d++ = *(LONG *) s << shift >> 16; s++)
			}
			*d = (*d & ~rmask) | ((*(LONG *) s << shift >> 16) & rmask);
			d++; s++;
			d = (WORD *) ((char *) d + dline);
			s = (WORD *) ((char *) s + sline);
		} while (--high > 0);
	}
}
/*}}}  */
/*{{{  general -- more than 16 bits wide, all functions*/
static void general(d, dline, dbit, s, sline, sbit, wide, high, op)
register WORD *d;
int dline;
int dbit;
register WORD *s;
int sline;
int sbit;
int wide, high;
int op;
{
	register WORD v, a1, a0, x1, x0;
	register int n, shift;
	WORD mask, lmask, rmask;
	int words = (dbit + wide + 15) >> 4;		/* >= 2 */

	a1 = ones(op, 0) ^ ones(op, 1) ^ ones(op, 2) ^ ones(op, 3);
	a0 = ones(op, 0) ^ ones(op, 1);
	x1 = ones(op, 0) ^ ones(op, 2);
	x0 = ones(op, 0);

	lmask = 0xFFFF >> dbit;
	rmask = 0xFFFF << (-(dbit + wide) & 15);
	dline -= words << 1;
	sline -= words << 1;

	shift = sbit - dbit;
	if (shift < 0) {
		shift += 16;
		s--;
	}
	shift = 16 - shift;		/* 1..16, to the right */
	do {
		mask = lmask;
		n = words;
		while (--n > 0) {
			v = *(LONG *) s >> shift;
			s++;
			*d = (*d & (((v & a1) ^ a0) | ~mask))
						^ (((v & x1) ^ x0) & mask);
			d++;
			mask = 0xFFFF;
		}
		v = *(LONG *) s >> shift;
		s++;
		*d = (*d & (((v & a1) ^ a0) | ~rmask)) ^ (((v & x1) ^ x0) & rmask);
		d++;
		d = (WORD *) ((char *) d + dline);
		s = (WORD *) ((char *) s + sline);
	} while (--high > 0);
}
/*}}}  */

/*{{{  bit_blit*/
void bit_blit(dst_map, dx, dy, wide, high, op, src_map, sx, sy)
BITMAP *dst_map;		/* destination */
int dx, dy;			/* and place in it */
int wide, high;			/* size */
int op;				/* function */
BITMAP *src_map;		/* source, or NULL: all pixels are 1 */
int sx, sy;			/* and place in it */
{
	register WORD *d, *s;
	register int n;
	int dline, sline;

	op &= 0xF;

	/* clip */
	if (wide < 0) { dx += wide; wide = -wide; }
	if (high < 0) { dy += high; high = -high; }
	if (dx < 0) { sx -= dx; wide += dx; dx = 0; }
	if (dy < 0) { sy -= dy; high += dy; dy = 0; }
	if (src_map != BIT_NULL) {
		if (sx < 0) { dx -= sx; wide += sx; sx = 0; }
		if (sy < 0) { dy -= sy; high += sy; sy = 0; }
		if ((n = src_map->wide - sx) < wide) wide = n;
		if ((n = src_map->high - sy) < high) high = n;
	}
	if ((n = dst_map->wide - dx) < wide) wide = n;
	if ((n = dst_map->high - dy) < high) high = n;
	if (wide < 1 || high < 1) return;

	/* Only the lower or the upper two bits of the function count if the
	 * source is the same everywhere.  If they are the same, the source does
	 * not matter.
	 */
	if (src_map == BIT_NULL)
		op = (op >> 2) * 5;
	if ((op & 3) == (op >> 2))
		src_map = BIT_NULL;

	/* All that follows reads 32 bits at a time, so also the word after the
	 * source.  The screen can be at the end of the memory: then nothing is
	 * after its last word, and to read there is a bus error.  So take the
	 * last line from a copy.
	 */
	if (src_map != BIT_NULL && IS_SCREEN(src_map->primary)
	    && sy + src_map->y0 + high == src_map->primary->high
	    && (sx + src_map->x0 + wide - 1) >> 4 == (BYTE_LINE(src_map) >> 1) - 1
	    && BYTE_LINE(src_map) <= 80) {
		static LONG buf1[80/4 + 1];
		static BITMAP b1 = { buf1, &b1, 0, 0, 640, 1, 1, _STATIC, 0, 0, 0, 0 };
		int down = dst_map->data == src_map->data
				&& dy + dst_map->y0 > sy + src_map->y0;

		high--;
		sline = BYTE_LINE(src_map);
		if (!down && high > 0)
			bit_blit(dst_map, dx, dy, wide, high, op, src_map, sx, sy);
		memcpy(buf1, (char *) src_map->data
				+ mul(sy + src_map->y0 + high, sline), sline);
		bit_blit(dst_map, dx, dy + high, wide, 1, op, &b1,
						sx + src_map->x0, 0);
		if (down && high > 0)
			bit_blit(dst_map, dx, dy, wide, high, op, src_map, sx, sy);
		return;
	}

	dx += dst_map->x0;
	dy += dst_map->y0;
	dline = BYTE_LINE(dst_map);
	d = (WORD *) ((char *) dst_map->data
			+ mul(dy, dline)) + (dx >> 4);

	if (src_map == BIT_NULL) {
		switch (op & 3) {
		case 0:	fill(d, dline, dx & 15, wide, high, 0, 0); break;
		case 1:	fill(d, dline, dx & 15, wide, high, 0xFFFF, 0xFFFF);
			break;
		case 3:	fill(d, dline, dx & 15, wide, high, 0, 0xFFFF); break;
		}
		return;
	}

	sx += src_map->x0;
	sy += src_map->y0;
	sline = BYTE_LINE(src_map);

	if (dst_map->data == src_map->data && dy >= sy) {
		if (dy == sy) {
			if (dx > sx && dx < sx + wide) {
				/* To the right on the same lines: go through a
				 * buffer, from the right to the left.
				 */
				static LONG buf[640/32 * 32];
				static BITMAP b = { buf, &b, 0, 0, 640, 32, 1,
							_STATIC, 0, 0, 0, 0 };
				static BITMAP p;
				int w, h, x, y;

				p = *dst_map->primary;	/* coordinates of 0,0 */
				p.primary = &p;
				p.x0 = p.y0 = 0;
				for (y = 0; y < high; y += h) {
					h = high - y;
					if (h > 32) h = 32;
					for (x = wide; x > 0; x -= w) {
						w = x > 512 ? 512 : x;
						bit_blit(&b, (sx+x-w) & 31, 0,
							w, h, SRC, &p,
							sx+x-w, sy+y);
						bit_blit(&p, dx+x-w, dy+y, w, h,
							op, &b, (sx+x-w) & 31,
							0);
					}
				}
				return;
			}
		} else if (dy < sy + high) {
			/* down: start with the last line */
			dy += high - 1;
			sy += high - 1;
			d = (WORD *) ((char *) dst_map->data
			    + mul(dy, dline)) + (dx >> 4);
			s = (WORD *) ((char *) src_map->data
			    + mul(sy, sline)) + (sx >> 4);
			dline = -dline;
			sline = -sline;
			goto draw;
		}
	}
	s = (WORD *) ((char *) src_map->data
			+ mul(sy, sline)) + (sx >> 4);
draw:
	if (wide <= 16)
		narrow(d, dline, dx & 15, s, sline, sx & 15, wide, high, op);
	else if (op == OPCODE(SRC))
		copy(d, dline, dx & 15, s, sline, sx & 15, wide, high);
	else
		general(d, dline, dx & 15, s, sline, sx & 15, wide, high, op);
}
/*}}}  */

/*{{{  bit_string -- draw characters side by side*/
/* The same as a bit_blit() for each character, but it does the slow part, to
 * check and to clip, only once.
 */
void bit_string(dst_map, dx, dy, wide, high, op, glyph, str, n)
BITMAP *dst_map;		/* destination */
int dx, dy;			/* and place of the first character in it */
int wide, high;			/* size of a character */
int op;				/* function */
BITMAP **glyph;			/* the characters, all of this size */
register unsigned char *str;	/* the text */
register int n;			/* and its length */
{
	register BITMAP *g;
	register WORD *d;
	register char *map;
	int dline, sline;

	if (wide > 16 || dx < 0 || dy < 0 || n <= 0
			|| dx + n * wide > dst_map->wide
			|| dy + high > dst_map->high) {
		while (--n >= 0) {
			bit_blit(dst_map, dx, dy, wide, high, op,
							glyph[*str++], 0, 0);
			dx += wide;
		}
		return;
	}

	op &= 0xF;
	dx += dst_map->x0;
	dy += dst_map->y0;
	dline = BYTE_LINE(dst_map);
	d = (WORD *) ((char *) dst_map->data + mul(dy, dline));

	map = 0;
	sline = 0;
	do {
		g = glyph[*str++];
		if ((char *) g->data != map) {
			map = (char *) g->data;
			sline = BYTE_LINE(g);
		}
		narrow(d + (dx >> 4), dline, dx & 15,
			(WORD *) (g->y0 ? map + mul(g->y0, sline) : map)
				+ (g->x0 >> 4),
			sline, g->x0 & 15, wide, high, op);
		dx += wide;
	} while (--n > 0);
}
/*}}}  */

/*  bit_shrink -- shrink an 8-bit bitmap into a 1 bit bitmap (never needed) */
BITMAP *bit_shrink(src_map, bg_color)
BITMAP *src_map;
int bg_color;
{
	return 0;
}
