# Bit Manipulation in C++

This is a simple console application that demonstrates bit-level operations using an unsigned integer.

## Features

- Turn on a specific bit
- Turn off a specific bit
- Toggle a bit
- Negate the entire bitfield
- Shift left
- Shift right
- Display the current bitfield and its binary representation

## Build

### Using CMake

```bash
mkdir -p build
cd build
cmake ..
cmake --build .
```

### Using g++ directly

```bash
g++ -std=c++14 bit_manipulation.cpp -o bit_manipulation
```

## Run

```bash
./bit_manipulation
```

## Usage

The program presents a menu that allows the user to perform bit operations on a 32-bit value.
After each operation, the current value and its binary representation are shown.

## Notes

- Input is validated for both menu selection and bit index.
- The bit index range is restricted to `0-31`.
- `system("pause")` has been removed for portability.
- A simple `CMakeLists.txt` is included for easier builds.
