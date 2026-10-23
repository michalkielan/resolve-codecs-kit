#!/usr/bin/env bash
set -eu

version=$(git describe --tags --always --dirty)

printf 'STABLE_GIT_VERSION %s\n' "$version"
