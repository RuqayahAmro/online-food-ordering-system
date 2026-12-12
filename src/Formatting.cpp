#include "Formatting.h"

#include <iomanip>
#include <sstream>

std::string formatMoney(double amount) {
    std::ostringstream stream;
    stream << '$' << std::fixed << std::setprecision(2) << amount;
    return stream.str();
}

std::string padRight(const std::string& text, std::size_t width) {
    if (text.size() >= width) {
        return text;
    }
    return text + std::string(width - text.size(), ' ');
}

std::string padLeft(const std::string& text, std::size_t width) {
    if (text.size() >= width) {
        return text;
    }
    return std::string(width - text.size(), ' ') + text;
}
