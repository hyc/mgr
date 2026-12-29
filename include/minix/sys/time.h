/* What Minix 2.0 on the Atari lacks: select() and friends, see libminix */

#ifndef _MGR_MINIX_TIME_H
#define _MGR_MINIX_TIME_H

#include <sys/types.h>
#include <time.h>

struct timeval { long tv_sec, tv_usec; };
struct timezone { int tz_minuteswest, tz_dsttime; };

#define FD_SETSIZE	32
typedef struct fd_set { unsigned long fds_bits; } fd_set;

#define FD_ZERO(s)	((void) ((s)->fds_bits = 0))
#define FD_SET(n,s)	((void) ((s)->fds_bits |= 1L << (n)))
#define FD_CLR(n,s)	((void) ((s)->fds_bits &= ~(1L << (n))))
#define FD_ISSET(n,s)	(((s)->fds_bits & (1L << (n))) != 0)

extern int select(int n, fd_set *r, fd_set *w, fd_set *e, struct timeval *t);
extern void select_forget(int fd);
extern int gettimeofday(struct timeval *t, struct timezone *z);

#endif
