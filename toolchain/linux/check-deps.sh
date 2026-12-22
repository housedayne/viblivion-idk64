#!/bin/sh
# Fails unless a Linux release archive runs on glibc 2.35 with only the base system: the binaries and the FFmpeg
# libraries beside it may need nothing outside the archive but libc, libm, libdl, libpthread, librt, libz and the
# loader. Usage: check-deps.sh <viblivion-*.tar.gz>
set -e

ARCHIVE="${1:?usage: check-deps.sh <archive.tar.gz>}"
MAX_GLIBC=2.35
W=$(mktemp -d)
trap 'rm -rf "$W"' EXIT INT TERM
tar -xzf "$ARCHIVE" -C "$W"
BAD=0
BASE='libc.so.6 libm.so.6 libdl.so.2 libpthread.so.0 librt.so.1 libz.so.1 ld-linux-x86-64.so.2 ld-linux-aarch64.so.1'
newest() { sort -t. -k1,1n -k2,2n | tail -n 1; }

for f in "$W/Oblivion64" "$W/idk64-launcher" "$W/glodbake" "$W"/lib*.so.*; do
    [ -f "$f" ] || continue
    name=$(basename "$f")
    for lib in $(readelf -d "$f" | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p'); do
        case " $BASE " in *" $lib "*) continue ;; esac
        [ -f "$W/$lib" ] && continue
        echo "BAD   $name needs $lib, which is neither in the archive nor the base system"
        BAD=1
    done
    newest=$(readelf -V -W "$f" | grep -oE 'Name: GLIBC_[0-9.]+' | sed 's/Name: GLIBC_//' | newest)
    if [ -n "$newest" ] && [ "$(printf '%s\n%s\n' "$newest" "$MAX_GLIBC" | newest)" != "$MAX_GLIBC" ]; then
        echo "BAD   $name needs GLIBC_$newest, newer than $MAX_GLIBC"
        BAD=1
    fi
    if readelf -V -W "$f" | grep -qE 'Name: (GLIBCXX|CXXABI)_'; then
        echo "BAD   $name links the system libstdc++ (link it statically)"
        BAD=1
    fi
    if readelf -lW "$f" | grep 'GNU_STACK' | grep -q 'RWE'; then
        echo "BAD   $name has an executable stack"
        BAD=1
    fi
    echo "ok    $name (glibc ${newest:-none})"
done

for entry in $(readelf -d "$W/Oblivion64" | sed -n 's/.*(R\(UN\)\{0,1\}PATH).*\[\(.*\)\]/\2/p' | tr ':' ' '); do
    [ "$entry" = '$ORIGIN' ] || { echo "BAD   search path $entry is not \$ORIGIN"; BAD=1; }
done
exit $BAD
