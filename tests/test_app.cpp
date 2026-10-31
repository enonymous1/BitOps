// Scripted tests for the interactive menu, run by CTest.
//
// These exist because v1.0.0 could only test the library: the menu lived in
// main() with std::cin/std::cout hardwired in, so EOF, invalid input, and
// trailing junk could only be checked by hand. runApp takes injected
// streams, so a whole session is just a string in and a string out.

#include "app.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <utility>

namespace
{

int failures = 0;

void check(bool condition, const std::string& message, int line)
{
    if (!condition)
    {
        std::cout << "FAIL line " << line << ": " << message << "\n";
        ++failures;
    }
}

void checkContains(const std::string& output, const std::string& needle, int line)
{
    check(output.find(needle) != std::string::npos,
          "expected output to contain '" + needle + "'", line);
}

void checkNotContains(const std::string& output, const std::string& needle, int line)
{
    check(output.find(needle) == std::string::npos,
          "expected output NOT to contain '" + needle + "'", line);
}

// Runs one scripted session from the default starting value and returns
// the exit code and the full output.
std::pair<int, std::string> runSession(const std::string& input)
{
    std::istringstream in(input);
    std::ostringstream out;
    const int code = bitops::runApp(in, out);
    return {code, out.str()};
}

} // namespace

#define CHECK(cond, msg) check((cond), (msg), __LINE__)
#define CONTAINS(output, needle) checkContains((output), (needle), __LINE__)
#define NOT_CONTAINS(output, needle) checkNotContains((output), (needle), __LINE__)

int main()
{
    // Turn on bit 1 from 2021, then exit: 2021 -> 2023.
    {
        const auto [code, output] = runSession("1\n1\n7\n");
        CHECK(code == 0, "turn-on session exits 0");
        CONTAINS(output, "Turned on bit 1!");
        CONTAINS(output, "bitField == 2023");
        CONTAINS(output, "Exiting BitOps.");
    }

    // Toggle bit 2 (2021 -> 2017), then negate the whole value.
    {
        const auto [code, output] = runSession("3\n2\n4\n7\n");
        CHECK(code == 0, "toggle+negate session exits 0");
        CONTAINS(output, "Toggled bit 2!");
        CONTAINS(output, "bitField == 2017");
        CONTAINS(output, "bitField == 4294965278");
    }

    // Left shift from 2021, then exit: 2021 -> 4042.
    {
        const auto [code, output] = runSession("5\n7\n");
        CONTAINS(output, "Left shifted bitField!");
        CONTAINS(output, "bitField == 4042");
    }

    // Bad input and an out-of-range choice are rejected and re-prompted,
    // and the session still exits cleanly afterwards.
    {
        const auto [code, output] = runSession("x\n9\n7\n");
        CHECK(code == 0, "invalid-input session exits 0");
        CONTAINS(output, "Error: invalid input.");
        CONTAINS(output, "Error: value must be between 1 and 7.");
        CONTAINS(output, "Exiting BitOps.");
    }

    // Trailing junk is rejected, not silently accepted. Under v1.0.0,
    // "1abc" was read as menu choice 1 and the following line was consumed
    // as the bit index; now it is an error and the next line is a fresh
    // menu choice, so "7" exits instead of becoming bit 7.
    {
        const auto [code, output] = runSession("1abc\n7\n");
        CHECK(code == 0, "trailing-junk session exits 0");
        CONTAINS(output, "nothing after it");
        NOT_CONTAINS(output, "Turned on bit 7!");
        CONTAINS(output, "Exiting BitOps.");
    }

    // A leading '+' and surrounding spaces are accepted: strict parsing
    // should reject junk, not punish ordinary typing.
    {
        const auto [code, output] = runSession("  +1\n1\n7\n");
        CONTAINS(output, "Turned on bit 1!");
        CONTAINS(output, "bitField == 2023");
    }

    // Closed stdin exits cleanly with status 0, no infinite loop.
    {
        const auto [code, output] = runSession("");
        CHECK(code == 0, "EOF session exits 0");
        CONTAINS(output, "Exiting BitOps.");
    }

    // EOF in the middle of a bit prompt also exits cleanly.
    {
        const auto [code, output] = runSession("1\n");
        CHECK(code == 0, "mid-prompt EOF session exits 0");
        CONTAINS(output, "Exiting BitOps.");
    }

    if (failures == 0)
    {
        std::cout << "All app tests passed.\n";
        return 0;
    }
    std::cout << failures << " test(s) failed.\n";
    return 1;
}
