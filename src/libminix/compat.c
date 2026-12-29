/* Unix calls that Minix 2.0 lacks */

#include <compat.h>
#include <ctype.h>
#include <errno.h>

int getdtablesize(void)
{
	return 20;
}

int killpg(pid_t pgrp, int sig)
{
	return kill(-pgrp, sig);
}

int setreuid(uid_t ruid, uid_t euid)
{
	return setuid(ruid);
}

int setregid(gid_t rgid, gid_t egid)
{
	return setgid(rgid);
}

int strncasecmp(const char *a, const char *b, size_t n)
{
	int c, d;

	for (; n > 0; n--) {
		c = tolower(*(unsigned char *) a++);
		d = tolower(*(unsigned char *) b++);
		if (c != d) return c - d;
		if (c == 0) break;
	}
	return 0;
}

int strcasecmp(const char *a, const char *b)
{
	return strncasecmp(a, b, (size_t) -1);
}

/* A simple generator with 31 good bits; rand() of the C library has 15. */

static unsigned long seed = 1;

void srandom(unsigned int s)
{
	seed = s;
}

long random(void)
{
	seed = seed * 1103515245L + 12345;
	return ((seed >> 16) ^ (seed << 15)) & 0x7FFFFFFFL;
}

int nice(int incr)
{
	return 0;
}
