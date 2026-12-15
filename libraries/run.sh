#!/bin/sh
# Builds the libraries into build/, then the programs that use them, and runs each.
#
#   sh run.sh                 (HKLC=path/to/hklc sh run.sh for another compiler)
#
# For Linux. clang has to be on the PATH. Python is used if it is there.

set -e
cd "$(dirname "$0")"
hklc=${HKLC:-hklc}
mkdir -p build
# Where the programs look for libledger.so and the others.
export LD_LIBRARY_PATH="$PWD/build${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

echo "== the libraries"
"$hklc" build ledger/lib.hkl -o build/libledger.so --header
"$hklc" build checksum/lib.hkl -o build/libchecksum.a --header
"$hklc" build plugins/shout/lib.hkl -o build/libshout.so
clang -shared -fPIC plugins/rot13.c -o build/librot13.so

echo "== C programs"
clang -Ibuild from_c/use_ledger.c -Lbuild -lledger -o build/use_ledger
build/use_ledger
# A static library of hkl needs what every hkl program is linked with.
clang -Ibuild from_c/use_checksum.c build/libchecksum.a -lm -pthread -ldl -o build/use_checksum
build/use_checksum

echo "== hkl, linked with libraries"
"$hklc" build linked/main.hkl -o build/linked
build/linked

echo "== hkl, loading libraries while it runs"
"$hklc" build plugins/host.hkl -o build/host
build/host shout rot13 ledger no_such_plugin

echo "== bindings of C"
"$hklc" build bindings/app/main.hkl -o build/app
build/app
"$hklc" build bindings/sorting.hkl -o build/sorting
build/sorting

if command -v python3 > /dev/null; then
    echo "== Python"
    # The library reads this when it is first called.
    LEDGER_CURRENCY=USD python3 python/use_ledger.py build/libledger.so
fi
