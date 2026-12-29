/* The screen of an Atari ST under Minix 2.0
 *
 * The kernel lends the screen memory of a console to the owner of /dev/mouse,
 * see <sys/mouse.h>.  There is no memory protection, so drawing needs no help.
 */

#include "screen.h"
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/mouse.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MOUSE_DEV	0x0440		/* /dev/mouse: 4, 64 */

static struct ms_screen scr;
static int graph;			/* now in graphics mode */

/*{{{  screen_fd -- find /dev/mouse among the open files*/
static int screen_fd(void)
/* The program has opened the mouse, and only one can do that. */
{
	register int fd;
	struct stat st;

	for (fd = 0; fd < 20; fd++) {
		if (fstat(fd, &st) == 0 && S_ISCHR(st.st_mode)
				&& (st.st_rdev & 0xFFFF) == MOUSE_DEV) return fd;
	}
	return -1;
}
/*}}}  */
/*{{{  bit_grafscreen, bit_textscreen*/
void bit_grafscreen(void)
{
	if (!graph && ioctl(screen_fd(), MSIOGRAPH, &scr) == 0) graph = 1;
}

void bit_textscreen(void)
{
	if (graph) ioctl(screen_fd(), MSIOTEXT, (void *) 0);
	graph = 0;
}
/*}}}  */
/*{{{  bit_initscreen -- find the screen memory*/
DATA *bit_initscreen(char *name, int *width, int *height,
					unsigned char *depth, void **devi)
{
	static char env[40];

	if (screen_fd() < 0 && open(name, O_RDWR) < 0) {
		/* MGR has the screen: it told us where that is */
		char *p = getenv("MGRSCREEN");
		unsigned long base;

		if (p == 0 || sscanf(p, "%lx %d %d", &base, width, height) != 3)
			return (DATA *) 0;
		*depth = 1;
		*devi = (void *) 0;
		return (DATA *) base;
	}
	bit_grafscreen();
	if (!graph) return (DATA *) 0;
	if (scr.ms_depth != 1) {
		bit_textscreen();
		fprintf(stderr, "A high resolution (monochrome) screen is needed\n");
		return (DATA *) 0;
	}
	*width = scr.ms_wide;
	*height = scr.ms_high;
	*depth = 1;
	*devi = (void *) 0;
	/* for screendump and other programs that MGR starts */
	sprintf(env, "MGRSCREEN=%lx %d %d", (unsigned long) scr.ms_base,
							*width, *height);
	putenv(env);
	return (DATA *) scr.ms_base;
}
/*}}}  */
/*{{{  display_close*/
void display_close(BITMAP *bitmap)
{
	bit_textscreen();
}
/*}}}  */

/* the palette: 0 is white, 1 is black */

unsigned int fg_color_idx(void) { return 1; }

void setpalette(BITMAP *bp, unsigned int index, unsigned int red,
		unsigned int green, unsigned int blue, unsigned int maxi)
{
}

void getpalette(BITMAP *bp, unsigned int index, unsigned int *red,
		unsigned int *green, unsigned int *blue, unsigned int *maxi)
{
	*red = *green = *blue = (index == 0);
	*maxi = 1;
}
