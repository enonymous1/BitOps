#include "bit_ops.hpp"

namespace bitops
{

std::uint32_t turnOn(std::uint32_t value, int bit)
{
    return value | (std::uint32_t{1} << bit);
}

std::uint32_t turnOff(std::uint32_t value, int bit)
{
    return value & ~(std::uint32_t{1} << bit);
}

std::uint32_t toggle(std::uint32_t value, int bit)
{
    return value ^ (std::uint32_t{1} << bit);
}

std::uint32_t negateBits(std::uint32_t value)
{
    return ~value;
}

std::uint32_t leftShift(std::uint32_t value)
{
    return static_cast<std::uint32_t>(value << 1);
}

std::uint32_t rightShift(std::uint32_t value)
{
    return value >> 1;
}

std::string toBitString(std::uint32_t value)
{
    std::string bits;
    bits.reserve(32);
    for (int i = 31; i >= 0; --i)
    {
        bits.push_back(((value >> i) & 1u) != 0 ? '1' : '0');
    }
    return bits;
}

} // namespace bitops
