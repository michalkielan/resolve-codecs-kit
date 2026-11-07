# Building Linux bundles using Dockerfiles

Run these commands from the repository root. Each image builds the Linux bundle
and contains the resulting archive at
`/bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz`.

Use either Docker or Podman: replace `docker` in the commands below with
`podman` to use Podman.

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

The archive will be copied to the repository root. Extract it into DaVinci
Resolve's IOPlugins directory to install the bundle.
