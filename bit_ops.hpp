#pragma once

#include <cstdint>
#include <limits>
#include <string>

namespace bitops
{

/// The value the demo starts from.
///
/// Kept at 2021 deliberately: it is the starting value of the original 2021
/// program, so long-time readers (and the README sample session) see the
/// same first screen. It is a demo default, not a magic constant hidden in
/// the menu code -- change it here and the whole program follows.
inline constexpr std::uint32_t kInitialValue = 2021;

/// Number of bits in the value the demo manipulates. Derived from the type
/// instead of written as a literal 32, so the rendering code cannot drift
/// out of sync with the type if the width ever changes.
inline constexpr int kBitWidth = std::numeric_limits<std::uint32_t>::digits;

/// Valid bit indices, inclusive. Bit 0 is the least significant bit.
inline constexpr int kMinBitIndex = 0;
inline constexpr int kMaxBitIndex = kBitWidth - 1;

/// All operations are pure: they take a value and return a new one, with no
/// global state. That is what makes them unit-testable without running the
/// interactive menu, and safe to reuse from any caller.
///
/// @throws std::out_of_range if `bit` is outside [kMinBitIndex,
/// kMaxBitIndex]. The check lives here, not only in the menu, because a
/// library that silently invokes undefined behaviour on a bad argument
/// (shifting by 32 or by a negative amount) is a trap for the next caller:
/// the menu is one caller today, but it must not be the only line of
/// defence. Validating here costs one comparison per call on a demo path
/// where performance is irrelevant.
std::uint32_t turnOn(std::uint32_t value, int bit);
std::uint32_t turnOff(std::uint32_t value, int bit);
std::uint32_t toggle(std::uint32_t value, int bit);

/// Flips every bit. Cannot fail: there is no index to validate.
std::uint32_t negateBits(std::uint32_t value);

/// Shifts by exactly one place, matching the original menu, which offered
/// no shift amount. Bits shifted out are discarded; the value wraps modulo
/// 2^32, which is well-defined for unsigned types (unlike signed overflow).
std::uint32_t leftShift(std::uint32_t value);
std::uint32_t rightShift(std::uint32_t value);

/// Renders the value as a `kBitWidth`-character binary string, most
/// significant bit first, zero-padded on the left. Implemented with an
/// explicit shift-and-mask loop rather than `std::bitset` on purpose: this
/// is a bit-manipulation demo, and the loop is the thing being taught.
std::string toBitString(std::uint32_t value);

} // namespace bitops
