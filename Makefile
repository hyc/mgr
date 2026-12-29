include Configfile

TARGETS=	src doc

all:
		for i in $(TARGETS) ; do (cd $$i; $(MAKE) all); done
                
install:
		for i in $(TARGETS) ; do (cd $$i; $(MAKE) install); done

depend:
		for i in src ; do (cd $$i; $(MAKE) depend); done

first:
		install -d $(INCLUDEDIR)
		install -d $(BINDIR)
		install -d $(LIBDIR)
		install -d $(MANDIR)/man1
		install -d $(MANDIR)/man3
		install -d $(MANDIR)/man5
		install -d $(MANDIR)/man6

clean:
		for i in $(TARGETS) ; do (cd $$i; $(MAKE) clean); done

clobber:
		for i in $(TARGETS) ; do (cd $$i; $(MAKE) clobber); done
#		rm -f Configfile

MGR-HOWTO.txt:	MGR-HOWTO.sgml
	format -Tnroff MGR-HOWTO.sgml | qroff > MGR-HOWTO.txt

#{{{}}}
