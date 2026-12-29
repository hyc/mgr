/* select() for Minix 2.0 on the Atari
 *
 * The kernel of this Minix can wait for input on terminal lines, see MSIOWAIT
 * in <sys/mouse.h>.  A program that has /dev/mouse open, like the MGR server,
 * can wait for the mouse, the consoles, the serial line and the pseudo ttys at
 * once.  Other programs can wait for one terminal, with a time limit.
 *
 * Files, pipes and output are always ready.
 */

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/mouse.h>
#include <sys/time.h>
#include <sys/times.h>
#include <errno.h>
#include <unistd.h>

#define NFDS		20		/* files that a process can open */
#define TTY_MAJOR	4

/* kinds of lines, from their minor device number; 0 = not looked at yet */
#define K_OTHER		0x100		/* always ready */
#define K_CONS		0x200
#define K_RS		0x300
#define K_MOUSE		0x400
#define K_PTY		0x500		/* master side */
#define K_TTY		0x600		/* another terminal */
#define KIND(k)		((k) & 0xF00)
#define UNIT(k)		((k) & 0xFF)

static short kinds[NFDS];

void select_forget(int fd)
/* the caller has opened fd again */
{
	if (fd >= 0 && fd < NFDS) kinds[fd] = 0;
}

static int kind(int fd)
{
	struct stat st;
	int minor;

	if (kinds[fd] != 0) return kinds[fd];
	if (fstat(fd, &st) < 0) return 0;

	kinds[fd] = K_OTHER;
	if (S_ISCHR(st.st_mode) && ((st.st_rdev >> 8) & 0xFF) == TTY_MAJOR) {
		minor = st.st_rdev & 0xFF;
		if (minor < 16) kinds[fd] = K_CONS | minor;
		else if (minor < 64) kinds[fd] = K_RS | (minor - 16);
		else if (minor == 64) kinds[fd] = K_MOUSE;
		else if (minor < 192) kinds[fd] = K_TTY;
		else kinds[fd] = K_PTY | (minor - 192);
	} else if (S_ISCHR(st.st_mode) && st.st_rdev == (dev_t) 0x0500) {
		kinds[fd] = K_TTY;		/* /dev/tty */
	}
	return kinds[fd];
}

int select(int n, fd_set *r, fd_set *w, fd_set *e, struct timeval *t)
{
	register int fd, k;
	struct ms_wait mw;
	unsigned long want, ready;
	int mouse, self, tty, count;

	want = r != NULL ? r->fds_bits : 0;
	ready = 0;
	mouse = self = tty = -1;
	mw.mw_ptys = 0;
	mw.mw_cons = mw.mw_rs = mw.mw_mouse = mw.mw_self = 0;

	for (fd = 0; fd < NFDS; fd++) {
		if (fd >= n || !(want & (1L << fd))) {
			if (kinds[fd] == K_MOUSE) mouse = fd;
			continue;
		}
		k = kind(fd);
		switch (KIND(k)) {
		case 0:		errno = EBADF; return -1;
		case K_OTHER:	ready |= 1L << fd; continue;
		case K_CONS:	mw.mw_cons |= 1 << UNIT(k); break;
		case K_RS:	mw.mw_rs |= 1 << UNIT(k); break;
		case K_MOUSE:	mw.mw_mouse = 1; mouse = fd; break;
		case K_PTY:	mw.mw_ptys |= 1L << UNIT(k); break;
		}
		if (self >= 0 && mouse < 0) tty = -2;	/* more than one */
		self = fd;
	}
	if (w != NULL && w->fds_bits != 0) ready |= 0x80000000L;

	if (t == NULL) mw.mw_time = -1;
	else mw.mw_time = t->tv_sec * 60 + (t->tv_usec * 6 + 99999L) / 100000L;
	if (ready != 0) mw.mw_time = 0;		/* only look */

	if (mouse >= 0) {
		tty = mouse;
	} else if (self >= 0) {
		if (tty == -2) { errno = EINVAL; return -1; }
		tty = self;
		mw.mw_self = 1;
	} else if (ready == 0) {
		/* Only sleep, each terminal will do. */
		for (tty = 2; tty >= 0; tty--) {
			k = KIND(kind(tty));
			if (k != 0 && k != K_OTHER) break;
		}
		if (tty < 0) {
			sleep((unsigned) (mw.mw_time + 59) / 60);
			return 0;
		}
	}
	if (tty >= 0) {
		count = ioctl(tty, MSIOWAIT, &mw);
		if (count < 0) {
			if (errno != ENOTTY || self < 0) return -1;
			mw.mw_self = 1;		/* an old kernel: it is ready */
			count = 1;
		}
		if (count > 0) for (fd = 0; fd < NFDS && fd < n; fd++) {
			if (!(want & (1L << fd))) continue;
			k = kinds[fd];
			switch (KIND(k)) {
			case K_CONS:	k = mw.mw_cons & (1 << UNIT(k)); break;
			case K_RS:	k = mw.mw_rs & (1 << UNIT(k)); break;
			case K_MOUSE:	k = mw.mw_mouse; break;
			case K_PTY:	k = (mw.mw_ptys >> UNIT(k)) & 1; break;
			default:	k = 0;
			}
			if (k || (mw.mw_self && fd == self)) ready |= 1L << fd;
		}
	}

	count = 0;
	if (r != NULL) {
		r->fds_bits = ready & want;
		for (want &= ready; want != 0; want >>= 1) count += want & 1;
	}
	if (w != NULL) {
		for (ready = w->fds_bits; ready != 0; ready >>= 1)
			count += ready & 1;
	}
	if (e != NULL) e->fds_bits = 0;
	return count;
}

int usleep(unsigned long usec)
{
	struct timeval t;

	t.tv_sec = usec / 1000000L;
	t.tv_usec = usec % 1000000L;
	return select(0, (fd_set *) 0, (fd_set *) 0, (fd_set *) 0, &t);
}

int gettimeofday(struct timeval *t, struct timezone *z)
/* The time of day has no fractions, so count the ticks since the first call. */
{
	static time_t start;
	static clock_t start_ticks;
	struct tms tms;
	clock_t ticks;

	ticks = times(&tms);
	if (start == 0) {
		start = time((time_t *) 0);
		start_ticks = ticks;
	}
	ticks -= start_ticks;
	t->tv_sec = start + ticks / 60;
	t->tv_usec = ticks % 60 * 16667;
	if (z != NULL) z->tz_minuteswest = z->tz_dsttime = 0;
	return 0;
}
