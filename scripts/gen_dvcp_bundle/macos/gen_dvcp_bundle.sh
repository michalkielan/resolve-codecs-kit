#!/bin/bash
# Packages the macOS plugin bundle for DaVinci Resolve.
#
# On macOS, dylibs built by Bazel contain absolute sandbox paths as their
# install names and dependency references. These paths are ephemeral and
# disappear after the build. fix_dylibs.sh rewrites all references to use
# @loader_path-relative paths so the bundle is self-contained and portable.
#
# Usage: gen_dvcp_bundle.sh <output-archive> <plugin-library> <runtime-lib>...
set -e

OUT="$1"
PLUGIN_SRC="$2"
shift 2

TMP=$(mktemp -d)
BUNDLE="$TMP/resolve_codecs_kit.dvcp.bundle/Contents/MacOS"
PLUGIN="$BUNDLE/resolve_codecs_kit.dvcp"

mkdir -p "$BUNDLE"
cp "$PLUGIN_SRC" "$PLUGIN"

for f in "$@"; do
    case "$f" in
        *.dylib) cp "$f" "$BUNDLE/" ;;
    esac
done

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
bash "$SCRIPT_DIR/fix_dylibs.sh" "$BUNDLE"

chmod 755 "$PLUGIN"
OUT_ABS="$(pwd)/$OUT"
cd "$TMP"
zip -qr "$OUT_ABS" resolve_codecs_kit.dvcp.bundle