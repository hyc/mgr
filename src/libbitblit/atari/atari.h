/* Bitmaps on the Atari ST in high resolution (640x400, 1 plane), and in
 * memory: the most significant bit is on the left, a 1 bit is black, and each
 * line is padded to 32 bits.  This is the external format of MGR too, so
 * nothing needs to be flipped.
 */
#define DATA unsigned long

#include <mgr/bitblit.h>

#define LOGBITS 5
#define BITS (~(~(DATA)0<<LOGBITS))

#define bit_linesize(wide,depth) ((((depth)*(wide)+BITS)&~BITS)>>3)

#define BIT_SIZE(m) BIT_Size(BIT_WIDE(m), BIT_HIGH(m), BIT_DEPTH(m))
#define BIT_Size(wide,high,depth) (((((depth)*(wide)+BITS)&~BITS)*(high))>>3)

/* longs and bytes in a line; the depth is always 1 */
#define BIT_LINE(x) (((x)->primary->wide+BITS)>>LOGBITS)
#define BYTE_LINE(x) (BIT_LINE(x)<<2)

#include <string.h>

extern void display_close(BITMAP *);
