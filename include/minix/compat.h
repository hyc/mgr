/* Unix calls that Minix 2.0 lacks, see libminix */

#ifndef _MGR_MINIX_COMPAT_H
#define _MGR_MINIX_COMPAT_H

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef NSIG
#define NSIG		(_NSIG + 1)
#endif
#ifndef O_NDELAY
#define O_NDELAY	O_NONBLOCK
#endif

extern char *crypt(const char *key, const char *salt);
extern int getdtablesize(void);
extern int killpg(pid_t pgrp, int sig);
extern int nice(int incr);
extern int putenv(const char *string);
extern long random(void);
extern int setregid(gid_t rgid, gid_t egid);
extern int setreuid(uid_t ruid, uid_t euid);
extern void srandom(unsigned int seed);
extern int strcasecmp(const char *a, const char *b);
extern int strncasecmp(const char *a, const char *b, size_t n);
extern int usleep(unsigned long usec);

#define vfork fork

#endif
