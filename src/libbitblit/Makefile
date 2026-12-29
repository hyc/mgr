include ../../Configfile

all:
		for i in $(BITBLIT) bitmap seqbitmap movie; do (cd $$i; $(MAKE) all); done
		$(RMF) libbitblit.a
		for i in $(BITBLIT) bitmap seqbitmap movie; do (cd $$i; ar cr ../libbitblit.a *.o); done
		$(RANLIB) libbitblit.a

install:	all
		install -c -m 644 libbitblit.a $(LIBDIR)
		$(RANLIB) $(LIBDIR)/libbitblit.a
		install -c -m 644 bitblit.3 $(MANDIR)/man3
		install -c -m 644 bitmap/bitmap.5 $(MANDIR)/man5

depend:
		for i in $(BITBLIT) movie bitmap seqbitmap test; do (cd $$i; $(MAKE) depend); done

clean:
		for i in $(BITBLIT) bitmap seqbitmap movie; do (cd $$i; $(MAKE) clean); done

clobber:
		for i in $(BITBLIT) bitmap seqbitmap movie test; do (cd $$i; $(MAKE) clobber); done
		$(RMF) libbitblit.a
