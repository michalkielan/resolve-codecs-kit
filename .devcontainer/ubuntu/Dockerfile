FROM docker.io/library/ubuntu:24.04 AS build

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install --no-install-recommends -y \
        build-essential \
        ca-certificates \
        gobjc \
        meson \
        clang \
        curl \
        make \
        git \
        nasm \
        python3 \
        zlib1g-dev \
    && rm -rf /var/lib/apt/lists/*

ARG BAZELISK_VERSION=1.30.0
RUN curl -fsSL \
        "https://github.com/bazelbuild/bazelisk/releases/download/v${BAZELISK_VERSION}/bazelisk-linux-amd64" \
        -o /usr/local/bin/bazel \
    && chmod +x /usr/local/bin/bazel

WORKDIR /src
COPY . .

RUN bazel build --config=linux //:resolve_codecs_kit_dvcp_bundle_linux_x86_64

FROM docker.io/library/ubuntu:24.04

COPY --from=build /src/bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz \
    /bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz

CMD ["true"]
