# resolve-codecs-kit

**An FFmpeg-powered DaVinci Resolve plugin that adds audio and video codec options for exporting media.**

The plugin provides configurable encoder choices across supported platforms, including software and hardware-accelerated codecs.

## Install

Linux/macOS:

```sh
sh -c "$(curl -fsSL https://raw.githubusercontent.com/michalkielan/resolve-codecs-kit/master/tools/install.sh)"
```

Windows:

```powershell
iex ((New-Object System.Net.WebClient).DownloadString("https://raw.githubusercontent.com/michalkielan/resolve-codecs-kit/master/tools/install.sh"))
```

## Build

Build the plugin with Bazel:

```sh
bazel build //:resolve_codecs_kit
```


## Licence
[GNU GPL-3.0](https://github.com/michalkielan/resolve-codecs-kit/blob/master/LICENSE)

<sub>This is an independent, community-developed project. It is not affiliated with, endorsed by, or officially supported by Blackmagic Design Pty. Ltd.</sub>
