#!/bin/bash
# Packages the Windows plugin bundle for DaVinci Resolve.
#
# Copies the plugin library and ffmpeg DLLs into the bundle directory
# structure expected by DaVinci Resolve and produces a .zip archive using
# PowerShell's Compress-Archive.
#
# Usage: gen_dvcp_bundle.sh <output-archive> <plugin-library> <runtime-lib>...
set -e

OUT="$1"
PLUGIN="$2"
shift 2

BUNDLE=bundle/resolve_codecs_kit.dvcp.bundle/Contents/Win64
mkdir -p "$BUNDLE"
cp "$PLUGIN" "$BUNDLE/resolve_codecs_kit.dvcp"
for f in "$@"; do
    case "$f" in
        *.dll) cp "$f" "$BUNDLE/" ;;
    esac
done
powershell -NoProfile -Command "Compress-Archive -Path 'bundle\resolve_codecs_kit.dvcp.bundle' -DestinationPath '$OUT' -Force"