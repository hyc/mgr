include ../../Configfile

CFLAGS=		$(CCFLAGS) $(CPPFLAGS)
OBJS=		select.o compat.o

all:		libminix.a

libminix.a:	$(OBJS)
		$(RMF) $@
		ar cr $@ $(OBJS)

$(OBJS):	$(INCLUDEDIR)/minix/termios.h

$(INCLUDEDIR)/minix/termios.h:
		sed 's/unsigned int speed_t/unsigned short speed_t/' /usr/include/termios.h > $@

install:	libminix.a
		install -c -m 644 libminix.a $(LIBDIR)

clean:
		$(RMF) $(OBJS)

clobber:	clean
		$(RMF) libminix.a
