include ../../../Configfile

CFLAGS=		$(CCFLAGS) $(CPPFLAGS)

PRGS=		bounce cycle grav grid hilbert stringart walk oclose mgreyes

all:		$(PRGS)

bounce:
		$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

cycle:
		$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

grav:
		$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

grid:
		$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

hilbert:
		$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

walk:		walk.c
		$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

oclose:
		$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

stringart:      art_data.o stringart.o
		$(CC) $(LDFLAGS) -o $@ art_data.o stringart.o $(LIBDIR)/libmgr.a $(EXTRALIBS)

mgreyes:	mgreyes.o
		$(CC) $(LDFLAGS) -o $@ mgreyes.o $(LIBDIR)/libmgr.a $(EXTRALIBS)

install:        all
		install -c -s $(PRGS) $(BINDIR)
		install -c -m 644 *.1 $(MANDIR)/man1

depend:
		$(MKDEP) $(MKDEPFLAGS) $(CPPFLAGS) *.c > $(MKDEPOUT)

clean:
		$(RMF) *.o

clobber:	clean
		$(RMF) core $(PRGS)
		$(ZILCH) $(DEPFILE)

include $(DEPFILE)
