#pragma once

#include <cstdint>
#include <string>

namespace bitops
{

// The demo starts from this value, matching the original 2021 program.
inline constexpr std::uint32_t kInitialValue = 2021;
inline constexpr int kMinBitIndex = 0;
inline constexpr int kMaxBitIndex = 31;

// All operations are pure: they take a value and return a new one, so they
// can be unit-tested without running the interactive menu. Callers must
// pass a bit index in [kMinBitIndex, kMaxBitIndex]; the menu enforces this.
std::uint32_t turnOn(std::uint32_t value, int bit);
std::uint32_t turnOff(std::uint32_t value, int bit);
std::uint32_t toggle(std::uint32_t value, int bit);
std::uint32_t negateBits(std::uint32_t value);
std::uint32_t leftShift(std::uint32_t value);
std::uint32_t rightShift(std::uint32_t value);

// 32-character binary representation, most significant bit first.
std::string toBitString(std::uint32_t value);

} // namespace bitops
