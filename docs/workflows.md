# Workflows

What automation runs on this repo, when, and why. Update this file
in the same commit as any workflow change, so it never describes a
setup that no longer exists.

## At a glance

| Automation | File | When it runs | What it does |
| --- | --- | --- | --- |
| CI | `.github/workflows/ci.yml` | Push to `main`, and every pull request | Build and CTest on Ubuntu, Windows, and macOS, plus an ASan/UBSan job on Ubuntu |
| Release | `.github/workflows/release.yml` | Push of a `v*.*.*` tag | Verify the tag matches the CMake version, test, build per platform, and create a GitHub Release with zips and checksums |
| Dependabot | `.github/dependabot.yml` | Monthly (version updates); security updates as needed | One grouped PR for GitHub Actions bumps — the only ecosystem that applies, since the program has zero dependencies |

## CI

- **Trigger:** pushes to `main` and all pull requests. Tag pushes do
  not run CI — the release workflow runs the test suite itself.
- **Build matrix:** Ubuntu, Windows, and macOS with their current
  toolchains, Release configuration, tested with CTest. The matrix
  does not fail fast, so one platform's failure does not hide the
  others.
- **Sanitizers job:** a Debug build on Ubuntu with
  `-fsanitize=address,undefined`, running the same CTest suite.
  This is the job that would have caught the v1.0.0 shift-by-32
  undefined behaviour (see `REVIEW.md`, finding H1) before it
  reached a release.
- **Permissions:** `contents: read` only. CI never writes to the repo.
- **Concurrency:** one run per ref; a newer push cancels the older
  run instead of queueing behind it.
- **Why:** every change that lands on `main`, and every Dependabot
  PR, is proven to build and pass the tests on all three operating
  systems, under sanitizers, before it counts. Formatting follows
  `.clang-format` but is not enforced in CI yet, because available
  `clang-format` versions differ across machines.

## Release

- **Trigger:** pushing a tag matching `v*.*.*` (for example
  `v1.1.1`, or `v1.1.1-rc.1` for a prerelease), after pushing
  `main` so the workflow file is in the tagged commit. Branch
  pushes never release anything.
- **Jobs, in order:**
  1. `test` — first checks the tag matches `VERSION` in
     `CMakeLists.txt` (a `-` suffix is allowed for prereleases), so
     a mistyped tag fails before anything is built; then builds and
     runs CTest. Tag pushes skip CI, so this job is the gate.
  2. `build` — one job per platform (`linux-x64`, `windows-x64`,
     `macos-arm64`), each building, testing, and staging the binary
     plus `LICENSE`, uploaded as an artifact. The matrix does not
     fail fast.
  3. `release` — downloads the artifacts, zips each platform with
     the binary and LICENSE at the zip root, writes `SHA256SUMS.txt`,
     and creates the GitHub Release with generated notes. Tags
     containing `-` are marked prereleases. If no files match, the
     step fails instead of publishing an empty release.
- **Permissions:** read-only until the final job, which alone gets
  `contents: write` to create the release.
- **Versioning:** the tag, the CMake `VERSION`, and the CHANGELOG
  heading move together; the check-tag step enforces the first two.
- **Why:** releases are deliberate, tag-driven events with binaries
  a reader can run without a toolchain, checksums to verify them,
  and a prerelease tag as the safe way to prove workflow changes
  before a real release.

## Dependabot

- **Schedule:** monthly version updates for the `github-actions`
  ecosystem. Security updates are separate and are not held to this
  schedule.
- **Grouping:** all actions are one group, so a month of bumps
  arrives as at most one PR. Grouping is also correctness:
  upload-artifact and download-artifact must move together
  (artifact format contract).
- **Why only one ecosystem:** the program and its tests have zero
  dependencies — no package manager manifests exist for Dependabot
  to watch. The actions are the entire supply chain.
- **Why monthly:** the actions move slowly. One grouped PR a month
  at most keeps them current. Nothing auto-merges; a human merges
  after CI passes.

## Actions used

Every third-party action these workflows depend on, who makes it,
where to find it, and what it is for. Versions are the majors
pinned in the workflow files; Dependabot proposes bumps.

| Action | Vendor | Where to find it | Typical usage | Used here for |
| --- | --- | --- | --- | --- |
| `actions/checkout@v7` | GitHub (`actions` org) | [github.com/actions/checkout](https://github.com/actions/checkout) | First step of almost every workflow: clones the repo onto the runner at the commit that triggered the run | Checking out the code in CI and in every release job |
| `actions/upload-artifact@v7` | GitHub (`actions` org) | [github.com/actions/upload-artifact](https://github.com/actions/upload-artifact) | Saves files from a job so later jobs (or a human, from the run page) can download them; artifacts are run-scoped and expire | Passing each platform's staged binary from the build jobs to the release job |
| `actions/download-artifact@v8` | GitHub (`actions` org) | [github.com/actions/download-artifact](https://github.com/actions/download-artifact) | The counterpart to upload-artifact: fetches artifacts saved earlier in the same run, optionally by name pattern | Collecting all platform builds in the release job for zipping |
| `softprops/action-gh-release@v3` | Community (`softprops`), not GitHub | [github.com/softprops/action-gh-release](https://github.com/softprops/action-gh-release) | Creates or updates a GitHub Release for a tag and attaches files to it; the common alternative is the `gh release create` CLI | Creating the release with generated notes, platform zips, and `SHA256SUMS.txt` attached |

Notes:

- Three of the four are GitHub's own standard building blocks;
  `softprops/action-gh-release` is the one community dependency,
  chosen because it creates the release and uploads assets in a
  single step.
- There is no setup action: CMake and the compilers are preinstalled
  on the GitHub-hosted runners.
- Each action's own README is the reference for its inputs; the
  GitHub Marketplace listing for each is linked from its repo.

## Deliberately not automated

- **No auto-merge** of Dependabot PRs, grouped or otherwise.
- **No scheduled CI** — nothing here rots on a clock; pushes, PRs,
  and tags cover every change.
- **No Pages/site deploy** — there is no website in this repo; the
  README and its screenshot are the documentation.
