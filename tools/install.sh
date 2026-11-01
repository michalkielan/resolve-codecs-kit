#!/usr/bin/env sh
set -e

REPO_USER="michalkielan"
REPO_NAME="resolve-codecs-kit"
BRANCH="master"
WORKDIR="${TMPDIR:-/tmp}/resolve_plugin_build"

echo "== Detecting platform =="
OS="$(uname -s)"

case "$OS" in
Linux*)
    PLATFORM="linux-amd64"
    INSTALL_DIR="/opt/resolve/IOPlugins"
    ;;
Darwin*)
    PLATFORM="darwin-amd64"
    INSTALL_DIR="/Library/Application Support/Blackmagic Design/DaVinci Resolve/IOPlugins"
    ;;
MINGW* | MSYS* | CYGWIN* | Windows_NT)
    PLATFORM="windows-amd64"
    INSTALL_DIR="$PROGRAMDATA/Blackmagic Design/DaVinci Resolve/IOPlugins"
    ;;
*)
    echo "Unsupported OS: $OS"
    exit 1
    ;;
esac

echo "Platform: $PLATFORM"
mkdir -p "$WORKDIR"
cd "$WORKDIR"

# -----------------------------
# Download Bazelisk
# -----------------------------
echo "== Downloading Bazelisk =="
BAZELISK="bazelisk"
if [ "$PLATFORM" = "windows-amd64" ]; then
    BAZELISK="bazelisk.exe"
fi

curl -L -o "$BAZELISK" \
    "https://github.com/bazelbuild/bazelisk/releases/latest/download/bazelisk-$PLATFORM"
chmod +x "$BAZELISK"

# -----------------------------
# Download repo snapshot
# -----------------------------
echo "== Downloading repo snapshot =="
REPO_TAR="$WORKDIR/repo.tar.gz"
curl -L -o "$REPO_TAR" \
    "https://github.com/$REPO_USER/$REPO_NAME/archive/refs/heads/$BRANCH.tar.gz"

mkdir repo
tar -xzf "$REPO_TAR" -C repo --strip-components=1
cd repo

# Build plugin
echo "== Building plugin =="
../"$BAZELISK" build //:resolve_codecs_kit_dvcp_bundle

# Locate artifact
ARTIFACT=$(ls bazel-bin/*.tar.gz 2>/dev/null || true)
if [ -z "$ARTIFACT" ]; then
    ARTIFACT=$(ls bazel-bin/*.zip 2>/dev/null || true)
fi

if [ -z "$ARTIFACT" ]; then
    echo "Error: Could not find build artifact"
    exit 1
fi
echo "Artifact: $ARTIFACT"

# Install
echo "== Installing to $INSTALL_DIR =="
mkdir -p "$INSTALL_DIR"

case "$ARTIFACT" in
*.tar.gz)
    tar -xzf "$ARTIFACT" -C "$INSTALL_DIR"
    ;;
*.zip)
    # Requires PowerShell or unzip in PATH
    if command -v powershell >/dev/null 2>&1; then
        powershell -Command "Expand-Archive -LiteralPath '$ARTIFACT' -DestinationPath '$INSTALL_DIR'"
    else
        unzip "$ARTIFACT" -d "$INSTALL_DIR"
    fi
    ;;
esac

echo "== Done =="
echo "Installed to: $INSTALL_DIR"
