# Building bundles using Dockerfiles

Run these commands from the repository root.

## Rocky Linux

```sh
docker build -f .devcontainer/rocky/Dockerfile \
  -t resolve-codecs-kit-rocky-builder .
docker run --rm -v "$PWD:/out:Z" resolve-codecs-kit-rocky-builder \
  cp /bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz /out/
```

## Ubuntu

```sh
docker build -f .devcontainer/ubuntu/Dockerfile \
  -t resolve-codecs-kit-ubuntu-builder .
docker run --rm -v "$PWD:/out:Z" resolve-codecs-kit-ubuntu-builder \
  cp /bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz /out/
```

## Arch Linux

```sh
docker build -f .devcontainer/archlinux/Dockerfile \
  -t resolve-codecs-kit-archlinux-builder .
docker run --rm -v "$PWD:/out:Z" resolve-codecs-kit-archlinux-builder \
  cp /bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz /out/
```

## Windows

Run from PowerShell at the repository root:

```powershell
docker build -f .devcontainer/windows/Dockerfile --target builder -t resolve-codecs-kit-windows-builder .
docker create --name rck-extract resolve-codecs-kit-windows-builder
docker cp rck-extract:C:/out/resolve_codecs_kit-windows-x86_64.zip ./
```

The archive will be copied to the repository root. Extract it into DaVinci
Resolve's IOPlugins directory to install the bundle.
