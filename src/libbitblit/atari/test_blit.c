/* Compare bit_blit() with a simple version that goes pixel by pixel. */

#include "screen.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/times.h>
#include <time.h>

#define W	160
#define H	24
#define N	(W/32*H)

typedef unsigned long LONG;
static LONG a[N+2], b[N+2], a0[N+2], s[N+2];

static int get(m, x, y) LONG *m; int x, y;
{ return (m[y*(W/32) + (x>>5)] >> (31 - (x&31))) & 1; }

static void put(m, x, y, v) LONG *m; int x, y, v;
{
	LONG bit = 0x80000000L >> (x&31);
	if (v) m[y*(W/32) + (x>>5)] |= bit; else m[y*(W/32) + (x>>5)] &= ~bit;
}

int main(argc, argv) int argc; char **argv;
{
	static BITMAP da = { a+1, &da, 0, 0, W, H, 1, _STATIC, 0, 0, 0, 0 };
	static BITMAP ds = { s+1, &ds, 0, 0, W, H, 1, _STATIC, 0, 0, 0, 0 };
	static BITMAP scr = { 0, &scr, 0, 0, 640, 400, 1, _STATIC, 0, 0, 0, 0 };
	BITMAP *sp;
	int i, n, x, y, w, h, sx, sy, op, px, py, v, same, bad = 0;
	int runs = argc > 1 ? atoi(argv[1]) : 2000;
	struct tms t;
	long t0;

	srand(argc > 2 ? atoi(argv[2]) : 1);
	for (n = 0; n < runs && bad < 10; n++) {
		for (i = 0; i < N+2; i++) {
			a0[i] = a[i] = b[i] = ((LONG) rand() << 17) ^ ((LONG) rand() << 5) ^ rand();
			s[i] = ((LONG) rand() << 17) ^ ((LONG) rand() << 5) ^ rand();
		}
		op = rand() >> 3 & 15;
		if ((n & 3) == 0) op = SRC;
		same = (n % 5) == 1;
		sp = same ? &da : (n % 7) == 2 ? 0 : &ds;
		w = (n & 1) ? rand() % 20 + 1 : rand() % W + 1;
		h = rand() % H + 1;
		x = rand() % (W + 20) - 10;
		y = rand() % (H + 6) - 3;
		sx = rand() % (W + 20) - 10;
		sy = (n % 10) == 1 ? y : rand() % (H + 6) - 3;
		if (n % 11 == 3) { x &= ~7; sx &= ~7; w = 8; op = (n & 1) ? SRC : 3; }
		/* with a screen as the source the last line goes another way */
		da.type = ds.type = (n % 3) ? _STATIC : _SCREEN;
		if (n % 6 == 0) { sx = W - rand() % 40 - 1; sy = H - rand() % h - 1; }
		for (py = 0; py < H; py++) for (px = 0; px < W; px++) {
			if (px < x || px >= x+w || py < y || py >= y+h) continue;
			if (sp != 0) {
				if (px-x+sx < 0 || px-x+sx >= W) continue;
				if (py-y+sy < 0 || py-y+sy >= H) continue;
				v = get(same ? a0+1 : s+1, px-x+sx, py-y+sy);
			} else v = 1;
			put(b+1, px, py, (op >> (2*v + get(a0+1, px, py))) & 1);
		}
		bit_blit(&da, x, y, w, h, op, sp, sx, sy);
		for (i = 0; i < N+2; i++) if (a[i] != b[i]) break;
		if (i < N+2) {
			printf("BAD run %d: long %d is %08lx, not %08lx: to %d,%d size %d,%d op %d from %d,%d %s\n",
				n, i-1, a[i], b[i], x, y, w, h, op, sx, sy,
				same ? "same" : sp ? "other" : "none");
			bad++;
		}
	}
	da.type = ds.type = _STATIC;
	printf("%d runs, %d bad\n", n, bad);

	/* bit_string() must do the same as many bit_blit()s */
	{
		static BITMAP db = { b+1, &db, 0, 0, W, H, 1, _STATIC, 0, 0, 0, 0 };
		static BITMAP ga[8], sub, sub2, *glyph[8];
		static unsigned char str[W];
		int old = bad;

		for (n = 0; n < runs && bad < 10; n++) {
			for (i = 0; i < N+2; i++) {
				a[i] = b[i] = ((LONG) rand() << 17) ^ rand();
				s[i] = ((LONG) rand() << 17) ^ ((LONG) rand() << 5) ^ rand();
			}
			op = (n & 1) ? SRC : (rand() >> 3 & 15);
			w = rand() % 18 + 1;
			h = rand() % 16 + 1;
			for (i = 0; i < 8; i++) {
				ga[i] = ds;
				ga[i].primary = &ds;
				ga[i].x0 = i * w; ga[i].y0 = n % 3;
				ga[i].wide = w; ga[i].high = h;
				glyph[i] = &ga[i];
			}
			i = rand() % 12;
			for (v = 0; v < i; v++) str[v] = rand() >> 3 & 7;
			sub = da; sub.primary = &da;
			sub2 = db; sub2.primary = &db;
			sub.x0 = sub2.x0 = rand() % 40; sub.y0 = sub2.y0 = rand() % 5;
			sub.wide = sub2.wide = W - 50; sub.high = sub2.high = H - 5;
			x = (n % 5) ? rand() % 30 : rand() % W - 20;
			y = (n % 5) ? rand() % 4 : rand() % H - 5;
			for (v = 0; v < i; v++)
				bit_blit(&sub2, x + v*w, y, w, h, op, glyph[str[v]], 0, 0);
			bit_string(&sub, x, y, w, h, op, glyph, str, i);
			for (v = 0; v < N+2; v++) if (a[v] != b[v]) break;
			if (v < N+2) {
				printf("BAD string %d: %d chars %dx%d op %d at %d,%d\n",
							n, i, w, h, op, x, y);
				bad++;
			}
		}
		printf("%d strings, %d bad\n", n, bad - old);
	}

	/* speed, in ticks of 1/60 s */
	if ((scr.data = (void *) malloc(32000)) == 0) return 1;
#define TIME(name, count, stmt) \
	t0 = times(&t); for (i = 0; i < count; i++) stmt; \
	t0 = times(&t) - t0; \
	printf("%-32s %5ld us\n", name, t0 * 16667 / count)
	TIME("8x16 character, on a byte", 4000, bit_blit(&scr, 80, 100, 8, 16, SRC, &ds, 40, 0));
	TIME("8x16 character, not on a byte", 2000, bit_blit(&scr, 83, 100, 8, 16, SRC, &ds, 40, 0));
	TIME("9x15 character", 2000, bit_blit(&scr, 90, 100, 9, 15, SRC, &ds, 27, 0));
	{
		static BITMAP *g[1]; static unsigned char str[80];
		g[0] = &ds; ds.wide = 8; ds.high = 16;
		TIME("80 characters 8x16, on a byte", 100, bit_string(&scr, 0, 100, 8, 16, SRC, g, str, 80));
		TIME("79 characters 8x16, not on a byte", 100, bit_string(&scr, 3, 100, 8, 16, SRC, g, str, 79));
		ds.wide = 7; ds.high = 11;
		TIME("80 characters 7x11", 100, bit_string(&scr, 3, 100, 7, 11, SRC, g, str, 80));
		ds.wide = W; ds.high = H;
	}
	TIME("cursor 8x16", 4000, bit_blit(&scr, 80, 100, 8, 16, 5, 0, 0, 0));
	TIME("mouse 16x16 or", 1000, bit_blit(&scr, 75, 100, 16, 16, SRC|DST, &ds, 0, 0));
	TIME("clear 640x400", 50, bit_blit(&scr, 0, 0, 640, 400, 0, 0, 0, 0));
	TIME("scroll 640x400", 50, bit_blit(&scr, 0, 0, 640, 384, SRC, &scr, 0, 16));
	TIME("scroll 500x300", 50, bit_blit(&scr, 40, 40, 500, 284, SRC, &scr, 40, 56));
	TIME("copy 500x300 shifted by 3", 50, bit_blit(&scr, 40, 40, 500, 284, SRC, &scr, 43, 56));
	TIME("copy 500x300 shifted by 8", 50, bit_blit(&scr, 40, 40, 500, 284, SRC, &scr, 48, 56));
	TIME("xor 500x300", 20, bit_blit(&scr, 40, 40, 500, 284, SRC^DST, &scr, 45, 56));
	return bad != 0;
}
