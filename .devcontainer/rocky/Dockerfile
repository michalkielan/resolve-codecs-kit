FROM docker.io/library/rockylinux:9 AS build

RUN dnf install -y dnf-plugins-core epel-release \
    && dnf config-manager --set-enabled crb \
    && dnf makecache \
    && dnf install -y \
        ca-certificates \
        clang \
        gcc-toolset-14-gcc \
        gcc-toolset-14-gcc-c++ \
        gcc-objc \
        gcc-objc++ \
        git \
        make \
        nasm \
        python3 \
        zlib-devel \
    && dnf clean all

ARG BAZELISK_VERSION=1.30.0
RUN curl -fsSL \
    "https://github.com/bazelbuild/bazelisk/releases/download/v${BAZELISK_VERSION}/bazelisk-linux-amd64" \
    -o /usr/local/bin/bazel \
    && chmod +x /usr/local/bin/bazel

WORKDIR /src
COPY . .

RUN source /opt/rh/gcc-toolset-14/enable \
    && bazel build \
        --repo_env=CC=/opt/rh/gcc-toolset-14/root/usr/bin/gcc \
        --repo_env=CXX=/opt/rh/gcc-toolset-14/root/usr/bin/g++ \
        --repo_env=BAZEL_COMPILER=gcc \
        --action_env=CC=/opt/rh/gcc-toolset-14/root/usr/bin/gcc \
        --action_env=CXX=/opt/rh/gcc-toolset-14/root/usr/bin/g++ \
        --action_env=BAZEL_COMPILER=gcc \
        --config=linux \
        //:resolve_codecs_kit_dvcp_bundle_linux_x86_64

FROM docker.io/library/rockylinux:9

COPY --from=build \
    /src/bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz /bazel-bin/resolve_codecs_kit-linux-x86_64.tar.gz

CMD ["true"]