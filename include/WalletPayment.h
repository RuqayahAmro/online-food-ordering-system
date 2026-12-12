#ifndef WALLET_PAYMENT_H
#define WALLET_PAYMENT_H

#include "PaymentStrategy.h"

// STRATEGY PATTERN - Concrete Strategy: simulated digital wallet.
// The payment fails if the wallet balance is lower than the amount.
class WalletPayment : public PaymentStrategy {
public:
    // Throws std::invalid_argument if walletId is empty or balance < 0.
    WalletPayment(std::string walletId, double balance);

    PaymentResult pay(double amount) override;
    std::string getMethodName() const override;

    double getBalance() const;
    const std::string& getWalletId() const;

private:
    std::string walletId_;
    double balance_;
};

#endif  // WALLET_PAYMENT_H
