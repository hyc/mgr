include ../Configfile

TARGETS=	libbitblit libmgr tools $(EMULIB) $(SERVER) clients

all:
		for i in $(TARGETS) ; do (cd $$i; $(MAKE) all); done
                
install:
		for i in $(TARGETS) ; do (cd $$i; $(MAKE) install); done

depend:
		for i in libbitblit libmgr clients $(SERVER) ; do (cd $$i; $(MAKE) depend); done

clean:
		for i in $(TARGETS) ; do (cd $$i; $(MAKE) clean); done

clobber:
		for i in $(TARGETS) ; do (cd $$i; $(MAKE) clobber); done
