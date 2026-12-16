# resolve-codecs-kit

[![Build Linux](https://github.com/michalkielan/resolve-codecs-kit/actions/workflows/build-linux.yml/badge.svg)](https://github.com/michalkielan/resolve-codecs-kit/actions/workflows/build-linux.yml)
[![Build macOS](https://github.com/michalkielan/resolve-codecs-kit/actions/workflows/build-macos.yml/badge.svg)](https://github.com/michalkielan/resolve-codecs-kit/actions/workflows/build-macos.yml)
[![Build Windows](https://github.com/michalkielan/resolve-codecs-kit/actions/workflows/build-windows.yml/badge.svg)](https://github.com/michalkielan/resolve-codecs-kit/actions/workflows/build-windows.yml)

**An FFmpeg-powered DaVinci Resolve plugin that adds audio and video codec options for exporting media.**

The plugin provides configurable encoder choices across supported platforms, including software and hardware-accelerated codecs.

**Supported codecs**

Linux: H.264 AMF, H.264 VAAPI, H.265 AMF, H.265 VAAPI

macOS: AAC AudioToolbox, H.264 VideoToolbox, HEVC VideoToolbox

Windows (x86_64): H.264 NVENC, H.265 NVENC 8-bit, H.265 NVENC 10-bit

All platforms: AAC, FDK AAC (Build from source only), Opus, H.264 (X264), H.265 (X265)

## Build

Build the plugin with Bazel:

```sh
bazel build //:resolve_codecs_kit_dvcp_bundle
```

## Install

This unpacks the built plugin bundle into the DaVinci Resolve IOPlugins directory so Resolve can load it.

### Windows

```powershell
Expand-Archive -LiteralPath '.\bazel-bin\resolve_codecs_kit-windows-x86_64.zip' -DestinationPath 'C:\ProgramData\Blackmagic Design\DaVinci Resolve\Support\IOPlugins' -Force
```

### macOS

```sh
if [ -d "/Library/Application Support/Blackmagic Design/DaVinci Resolve/IOPlugins/resolve_codecs_kit.dvcp.bundle" ]; then rm -rf "/Library/Application Support/Blackmagic Design/DaVinci Resolve/IOPlugins/resolve_codecs_kit.dvcp.bundle"; fi && unzip ./bazel-bin/resolve_codecs_kit-macos-arm64.zip -d "/Library/Application Support/Blackmagic Design/DaVinci Resolve/IOPlugins/"
```

### Linux

```sh
if [ -d "/opt/resolve/IOPlugins/resolve_codecs_kit.dvcp.bundle" ]; then rm -rf "/opt/resolve/IOPlugins/resolve_codecs_kit.dvcp.bundle"; fi && tar -xzf ./bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz -C "/opt/resolve/IOPlugins/"
```

## Licence
[GNU GPL-3.0](https://github.com/michalkielan/resolve-codecs-kit/blob/master/LICENSE)

<sub>This is an independent, community-developed project. It is not affiliated with, endorsed by, or officially supported by Blackmagic Design Pty. Ltd.</sub>
