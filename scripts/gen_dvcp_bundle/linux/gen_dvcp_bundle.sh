#!/bin/bash
# Packages the Linux plugin bundle for DaVinci Resolve.
#
# Copies the plugin library and ffmpeg shared libraries into the bundle
# directory structure expected by DaVinci Resolve, creates SONAME symlinks
# for versioned .so files, and produces a .tar.gz archive.
#
# Usage: gen_dvcp_bundle.sh <output-archive> <plugin-library> <runtime-lib>...
set -e

OUT="$1"
PLUGIN="$2"
shift 2

TMP=$(mktemp -d)

mkdir -p "$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64"
cp "$PLUGIN" "$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp"

for f in "$@"; do
    case "$f" in
        *.so|*.so.*)
            # copy real .so to bundle directory
            cp -Lf "$f" "$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/"
            # create local symlink ex. libavcodec.so -> libavcodec.so.61
            if [[ "$f" == *.so ]]; then
                BASENAME=$(basename "$f")
                SONAME=$(readelf -d "$f" | awk '/SONAME/ {print $5}' | tr -d '[]')
                if [ -n "$SONAME" ]; then
                    ln -sf "$BASENAME" "$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/$SONAME"
                fi
            fi
            ;;
    esac
done
chmod 755 "$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp"

tar -czf "$OUT" -C "$TMP" resolve_codecs_kit.dvcp.bundle