#include "bit_ops.hpp"

#include <iostream>
#include <limits>
#include <optional>
#include <string>

// Reads one integer in [minValue, maxValue] from `in`, re-prompting on
// bad input. Returns std::nullopt on end-of-input (Ctrl-D / closed stdin)
// instead of looping forever, which the original validator did.
std::optional<int> readInt(std::istream& in, const std::string& prompt, int minValue, int maxValue)
{
    while (true)
    {
        std::cout << prompt << std::flush;
        int value = 0;
        if (!(in >> value))
        {
            if (in.eof())
            {
                return std::nullopt;
            }
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\tError: invalid input. Please enter a number.\n";
            continue;
        }
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (value < minValue || value > maxValue)
        {
            std::cout << "\tError: value must be between " << minValue << " and " << maxValue << ".\n";
            continue;
        }
        return value;
    }
}

void printMenu(std::uint32_t currentValue)
{
    std::cout << "------------------------Bit Manipulation------------------------\n";
    std::cout << "\tCurrent bitField = " << currentValue << "\n";
    std::cout << "\tBits: " << bitops::toBitString(currentValue) << "\n\n";
    std::cout << "\t1) Turn on a bit\n";
    std::cout << "\t2) Turn off a bit\n";
    std::cout << "\t3) Toggle a bit\n";
    std::cout << "\t4) Negate bitField\n";
    std::cout << "\t5) Left shift bitField\n";
    std::cout << "\t6) Right shift bitField\n";
    std::cout << "\t7) Exit\n";
}

int main()
{
    std::uint32_t bitField = bitops::kInitialValue;
    bool running = true;

    while (running)
    {
        printMenu(bitField);
        std::optional<int> choice =
            readInt(std::cin, "\n\tEnter the number of the operation you'd like to perform: ", 1, 7);
        if (!choice.has_value())
        {
            break;
        }

        std::cout << "\n";

        switch (*choice)
        {
            case 1:
            {
                std::optional<int> bit = readInt(std::cin, "\tChoose a bit index (0-31): ",
                                                 bitops::kMinBitIndex, bitops::kMaxBitIndex);
                if (!bit.has_value())
                {
                    running = false;
                    break;
                }
                bitField = bitops::turnOn(bitField, *bit);
                std::cout << "\tTurned on bit " << *bit << "!\n";
                break;
            }
            case 2:
            {
                std::optional<int> bit = readInt(std::cin, "\tChoose a bit index (0-31): ",
                                                 bitops::kMinBitIndex, bitops::kMaxBitIndex);
                if (!bit.has_value())
                {
                    running = false;
                    break;
                }
                bitField = bitops::turnOff(bitField, *bit);
                std::cout << "\tTurned off bit " << *bit << "!\n";
                break;
            }
            case 3:
            {
                std::optional<int> bit = readInt(std::cin, "\tChoose a bit index (0-31): ",
                                                 bitops::kMinBitIndex, bitops::kMaxBitIndex);
                if (!bit.has_value())
                {
                    running = false;
                    break;
                }
                bitField = bitops::toggle(bitField, *bit);
                std::cout << "\tToggled bit " << *bit << "!\n";
                break;
            }
            case 4:
                bitField = bitops::negateBits(bitField);
                std::cout << "\tNegated bitField!\n";
                break;
            case 5:
                bitField = bitops::leftShift(bitField);
                std::cout << "\tLeft shifted bitField!\n";
                break;
            case 6:
                bitField = bitops::rightShift(bitField);
                std::cout << "\tRight shifted bitField!\n";
                break;
            case 7:
                running = false;
                continue;
            default:
                // Unreachable: readInt already restricts the range, but
                // keep the guard so a future change cannot silently fall through.
                std::cout << "\tInvalid choice. Please choose a valid option.\n";
                continue;
        }

        if (!running)
        {
            break;
        }
        std::cout << "\n\tbitField == " << bitField << "\n";
        std::cout << "\tBits:\t" << bitops::toBitString(bitField) << "\n\n";
    }

    std::cout << "Exiting BitOps.\n";
    return 0;
}
