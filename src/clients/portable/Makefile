include ../../../Configfile

TARGETS=	$(GROPBM) hpmgr ico ify mgrload mgrplot mgrsketch mphoon pgs sh simple $(TEXMGR) text2font
ALLTARGETS=	gropbm    hpmgr ico ify mgrload mgrplot mgrsketch mphoon pgs sh simple texmgr    text2font

all:
		for i in $(TARGETS); do (cd $$i; $(MAKE) all); done
		(cd xbd; $(MAKE) -f Makefile.mgr all)

install:
		for i in $(TARGETS); do (cd $$i; $(MAKE) install); done
		(cd xbd; $(MAKE) -f Makefile.mgr install)

depend:
		for i in $(TARGETS); do (cd $$i; $(MAKE) depend); done
		(cd xbd; $(MAKE) -f Makefile.mgr depend)

clean:
		for i in $(ALLTARGETS); do (cd $$i; $(MAKE) clean); done
		(cd xbd; $(MAKE) -f Makefile.mgr clean)

clobber:
		for i in $(ALLTARGETS); do (cd $$i; $(MAKE) clobber); done
		(cd xbd; $(MAKE) -f Makefile.mgr clobber)
