include ../../Configfile

PRGS=		portable icon misc bitblit $(MACHDEPCLIENTS)
TARGETS=	$(PRGS) $(EXAMPLES) $(MOVIECLIENTS) $(TESTCLIENTS)
ALLTARGETS=	$(PRGS) examples    movie           tests

all:
		for i in $(TARGETS); do (cd $$i; $(MAKE) all); done

install:
		for i in $(TARGETS); do (cd $$i; $(MAKE) install); done

depend:
		for i in $(TARGETS); do (cd $$i; $(MAKE) depend); done

clean:
		for i in $(ALLTARGETS); do (cd $$i; $(MAKE) clean); done

clobber:
		for i in $(ALLTARGETS); do (cd $$i; $(MAKE) clobber); done
