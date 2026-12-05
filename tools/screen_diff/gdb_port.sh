#!/bin/sh
# Runs the port under gdb for tools/screen_diff/run.py: PORT_BIN=tools/screen_diff/gdb_port.sh. On a crash, the backtrace
# and the locals of the two frames below it go to $GDB_OUT (default /tmp/gdbout.txt).
root=$(cd "$(dirname "$0")/../.." && pwd)
exec gdb -q -batch -ex "handle SIGUSR1 SIGUSR2 SIGPIPE nostop noprint" -ex run -ex "bt 12" -ex "frame 1" -ex "info locals" \
    -ex "frame 2" -ex "info locals" --args "$root/build/diaulos" "$@" > "${GDB_OUT:-/tmp/gdbout.txt}" 2>&1
