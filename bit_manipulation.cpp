#include <iostream>
#include <limits>
#include <string>

static constexpr unsigned int INITIAL_BITFIELD = 2021;
static constexpr int MIN_BIT_INDEX = 0;
static constexpr int MAX_BIT_INDEX = 31;

int validateInt(const std::string& prompt, int minValue, int maxValue);
int promptBitIndex();
void printMenu(unsigned int currentValue);
void printBits(unsigned int value);
unsigned int turnOn(unsigned int value, int bit);
unsigned int turnOff(unsigned int value, int bit);
unsigned int toggle(unsigned int value, int bit);
unsigned int negateBits(unsigned int value);
unsigned int leftShift(unsigned int value);
unsigned int rightShift(unsigned int value);

int main()
{
    unsigned int bitField = INITIAL_BITFIELD;
    bool running = true;

    while (running)
    {
        printMenu(bitField);
        int choice = validateInt("\n\tEnter the number of the operation you'd like to perform: ", 1, 7);

        std::cout << "\n";

        switch (choice)
        {
            case 1:
            {
                int bit = promptBitIndex();
                bitField = turnOn(bitField, bit);
                std::cout << "\tTurned on bit " << bit << "!\n";
                break;
            }
            case 2:
            {
                int bit = promptBitIndex();
                bitField = turnOff(bitField, bit);
                std::cout << "\tTurned off bit " << bit << "!\n";
                break;
            }
            case 3:
            {
                int bit = promptBitIndex();
                bitField = toggle(bitField, bit);
                std::cout << "\tToggled bit " << bit << "!\n";
                break;
            }
            case 4:
                bitField = negateBits(bitField);
                std::cout << "\tNegated bitField!\n";
                break;
            case 5:
                bitField = leftShift(bitField);
                std::cout << "\tLeft shifted bitField!\n";
                break;
            case 6:
                bitField = rightShift(bitField);
                std::cout << "\tRight shifted bitField!\n";
                break;
            case 7:
                running = false;
                continue;
            default:
                std::cout << "\tInvalid choice. Please choose a valid option.\n";
                continue;
        }

        std::cout << "\n\tbitField == " << bitField << "\n";
        std::cout << "\tBits:\t";
        printBits(bitField);
        std::cout << "\n\n";
    }

    std::cout << "Exiting BitOps.\n";
    return 0;
}

int validateInt(const std::string& prompt, int minValue, int maxValue)
{
    int value = 0;

    while (true)
    {
        std::cout << prompt;
        std::cin >> value;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\tError: invalid input. Please enter a number.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (value < minValue || value > maxValue)
        {
            std::cout << "\tError: value must be between " << minValue << " and " << maxValue << ".\n";
            continue;
        }

        return value;
    }
}

int promptBitIndex()
{
    return validateInt("\tChoose a bit index (0-31): ", MIN_BIT_INDEX, MAX_BIT_INDEX);
}

void printMenu(unsigned int currentValue)
{
    std::cout << "------------------------Bit Manipulation------------------------\n";
    std::cout << "\tCurrent bitField = " << currentValue << "\n";
    std::cout << "\tBits: ";
    printBits(currentValue);
    std::cout << "\n\n";
    std::cout << "\t1) Turn on a bit\n";
    std::cout << "\t2) Turn off a bit\n";
    std::cout << "\t3) Toggle a bit\n";
    std::cout << "\t4) Negate bitField\n";
    std::cout << "\t5) Left shift bitField\n";
    std::cout << "\t6) Right shift bitField\n";
    std::cout << "\t7) Exit\n";
}

void printBits(unsigned int value)
{
    for (int i = 31; i >= 0; --i)
    {
        std::cout << ((value >> i) & 1);
    }
}

unsigned int turnOn(unsigned int value, int bit)
{
    return value | (1u << bit);
}

unsigned int turnOff(unsigned int value, int bit)
{
    return value & ~(1u << bit);
}

unsigned int toggle(unsigned int value, int bit)
{
    return value ^ (1u << bit);
}

unsigned int negateBits(unsigned int value)
{
    return ~value;
}

unsigned int leftShift(unsigned int value)
{
    return value << 1;
}

unsigned int rightShift(unsigned int value)
{
    return value >> 1;
}
