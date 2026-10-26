# BitOps

[![CI](https://github.com/enonymous1/BitOps/actions/workflows/ci.yml/badge.svg)](https://github.com/enonymous1/BitOps/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](CMakeLists.txt)

A small console demo that makes bit manipulation visible: pick an operation, watch the 32-bit value and its binary representation change.

It started as a 2021 classroom program and was brought up to current standards in 2026: the operations now live in a testable library, the menu loops until you exit (or stdin closes), and every build is checked by CI on Linux, Windows, and macOS.

## Features

- Turn on, turn off, and toggle a single bit (index 0–31)
- Negate the whole 32-bit value
- Shift left and right by one
- Live display of the decimal value and its 32-bit binary form after every operation
- Range-checked input: bad numbers and out-of-range choices are rejected and re-prompted, and Ctrl-D / closed stdin exits cleanly instead of looping forever

## Build

Requires a C++17 compiler and CMake 3.16 or newer.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Or, without CMake:

```bash
g++ -std=c++17 -Wall -Wextra bit_ops.cpp main.cpp -o bit_manipulation
```

## Run

```bash
./build/bit_manipulation
```

## Sample session

A real terminal capture. Starting from 2021, turning on bit 1 gives 2023:

```
------------------------Bit Manipulation------------------------
	Current bitField = 2021
	Bits: 00000000000000000000011111100101

	1) Turn on a bit
	2) Turn off a bit
	3) Toggle a bit
	4) Negate bitField
	5) Left shift bitField
	6) Right shift bitField
	7) Exit

	Enter the number of the operation you'd like to perform: 1

	Choose a bit index (0-31): 1
	Turned on bit 1!

	bitField == 2023
	Bits:	00000000000000000000011111100111

------------------------Bit Manipulation------------------------
	Current bitField = 2023
	Bits: 00000000000000000000011111100111

	1) Turn on a bit
	2) Turn off a bit
	3) Toggle a bit
	4) Negate bitField
	5) Left shift bitField
	6) Right shift bitField
	7) Exit

	Enter the number of the operation you'd like to perform: 7

Exiting BitOps.
```

## Tests

The bit operations are a standalone library (`bit_ops.hpp` / `bit_ops.cpp`), so they are tested without the interactive menu. The test binary is dependency-free and runs under CTest:

```bash
ctest --test-dir build --output-on-failure
```

It covers set/clear/toggle, negation, shifts (including bits shifted out), and the 32-character binary rendering.

## Non-goals

- Not a general-purpose bit-manipulation library: it works on one 32-bit value, shifts by one, and has no command-line interface or file I/O.
- Not a tutorial on bitwise math: the menu shows *what* each operation does to the bits, it doesn't explain *why* you'd use it.

<details>
<summary>Project layout</summary>

- `bit_ops.hpp` / `bit_ops.cpp` — the testable library (`bitops` namespace, `std::uint32_t` throughout)
- `main.cpp` — the interactive menu and EOF-safe input handling
- `tests/test_bit_ops.cpp` — dependency-free tests, run by CTest
- `CMakeLists.txt` — C++17 build with `-Wall -Wextra -Wpedantic` (or `/W4` on MSVC)
- `.github/workflows/ci.yml` — build + test on Ubuntu, Windows, and macOS
- `.clang-format` — formatting config (4-space indent, Allman braces)

</details>

<details>
<summary>What changed from the original</summary>

- Merged the unmerged `bitops-review` branch (looped menu, exit option, range validation, CMake build, binary removed from the tree), then:
- Split the operations out of the menu into a `bitops_core` library so they can be tested
- Moved from `unsigned int` to `std::uint32_t`, so "32-bit" is a guarantee, not an assumption
- Fixed the input loop hanging forever on EOF (Ctrl-D now exits with status 0)
- Bumped the build from C++14 / CMake 3.10 to C++17 / CMake 3.16, with warnings on
- Removed the tracked VS Code task (it hardcoded `/usr/bin/g++`) and the committed binary
- Added CI, an MIT LICENSE, and this README

</details>

## License

MIT — see [LICENSE](LICENSE).
