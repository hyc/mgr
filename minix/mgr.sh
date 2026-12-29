#!/bin/sh
# mgr - start the MGR window system on a console with a monochrome screen

PATH=$PATH:/usr/mgr/bin; export PATH
MANPATH=/usr/mgr/man:/usr/local/man:/usr/man; export MANPATH
[ -f "$HOME/.mgrc" ] || set -- -s /usr/mgr/mgrc "$@"
exec /usr/mgr/bin/mgr "$@"
