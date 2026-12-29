#!/bin/sh
# minix/build.sh [data|libs|server|clients|clean]...: build and install MGR on
# Minix 2.0 for the Atari ST. Run it as root in the top folder, on a machine
# with 4 MB: README.minix has the details. One make at a time, to save memory.

MGR=/usr/mgr
MAKE=${MAKE-gmake}
CC1=/usr/local/gnu/bin/gcc-ack-cc1
LIBS="libminix libbitblit libmgr tools"
CLIENTS="examples icon misc bitblit/simple portable/ico portable/ify
portable/mgrplot portable/mgrsketch portable/simple portable/text2font
portable/sh"

[ -f Configfile ] || cp Configfile.minix Configfile
mkdir -p $MGR/bin $MGR/lib $MGR/include $MGR/man/man1 $MGR/man/man3 $MGR/man/man5
[ $# = 0 ] && set data libs server clients

for what
do
	case $what in
	data)
		cp -r include/mgr include/minix $MGR/include
		cp -r font hfont icon menus misc $MGR
		cp minix/fontrc $MGR/font/.mgrc
		cp minix/mgrc minix/demo $MGR
		cp minix/mgr.sh /usr/local/bin/mgr
		chmod 755 /usr/local/bin/mgr
		grep '^px|mgr|' /etc/termcap >/dev/null || cat minix/termcap >>/etc/termcap
		;;
	libs)
		# First the folders where libbitblit would start one more make.
		for i in atari bitmap seqbitmap movie
		do
			(cd src/libbitblit/$i && $MAKE all) || exit 1
		done
		for i in $LIBS; do (cd src/$i && $MAKE install) || exit 1; done
		;;
	server)
		# With -O the compiler needs 2.6 MB for this file: nobody else
		# may be logged in then, and with the network it is too much on a
		# 4 MB machine. If that fails, compile it without -O.
		chmem =2000000 $CC1
		(cd src/mgr && $MAKE put_window.o)
		r=$?
		chmem =1433600 $CC1
		# the compiler leaves a broken put_window.o when it fails
		[ $r = 0 ] || (cd src/mgr && rm -f put_window.o &&
				$MAKE put_window.o CCFLAGS=) || exit 1
		(cd src/mgr && $MAKE install) || exit 1
		chmem =500000 $MGR/bin/mgr
		;;
	clients)
		for i in $CLIENTS; do (cd src/clients/$i && $MAKE install) || exit 1; done
		# These keep one or more pictures of the size of the screen.
		for i in fade mgrlock mgrmag rotate screendump; do chmem =100000 $MGR/bin/$i; done
		# No man pages for programs that are not here; "man" needs whatis.
		for i in $MGR/man/man1/*.1
		do
			[ -f $MGR/bin/`basename $i .1` ] || rm -f $i
		done
		makewhatis $MGR/man
		;;
	clean)
		for i in $LIBS mgr; do (cd src/$i && $MAKE clobber); done
		for i in $CLIENTS; do (cd src/clients/$i && $MAKE clobber); done
		;;
	esac
done
