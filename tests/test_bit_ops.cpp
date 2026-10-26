// Dependency-free tests for the bitops library, run by CTest.
// Each CHECK prints a failure and counts it; main returns 1 if any fail.

#include "bit_ops.hpp"

#include <iostream>
#include <string>

namespace
{

int failures = 0;

void check(bool condition, const char* expression, int line)
{
    if (!condition)
    {
        std::cout << "FAIL line " << line << ": " << expression << "\n";
        ++failures;
    }
}

} // namespace

#define CHECK(expr) check((expr), #expr, __LINE__)

int main()
{
    using namespace bitops;

    // turnOn: 2021 already has bit 0 set; bit 1 is clear, setting it gives 2023.
    CHECK(turnOn(2021, 0) == 2021);
    CHECK(turnOn(2021, 1) == 2023);
    CHECK(turnOn(0, 31) == 0x80000000u);

    // turnOff
    CHECK(turnOff(2021, 0) == 2020);
    CHECK(turnOff(2021, 1) == 2021);
    CHECK(turnOff(0xFFFFFFFFu, 31) == 0x7FFFFFFFu);

    // toggle is its own inverse
    CHECK(toggle(2021, 1) == 2023);
    CHECK(toggle(2023, 1) == 2021);
    CHECK(toggle(0, 31) == 0x80000000u);

    // negate
    CHECK(negateBits(0) == 0xFFFFFFFFu);
    CHECK(negateBits(0xFFFFFFFFu) == 0);
    CHECK(negateBits(2021) == ~std::uint32_t{2021});

    // shifts, including bits shifted out
    CHECK(leftShift(1) == 2);
    CHECK(leftShift(2021) == 4042);
    CHECK(leftShift(0x80000000u) == 0);
    CHECK(rightShift(2) == 1);
    CHECK(rightShift(2021) == 1010);
    CHECK(rightShift(1) == 0);

    // binary rendering: 2021 = bits 10, 9, 8, 7, 6, 5, 2, 0
    CHECK(toBitString(2021) == "00000000000000000000011111100101");
    CHECK(toBitString(0) == std::string(32, '0'));
    CHECK(toBitString(0xFFFFFFFFu) == std::string(32, '1'));
    CHECK(toBitString(1).size() == 32);
    CHECK(toBitString(1) == "00000000000000000000000000000001");

    if (failures == 0)
    {
        std::cout << "All bitops tests passed.\n";
        return 0;
    }
    std::cout << failures << " test(s) failed.\n";
    return 1;
}
