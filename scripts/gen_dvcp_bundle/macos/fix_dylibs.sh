#!/bin/bash
# Rewrites absolute Bazel sandbox paths in dylib install names and dependency
# references to use @loader_path-relative paths instead.
#
# Usage: fix_dylibs.sh <bundle_macos_dir>
#
# For each file in the bundle (dylibs + plugin), iterates over all ffmpeg
# dylibs and replaces any absolute path reference with @loader_path/<name>.
# Also updates each dylib's own install_name (-id) to use @loader_path.
set -e
BUNDLE="$1"
PLUGIN="$BUNDLE/resolve_codecs_kit.dvcp"

for target in "$BUNDLE"/*.dylib "$PLUGIN"; do
  for dylib in "$BUNDLE"/*.dylib; do
    BASENAME=$(basename "$dylib")
    LIBNAME="${BASENAME%.dylib}"
    OLDPATH=$(otool -L "$target" | grep "$LIBNAME" | grep -v ':$' | awk '{print $1}')
    if [ -n "$OLDPATH" ] && [ "$OLDPATH" != "@loader_path/$BASENAME" ]; then
      install_name_tool -change "$OLDPATH" "@loader_path/$BASENAME" "$target"
    fi
  done
  case "$target" in
  *.dylib)
    BASENAME=$(basename "$target")
    install_name_tool -id "@loader_path/$BASENAME" "$target"
    ;;
  *.dvcp)
    install_name_tool -id "@loader_path/resolve_codecs_kit.dvcp" "$target"
    install_name_tool -add_rpath "@loader_path" "$target"
    ;;
  esac
done
