include ../../../Configfile

CFLAGS=		$(CCFLAGS) $(CPPFLAGS) $(BLITLIBFLAGS)

OBJS=		atari.o bit_blit.o bit_destroy.o bit_line.o bit_point.o \
		bit_bytescr.o bit_size.o bit_on.o

all:		$(OBJS)

$(OBJS):	screen.h

install:	all

depend:		screen.h
		$(MKDEP) $(MKDEPFLAGS) $(CPPFLAGS) *.c >$(MKDEPOUT)

clean:
		$(RMF) $(OBJS)

clobber:	clean
		$(RMF) screen.h test_blit
		$(ZILCH) $(DEPFILE)

screen.h:
		$(LNS) $(SCREEN).h screen.h

test_blit:	test_blit.c bit_blit.o
		$(CC) $(CFLAGS) -o test_blit test_blit.c bit_blit.o $(LIBEMU)
