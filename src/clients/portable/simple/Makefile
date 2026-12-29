include ../../../../Configfile

CFLAGS=		$(CCFLAGS) $(CPPFLAGS)

PRGS=		browse clock clock2 cut mclock window_print mgrbiff iconmail \
		iconmsgs mgrview squeeze unsqueeze mgrmsgs mgrmail \
		mgrshowfont startup close omgrmail mgrsclock mgrmode maze \
		pbmrawtomgr pgmrawtomgr ppmrawtomgr \
		set_termcap mnew mless mvi resetwin ismgrterm $(ITIMERPRGS) \
		bdftomgr mgrfont2vga vgafont2mgr

all:		$(PRGS)

omgrmail:	omgrmail.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

maze:		maze.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

close:		close.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

startup:	startup.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mgrmsgs:	mgrmsgs.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mgrmail:	mgrmail.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mgrmode:	mgrmode.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mgrshowfont:	mgrshowfont.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

clock:		clock.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

clock2:		clock2.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

browse:		browse.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

cut:		cut.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mclock:		mclock.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

window_print:	window_print.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mgrbiff:	mgrbiff.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

iconmail:	iconmail.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

iconmsgs:	iconmsgs.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mgrview:	mgrview.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mgrsclock:	mgrsclock.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

set_termcap:	set_termcap.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mnew:		mnew.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mless:		mless.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

mvi:		mvi.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

ismgrterm:	ismgrterm.c
		$(CC) $(CFLAGS) -DPROBE -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

resetwin:	resetwin.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

pilot:		pilot.c
		$(CC) $(CFLAGS) -o $@ $@.c $(LIBDIR)/libmgr.a $(EXTRALIBS)

bdftomgr:	bdftomgr.c
		$(CC) $(CFLAGS) -o $@ $@.c

mgrfont2vga:	mgrfont2vga.c
		$(CC) $(CFLAGS) -o $@ $@.c

vgafont2mgr:	vgafont2mgr.c
		$(CC) $(CFLAGS) -o $@ $@.c

install:        all
		install -s -c $(PRGS) $(BINDIR)
		install -c -m 644 *.1 $(MANDIR)/man1

depend:
		$(MKDEP) $(MKDEPFLAGS) $(CPPFLAGS) *.c > $(MKDEPOUT)

clean:
		$(RMF) *.o

clobber:	clean
		$(RMF) core $(PRGS)
		$(ZILCH) $(DEPFILE)

include $(DEPFILE)
