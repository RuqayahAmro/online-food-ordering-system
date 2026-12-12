#ifndef CARD_PAYMENT_H
#define CARD_PAYMENT_H

#include "PaymentStrategy.h"

// STRATEGY PATTERN - Concrete Strategy: simulated credit/debit card.
// Only the last four digits are stored; the full number is never kept.
class CardPayment : public PaymentStrategy {
public:
    // Accepts 16 digits (spaces allowed). Throws std::invalid_argument
    // for anything else.
    explicit CardPayment(const std::string& cardNumber);

    PaymentResult pay(double amount) override;
    std::string getMethodName() const override;

    std::string getMaskedNumber() const;  // "**** **** **** 1234"

    static bool isValidCardNumber(const std::string& cardNumber);

private:
    std::string lastFourDigits_;
};

#endif  // CARD_PAYMENT_H
