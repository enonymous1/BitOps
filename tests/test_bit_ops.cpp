// Dependency-free tests for the bitops library, run by CTest.
// Each check prints a failure and counts it; main returns 1 if any fail.
// CHECK_EQ prints actual vs expected, because a bare "X == Y failed" tells
// the next reader nothing about what the code actually produced.

#include "bit_ops.hpp"

#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{

int failures = 0;

void checkEqual(std::uint32_t actual, std::uint32_t expected, const char* expression, int line)
{
    if (actual != expected)
    {
        std::cout << "FAIL line " << line << ": " << expression << " (actual " << actual << ", expected "
                  << expected << ")\n";
        ++failures;
    }
}

void checkEqual(const std::string& actual, const std::string& expected, const char* expression, int line)
{
    if (actual != expected)
    {
        std::cout << "FAIL line " << line << ": " << expression << " (actual '" << actual
                  << "', expected '" << expected << "')\n";
        ++failures;
    }
}

// The indexed operations must fail loudly on a bad index, not invoke
// undefined behaviour (see REVIEW.md, finding H1). This helper asserts the
// throw; a missing throw is a failure, and a different exception is too.
template <typename Function>
void checkThrowsOutOfRange(Function function, std::uint32_t value, int bit, const char* expression,
                           int line)
{
    try
    {
        (void)function(value, bit);
    }
    catch (const std::out_of_range&)
    {
        return;
    }
    catch (...)
    {
        std::cout << "FAIL line " << line << ": " << expression << " (threw the wrong exception)\n";
        ++failures;
        return;
    }
    std::cout << "FAIL line " << line << ": " << expression << " (did not throw)\n";
    ++failures;
}

} // namespace

#define CHECK_EQ(actual, expected) checkEqual((actual), (expected), #actual " == " #expected, __LINE__)

int main()
{
    using namespace bitops;

    // The width is a property of the type, not a literal scattered through
    // the code: if it ever changes, the rendering test changes with it.
    CHECK_EQ(static_cast<std::uint32_t>(kBitWidth), 32u);
    CHECK_EQ(static_cast<std::uint32_t>(kMaxBitIndex), 31u);

    // turnOn: 2021 already has bit 0 set; bit 1 is clear, setting it gives 2023.
    CHECK_EQ(turnOn(2021, 0), 2021u);
    CHECK_EQ(turnOn(2021, 1), 2023u);
    CHECK_EQ(turnOn(0, 31), 0x80000000u);

    // turnOff
    CHECK_EQ(turnOff(2021, 0), 2020u);
    CHECK_EQ(turnOff(2021, 1), 2021u);
    CHECK_EQ(turnOff(0xFFFFFFFFu, 31), 0x7FFFFFFFu);

    // toggle is its own inverse
    CHECK_EQ(toggle(2021, 1), 2023u);
    CHECK_EQ(toggle(2023, 1), 2021u);
    CHECK_EQ(toggle(0, 31), 0x80000000u);

    // negate
    CHECK_EQ(negateBits(0), 0xFFFFFFFFu);
    CHECK_EQ(negateBits(0xFFFFFFFFu), 0u);
    CHECK_EQ(negateBits(2021), ~std::uint32_t{2021});

    // shifts, including bits shifted out
    CHECK_EQ(leftShift(1), 2u);
    CHECK_EQ(leftShift(2021), 4042u);
    CHECK_EQ(leftShift(0x80000000u), 0u);
    CHECK_EQ(rightShift(2), 1u);
    CHECK_EQ(rightShift(2021), 1010u);
    CHECK_EQ(rightShift(1), 0u);

    // Invalid indices must throw, for every indexed operation, on both
    // sides of the range.
    checkThrowsOutOfRange(turnOn, 0, -1, "turnOn(0, -1) throws", __LINE__);
    checkThrowsOutOfRange(turnOn, 0, 32, "turnOn(0, 32) throws", __LINE__);
    checkThrowsOutOfRange(turnOff, 0, -1, "turnOff(0, -1) throws", __LINE__);
    checkThrowsOutOfRange(turnOff, 0, 32, "turnOff(0, 32) throws", __LINE__);
    checkThrowsOutOfRange(toggle, 0, -1, "toggle(0, -1) throws", __LINE__);
    checkThrowsOutOfRange(toggle, 0, 32, "toggle(0, 32) throws", __LINE__);

    // binary rendering: 2021 = bits 10, 9, 8, 7, 6, 5, 2, 0
    CHECK_EQ(toBitString(2021), std::string("00000000000000000000011111100101"));
    CHECK_EQ(toBitString(0), std::string(32, '0'));
    CHECK_EQ(toBitString(0xFFFFFFFFu), std::string(32, '1'));
    CHECK_EQ(static_cast<std::uint32_t>(toBitString(1).size()), 32u);
    CHECK_EQ(toBitString(1), std::string("00000000000000000000000000000001"));

    if (failures == 0)
    {
        std::cout << "All bitops tests passed.\n";
        return 0;
    }
    std::cout << failures << " test(s) failed.\n";
    return 1;
}
