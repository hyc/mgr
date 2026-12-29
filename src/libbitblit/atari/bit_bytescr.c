#include "screen.h"

/* Scroll up a part of the screen; the parts of bytes at the edges come along,
 * they are in the border of the window.
 */
void bit_bytescroll(map,x,y,wide,high,delta)
BITMAP *map;
int x,y,wide,high,delta;
{
	static BITMAP whole;		/* x and y are places on the screen */

	whole = *map->primary;
	whole.primary = &whole;
	wide += x & 7;
	x &= ~7;
	wide &= ~7;
	bit_blit(&whole, x, y, wide, high - delta, BIT_SRC,
						&whole, x, y + delta);
}
