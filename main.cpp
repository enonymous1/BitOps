// Thin entry point: argument handling only. The session itself lives in
// bitops::runApp (see app.hpp), so the menu can be tested without a process.

#include "app.hpp"

#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    // The program takes no positional arguments and no options except
    // --help. Unknown arguments used to be silently ignored, which turns a
    // typo (or a misunderstood flag) into a mysteriously normal run; now
    // they fail loudly with usage on stderr and exit status 2.
    for (int i = 1; i < argc; ++i)
    {
        const std::string argument = argv[i];
        if (argument == "--help" || argument == "-h")
        {
            bitops::printUsage(std::cout);
            return 0;
        }
        std::cerr << "bit_manipulation: unknown argument '" << argument << "'\n";
        bitops::printUsage(std::cerr);
        return 2;
    }

    return bitops::runApp(std::cin, std::cout, bitops::kInitialValue);
}
