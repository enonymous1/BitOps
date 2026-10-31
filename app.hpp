#pragma once

#include "bit_ops.hpp"

#include <cstdint>
#include <istream>
#include <ostream>

namespace bitops
{

/// Runs the interactive BitOps session.
///
/// The streams are injected (rather than hardwired to `std::cin` /
/// `std::cout`) for exactly one reason: testability. Scripted tests can drive
/// the whole menu through string streams without a terminal, a PTY, or a
/// subprocess, which is how the EOF, invalid-input, and trailing-junk cases
/// in `tests/test_app.cpp` are covered.
///
/// The session ends when the user picks Exit, or when input closes
/// (Ctrl-D / closed stdin). Both paths print "Exiting BitOps." and return 0:
/// a closed terminal is a normal exit for a demo, not an error, so there is
/// no non-zero status to distinguish and no caller can act on one.
///
/// @param in  where menu choices and bit indices are read from.
/// @param out where the menu, prompts, results, and errors are written.
/// @param initialValue the value the session starts from; the default is
///   kInitialValue, and `main` passes it explicitly so the default is a
///   choice, not an accident.
int runApp(std::istream& in, std::ostream& out, std::uint32_t initialValue = kInitialValue);

/// Prints the `--help` text for the program. Kept separate from `runApp`
/// so `main` can answer `--help` without starting a session.
void printUsage(std::ostream& out);

} // namespace bitops
