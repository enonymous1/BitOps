# Changelog

All notable changes to BitOps are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Changed

- GitHub Actions bumped to their Node 24 majors (checkout v7,
  upload-artifact v7, download-artifact v8,
  softprops/action-gh-release v3). Dependabot added: one grouped
  monthly PR for Actions — the only ecosystem that applies, since
  the program has zero dependencies. CI gained read-only
  permissions and concurrency cancellation; the release step now
  fails if no files match instead of publishing an empty release.
  Version bumped to 1.1.1 for the next tag.

### Added

- `screenshots/session.png`: a real terminal capture after a left
  shift (README hero), with capture notes in
  `screenshots/README.md`.
- `docs/workflows.md` explaining the CI, Release, and Dependabot
  automation — triggers, permissions, and reasoning — with an
  actions-used table (vendor, link, typical usage). To be updated
  in the same commit as any workflow change.

## [1.1.0] - 2026-10-31

### Added

- Interactive session extracted into a `bitops_app` library with injected
  input/output streams, so the menu is testable without a terminal.
- Scripted session tests (`tests/test_app.cpp`): operation flows, invalid
  and out-of-range input, trailing junk, and EOF.
- `--help` / `-h` support; unknown arguments now fail with exit status 2.
- AddressSanitizer + UndefinedBehaviorSanitizer job in CI (Linux).
- Install rule for the executable (`cmake --install build`).
- Tag-triggered release workflow (`.github/workflows/release.yml`):
  pushing a `vX.Y.Z` tag checks it against `CMakeLists.txt`, runs the
  tests, builds on Ubuntu/Windows/macOS, and creates a GitHub Release
  with one zip per platform plus `SHA256SUMS.txt`; `-` suffix tags are
  pre-releases.
- This changelog and `REVIEW.md`.

### Changed

- Input parsing is now strict line-based parsing with `std::from_chars`:
  trailing junk such as `1abc` is rejected instead of silently being read
  as `1`, and a leading `+` or surrounding spaces are accepted.
- Out-of-range bit indices now throw `std::out_of_range` from the library
  instead of invoking undefined behaviour.
- CMake warnings and the C++17 requirement are per-target instead of
  global, so they cannot leak into a consuming project.
- Binary rendering width is derived from `std::numeric_limits<std::uint32_t>::digits`
  instead of a literal 32.
- Library and session code documented with Doxygen-style comments that
  explain why, not just what.
- README rewritten with Description, Prerequisites, Installation, Local
  Development, and Deployment sections.

## [1.0.0] - 2026-10-26

### Added

- First release. Merged the unmerged `bitops-review` branch (looped menu,
  exit option, range-checked input, CMake build, committed binary removed).
- Bit operations split into a testable `bitops_core` library using
  `std::uint32_t`; C++17 / CMake 3.16; EOF-safe input (Ctrl-D exits 0).
- Dependency-free CTest suite for the library.
- GitHub Actions CI on Ubuntu, Windows, and macOS; MIT LICENSE;
  `.clang-format`; landing-page README with a real terminal sample session.
