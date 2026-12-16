# Changelog

[Unreleased](https://github.com/michalkielan/resolve-codecs-kit/compare/v0.3.1...HEAD)
--------------------------------------------------------------------------------------

### Added
- H.264, H.265 AMF hardware encoders for Linux (AMD GPUs).

0.3.1 - 2026-12-15
------------------

### Added
- Show plugin name and version in codec settings.
- Support custom container formats.

### Changed
- Update x265 4.1->4.3.
- Update libva 2.22.0->2.24.1.
- Update libdrm 2.4.124->2.4.134.
- Update nv-codec-headers n13.0.19.0->n13.1.15.0.
- Update rules_python 2.5.1->2.5.2.

0.3.0 - 2026-12-13
------------------

### Added
- Run unit tests in CI.
- Windows builder dockerfile.

### Changed
- Update ffmpeg 9.0.2->9.1.
- Update fdk-aac 2.0.3->3.0.0.

0.2.1 - 2026-12-10
------------------
### Added
- Publish release files automatically.

0.2.0 - 2026-12-10
------------------

### Added
- Log ffmpeg build configuration and cpu flags.
- Support GPL-compatible builds.
- Video encoder unit test
- Dockerfiles for building.
- Cirrus CLI for macos building.

### Changed
- Migrate pkg-config->pkgconf
- Bump bazel to 9.3.3.

### Fixed
- Audio encoder unit test
- Opus lib output directory build failure.

0.1.0 - 2026-11-02
------------------

### Added
- Support Windows x86_64, Linux x86_64, Macos arm.
- Software codecs AAC, AAC FDK, Opus, X264, X265.
- Hardware video codecs Audio/VideoToolbox, NENC.
