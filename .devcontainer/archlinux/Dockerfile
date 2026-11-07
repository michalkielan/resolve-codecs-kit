FROM docker.io/library/archlinux:latest AS build

RUN pacman -Syu --noconfirm && \
    pacman -S --noconfirm --needed \
        base-devel \
        ca-certificates \
        clang \
        curl \
        gcc-objc \
        git \
        meson \
        nasm \
        python \
        zlib \
    && pacman -Scc --noconfirm

ARG BAZELISK_VERSION=1.30.0
RUN curl -fsSL \
        "https://github.com/bazelbuild/bazelisk/releases/download/v${BAZELISK_VERSION}/bazelisk-linux-amd64" \
        -o /usr/local/bin/bazel \
    && chmod +x /usr/local/bin/bazel

WORKDIR /src
COPY . .

RUN bazel build --config=linux //:resolve_codecs_kit_dvcp_bundle_linux_x86_64

FROM docker.io/library/archlinux:latest

COPY --from=build /src/bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz \
    /bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz

CMD ["true"]
