# Staff review: BitOps v1.0.0 → v1.1.0

A staff-level review of BitOps as released in v1.0.0, and the changes made
in response in v1.1.0. This document records what was found, what was
fixed, and what was deliberately left alone — so a future reader does not
have to re-derive any of it.

## Baseline

Reviewed code: the v1.0.0 tree at commit `f06f4db` ("Rewrite README as a
landing page with a real sample session"), verified live on GitHub on
2026-10-31: `main` at `f06f4db`, the drafted description and all 12 topics
applied, MIT license detected, and release `v1.0.0` ("First release")
created. The workspace copy matched the live tip exactly, so this review
is of the shipped code, not a stale draft.

## Verdict

v1.0.0 was a solid modernization of a 2021 classroom program: pure
functions, an exact-width integer type, EOF-safe input, dependency-free
tests, and a three-OS CI matrix. It had no security exposure (no network,
no file I/O, no `system()` calls, no manual memory management) and no
performance problem worth naming — the program does one operation per
keystroke.

It had one genuine correctness bug, one input-handling bug, and a set of
maintainability issues that would have compounded on the next change.
All of the high-severity items are fixed in v1.1.0. Nothing in this
review required a redesign: the library/app split that v1.0.0 started
was the right shape, it just stopped one layer short.

## What was already good

- **Pure library functions.** `turnOn` / `turnOff` / `toggle` /
  `negateBits` / shifts take a value and return a value, with no global
  state. This is why v1.0.0 could be unit-tested at all.
- **`std::uint32_t` instead of `unsigned int`.** "32-bit" is a guarantee
  of the type, not an assumption about the platform (`unsigned int` is
  only guaranteed to be at least 16 bits).
- **EOF handling.** v1.0.0 already fixed the original program's
  infinite loop on Ctrl-D. The session exits cleanly with status 0.
- **No dependencies.** The test suite needs nothing but a compiler and
  CTest, which is the right call for a demo of this size — a test
  framework would cost more than it buys.
- **CI matrix.** Ubuntu, Windows, and macOS on every push to `main` and
  every pull request, with `fail-fast: false` so one OS failure does not
  hide the others.

## Findings

Severity: H = fix now, M = fix in this release or the next, L = note and
move on. "Fixed in" means the v1.1.0 tree in this package.

### H1 — Library precondition unenforced: out-of-range bit index is undefined behaviour

**Where:** `bit_ops.cpp`, `turnOn` / `turnOff` / `toggle` in v1.0.0.
The header said callers "must" pass a valid index, and the menu did —
but a library contract that is only enforced by one caller is not
enforced. Shifting a 32-bit value by 32, or by a negative amount, is
undefined behaviour, not a runtime error you can catch later.

**Evidence (verified, not assumed):** compiled v1.0.0 with
`-fsanitize=address,undefined` and called `turnOn(0, 32)`:

```
bit_ops.cpp:8:38: runtime error: shift exponent 32 is too large for 32-bit type 'unsigned int'
```

**Fix (v1.1.0):** all three indexed operations validate the index and
throw `std::out_of_range` on violation. Throwing, rather than clamping
or wrapping, is deliberate: silently "fixing" a bad index hides a caller
bug, and a bit index has no sensible fallback. Tests cover both sides
of the range for all three operations, and a sanitizer job now runs in
CI so this class of bug is caught before release, not after.

### H2 — Input parsing silently accepted trailing junk

**Where:** `readInt` in v1.0.0's `main.cpp`. It read with `operator>>`
and then discarded the rest of the line, so `1abc` was accepted as menu
choice 1 — and the user's next line, meant as a menu choice, was then
consumed as the bit index.

**Evidence (verified on the v1.0.0 binary):** feeding `1abc` then `7`
printed `Turned on bit 7!` instead of exiting. The `7` never reached
the menu.

**Fix (v1.1.0):** parsing is now strict and line-based. `readInt`
reads a whole line, trims spaces/tabs, strips a single leading `+`
(`std::from_chars` does not accept one), and requires `from_chars` to
consume the entire line. Trailing junk, empty lines, and out-of-range
numbers each produce their own error and a re-prompt. The `1abc` case
is now a scripted test, not a manual check.

### H3 — The interactive session was untestable

**Where:** v1.0.0's `main.cpp`. The menu loop, input parsing, and
rendering lived in `main()`, with `std::cin` / `std::cout` hardwired
in — and `readInt` took an input stream but wrote prompts and errors
to `std::cout` regardless. The library had tests; the thing users
actually touch had none, so H2 could only be found by hand.

**Fix (v1.1.0):** the session moved to `bitops_app` (`app.hpp` /
`app.cpp`) as `runApp(std::istream&, std::ostream&, initialValue)`.
`main.cpp` is now argument handling only. `tests/test_app.cpp` drives
whole sessions through string streams: operation flows, invalid and
out-of-range input, trailing junk, a leading `+`, EOF on an empty
stream, and EOF in the middle of a bit prompt.

### H4 — Menu duplication: one operation, three copies

**Where:** v1.0.0's `main.cpp` switch. Cases 1–3 were near-identical
blocks differing only in the function applied and the verb, each with
its own copy of the bit prompt, the EOF check, and the result message.
Adding an operation meant editing the menu text, the switch, and the
input range — three places that can drift (an Open/Closed violation in
miniature).

**Fix (v1.1.0):** the bit prompt is a single `promptBitIndex` helper,
and cases 1–3 share one lambda that takes the operation function and
the verb. The switch stays: at seven operations, replacing it with a
data table (id, label, needs-bit flag, function) would be more
machinery than the duplication it removes. The threshold for that
refactor is documented in the README (about eight operations).

### M1 — CMake settings were global, not per-target

**Where:** v1.0.0's `CMakeLists.txt` used `add_compile_options` and a
global `CMAKE_CXX_STANDARD`. Both leak into any project that consumes
this one via `add_subdirectory`, and neither says which target actually
needs C++17.

**Fix (v1.1.0):** warnings are applied per target through a
`bitops_enable_warnings` function, and the standard is declared with
`target_compile_features(bitops_core PUBLIC cxx_std_17)` — PUBLIC
because the header itself uses inline constexpr variables, so any
consumer of the header needs C++17 too. An install rule for the
executable (`cmake --install build`) was added at the same time.

### M2 — Test harness reported failures without values

**Where:** v1.0.0's `tests/test_bit_ops.cpp`. `CHECK` printed only the
failing expression, so a failure told the next reader nothing about
what the code actually produced. There were also no tests for invalid
indices or for the session at all (see H3).

**Fix (v1.1.0):** `CHECK_EQ` prints actual vs expected for numbers and
strings, invalid-index throws are covered, and the width assertion
derives from `kBitWidth` rather than a second literal 32.

### M3 — `.clang-format` existed but nothing enforced it

**Where:** v1.0.0 shipped a formatting config with no CI check and no
local `clang-format` available to verify against. An unenforced style
config rots: the code drifts from it, and the next person to run the
formatter gets a diff across the whole tree.

**Not fixed in v1.1.0, deliberately.** The available `clang-format`
versions differ across machines, and pinning one in CI without being
able to verify the exact formatting locally would trade a soft problem
for a flaky gate. The config stays as an editor aid, the README says
so, and the follow-up is: add a CI format check pinned to one
`clang-format` version (e.g. via a container or a versioned action)
and run it once to confirm a clean tree before enforcing it.

### M4 — Unknown command-line arguments were silently ignored

**Where:** v1.0.0's `main()` took no arguments and ignored all of
them. A typo'd flag produced a mysteriously normal run.

**Fix (v1.1.0):** `main` accepts `--help` / `-h` (prints usage, exit
0) and rejects anything else with usage on stderr and exit status 2.
Verified: `--bogus` exits 2.

### M5 — Magic numbers: the literal 32, the shift amount, the menu range

**Where:** v1.0.0's `toBitString` (loop from 31, `reserve(32)`), the
menu range `1, 7`, and the implicit shift-by-one.

**Partially fixed (v1.1.0):** the rendering width is now
`std::numeric_limits<std::uint32_t>::digits` (`kBitWidth`), and
`kMaxBitIndex` derives from it, so the type and the rendering cannot
drift apart. The shift amount (one) and the starting value (2021)
remain literals, but they are now documented as deliberate choices in
the header: the shift matches the original menu, which offered no
amount, and 2021 preserves the original program's first screen. A
constant is only a smell when its reason is invisible.

### M6 — Comments restated what the code did, not why

**Where:** most of v1.0.0's header and `main.cpp`. "Turn on the
specified bit" adds nothing to `turnOn`; the questions a maintainer
actually has are why the type is `uint32_t`, why invalid indices
throw, why parsing is strict, and why the session takes streams.

**Fix (v1.1.0):** Doxygen-style (`///`) comments on the public API
and on the non-obvious internals, each answering why: the 2021 default
(preserves the original first screen), the throw (no sensible
fallback for a bad index), strict parsing (the `1abc` bug), stream
injection (testability), and the switch-vs-table threshold. Comments
that merely restate a line were deleted, not rewritten.

### L1 — Hand-rolled binary rendering vs `std::bitset`

`toBitString` could be one line with `std::bitset<32>(value).to_string()`.
Kept as an explicit shift-and-mask loop, and documented as such: this
is a bit-manipulation demo, and the loop is the thing being taught.
Replacing it with `bitset` would make the library shorter and the demo
emptier.

### L2 — No sanitizer or Debug coverage in CI

v1.0.0's CI ran Release builds only, which is exactly how H1 survived:
the UB was invisible without sanitizers.

**Fix (v1.1.0):** a Linux-only ASan + UBSan job (Debug, both test
binaries) was added. It is Linux-only because that is where the
sanitizers are cheapest to run; the three-OS Release matrix still
covers portability.

### L3 — README described the project, but not how to work on it

v1.0.0's README had Features, Build, Run, Sample session, Tests, and
Non-goals, but no distinct Prerequisites, Installation, Local
Development, or Deployment sections, and no statement that deployment
does not apply.

**Fix (v1.1.0):** README rewritten with exactly those sections (see
below). The Deployment section says, explicitly, that there is nothing
to deploy and that releases are source-only — "no deployment" stated
is better than deployment left ambiguous, because the next maintainer
will otherwise invent a deploy step.

## What was deliberately not changed

- **No new operations, no shift amount, no CLI mode.** Adding a
  shift-by-N option or a non-interactive mode would be scope creep on
  a demo whose value is its smallness. The README's Non-goals (now
  folded into Description) still hold.
- **No test framework.** Catch2 / GoogleTest would add a dependency,
  a fetch step, and CI complexity to a suite of two binaries. The
  hand-rolled harness is honest at this size; revisit if the suite
  grows past a few hundred assertions or needs fixtures and mocks.
- **No `std::bitset` rendering.** See L1.
- **No data-table menu dispatch.** See H4 — documented threshold,
  not implemented.
- **No release-artifact workflow.** CI does not publish binaries.
  Attaching Linux/Windows/macOS binaries to releases is a reasonable
  next step, but it is a distribution decision (signing, naming,
  retention), not a code fix, and it belongs in its own change.

## Visual asset strategy

No screenshots, diagrams, or GIFs are included in v1.1.0, and none
were faked: a terminal capture must be a real run, or it teaches the
reader to distrust the README. What should be captured, and exactly
where each asset goes in the rewritten README:

1. **Hero terminal screenshot — `docs/assets/menu.png`**
   Depicts: a real terminal window showing the first menu screen —
   the banner, `Current bitField = 2021`, the 32-bit string, options
   1–7, and the operation prompt, with typed input visible.
   Placement: immediately after the badge lines at the top of the
   README, before `## Description`. This is the first thing a visitor
   sees and the fastest proof the program runs.
   Capture: run the built binary in a terminal, take a window
   screenshot, crop to the terminal, check that no personal paths,
   usernames, or unrelated tabs are visible. Alt text:
   "BitOps menu showing bitField 2021 and its binary representation".

2. **Architecture diagram — `docs/assets/architecture.svg`**
   Depicts: three boxes — `main` (argument handling only) →
   `bitops_app` (`runApp`, injected streams) → `bitops_core` (pure
   bit operations) — with test arrows below: `test_bit_ops` →
   `bitops_core`, `test_app` → `bitops_app`, and a CI box noting the
   three-OS matrix plus the sanitizer job. Labels must be single-line
   (multi-line labels have broken GitHub rendering in other projects).
   Placement: in `## Local Development`, directly after the
   `### Project layout` bullet list and before
   `### Adding an operation`. It earns its place there because that
   is where a contributor decides where new code goes.
   Format: SVG exported from a drawing tool (draw.io, Excalidraw),
   committed as a file — not an inline Mermaid block — so it renders
   identically everywhere and can be edited without touching prose.

3. **Animated demo GIF — `docs/assets/demo.gif`**
   Depicts: a 15–25 second terminal recording — turn on bit 1
   (2021 → 2023), toggle bit 2, negate, then exit — at a readable
   speed, looping, under ~5 MB.
   Placement: in `## Sample session`, directly above the existing
   text transcript. The transcript stays underneath it for
   accessibility (screen readers, copy-paste, search) — the GIF
   shows motion, the text remains the reference.
   Capture: record a real session (e.g. terminalizer, asciinema
   exported to GIF, or ScreenToGif), trim dead time at the prompts,
   and verify the values in the recording match the transcript
   (2021 → 2023) before committing.

4. **(Optional, low value) Test-run screenshot — `docs/assets/tests.png`**
   Depicts: a terminal showing `ctest` output with `100% tests passed`
   for both test binaries.
   Placement: in `## Local Development`, after the `ctest` code block
   in `### Running the tests`. Only add this if the three assets
   above exist — a passing-test screenshot on its own reads as
   filler, and the CI badge already makes the same claim.

Do not add placeholder image links before these files exist: a broken
image in a showcase README is worse than no image. When an asset is
captured, add it with a Markdown image line at the placement above
(e.g. `![BitOps menu](docs/assets/menu.png)`), not as a link to an
external host.

## README section mapping

The rewritten README now has, in order: badges, Description,
Prerequisites, Installation, Local Development (Running, Tests,
Sanitizer build, Formatting, Project layout, Adding an operation),
Deployment, Sample session, License. The previous Features list is
folded into Description, and the previous "What changed from the
original" details live in `CHANGELOG.md` and here, not in the README —
a README should describe the current project, not its autobiography.

## Addendum 2026-10-31: tag-triggered release workflow

The "Deliberately not changed" item above — no release-artifact
workflow — is superseded by `.github/workflows/release.yml`, added
after v1.1.0's code changes but before v1.1.0 was tagged, so it ships
in v1.1.0 with no version bump. It follows the console-blackjack
pattern: tags `v*.*.*` run the tests first (tag pushes do not trigger
CI), build and test on Ubuntu/Windows/macOS, stage each binary plus
the LICENSE, zip one per platform on the release job, and attach the
zips plus `SHA256SUMS.txt` via `softprops/action-gh-release@v2` with
generated notes; `-` suffix tags are pre-releases. A tag-vs-`CMakeLists.txt`
version check fails the workflow early on a mismatch, and the README
Deployment section now documents the tag-after-push ordering, the
asset names, checksum verification, and the unsigned-binary
SmartScreen/Gatekeeper note. The first Release run itself is unrun
until `main` is pushed and `v1.1.0` is tagged — that run, not this
review, is the gate for the workflow.

## Verification for v1.1.0

From a fresh extraction of the delivered zip (see delivery notes):
clean Release build with zero warnings, `ctest` 2/2 passed, ASan+UBSan
build with `ctest` 2/2 passed, PTY transcript byte-identical to the
README sample session, `--help` exits 0, `--bogus` exits 2, EOF exits 0.
CI's new sanitizer job could not be run here (it needs GitHub Actions);
it is the first thing to check after pushing.
