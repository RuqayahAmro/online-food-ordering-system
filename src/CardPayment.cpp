#include "CardPayment.h"

#include <cctype>
#include <stdexcept>

#include "Formatting.h"

namespace {

// Removes spaces so "4242 4242 4242 4242" is accepted too.
std::string removeSpaces(const std::string& text) {
    std::string result;
    for (const char ch : text) {
        if (ch != ' ') {
            result += ch;
        }
    }
    return result;
}

}  // namespace

bool CardPayment::isValidCardNumber(const std::string& cardNumber) {
    const std::string digits = removeSpaces(cardNumber);
    if (digits.size() != 16) {
        return false;
    }
    for (const char ch : digits) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

CardPayment::CardPayment(const std::string& cardNumber) {
    if (!isValidCardNumber(cardNumber)) {
        throw std::invalid_argument("Invalid card number: it must contain exactly 16 digits.");
    }
    const std::string digits = removeSpaces(cardNumber);
    lastFourDigits_ = digits.substr(digits.size() - 4);  // keep only the last 4 digits
}

PaymentResult CardPayment::pay(double amount) {
    if (amount <= 0.0) {
        return {false, "Card payment rejected: the amount must be greater than zero."};
    }
    return {true, "Card " + getMaskedNumber() + " was charged " + formatMoney(amount) +
                      ". Payment approved (simulated)."};
}

std::string CardPayment::getMethodName() const {
    return "Credit/Debit Card";
}

std::string CardPayment::getMaskedNumber() const {
    return "**** **** **** " + lastFourDigits_;
}
