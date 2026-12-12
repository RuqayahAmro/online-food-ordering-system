#ifndef PAYMENT_STRATEGY_H
#define PAYMENT_STRATEGY_H

#include <string>

// The outcome of a (simulated) payment attempt.
struct PaymentResult {
    bool success;
    std::string message;
};

// =====================================================================
// STRATEGY PATTERN - Strategy interface
// ---------------------------------------------------------------------
// Each payment method is a separate class with the same interface.
// Order stores a std::unique_ptr<PaymentStrategy> and only ever calls
// pay() and getMethodName(), so new payment methods can be added
// without changing a single line of Order.
// =====================================================================
class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;

    // Simulates charging the given amount. Not const, because some
    // strategies change their own data (e.g. a wallet's balance).
    virtual PaymentResult pay(double amount) = 0;

    virtual std::string getMethodName() const = 0;
};

#endif  // PAYMENT_STRATEGY_H
