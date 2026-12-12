#ifndef CASH_PAYMENT_H
#define CASH_PAYMENT_H

#include "PaymentStrategy.h"

// STRATEGY PATTERN - Concrete Strategy: cash on delivery.
class CashPayment : public PaymentStrategy {
public:
    PaymentResult pay(double amount) override;
    std::string getMethodName() const override;
};

#endif  // CASH_PAYMENT_H
