#ifndef FORMATTING_H
#define FORMATTING_H

#include <cstddef>
#include <string>

// Small helpers for printing prices and aligned columns.
// They return strings instead of changing stream flags, so they never
// leave std::cout in a modified state.

// Formats an amount as dollars with two decimals, e.g. 12.5 -> "$12.50".
std::string formatMoney(double amount);

// Pads text with spaces on the right (left-aligned column).
std::string padRight(const std::string& text, std::size_t width);

// Pads text with spaces on the left (right-aligned column).
std::string padLeft(const std::string& text, std::size_t width);

#endif  // FORMATTING_H
