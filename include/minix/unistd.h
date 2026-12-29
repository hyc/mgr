/* This header of Minix needs <sys/types.h>, and most programs forget that. */
#include <sys/types.h>
#include "/usr/include/unistd.h"
#include <stdlib.h>		/* getopt() */

extern char *optarg;
extern int optind, opterr;
