#include "WalletPayment.h"

#include <stdexcept>
#include <utility>

#include "Formatting.h"

WalletPayment::WalletPayment(std::string walletId, double balance)
    : walletId_(std::move(walletId)), balance_(balance) {
    if (walletId_.empty()) {
        throw std::invalid_argument("Wallet ID cannot be empty.");
    }
    if (balance_ < 0.0) {
        throw std::invalid_argument("Wallet balance cannot be negative.");
    }
}

PaymentResult WalletPayment::pay(double amount) {
    if (amount <= 0.0) {
        return {false, "Wallet payment rejected: the amount must be greater than zero."};
    }
    if (amount > balance_) {
        return {false, "Insufficient wallet balance: wallet " + walletId_ + " has " +
                           formatMoney(balance_) + " but the order costs " + formatMoney(amount) + "."};
    }
    balance_ -= amount;
    return {true, "Digital wallet " + walletId_ + " was charged " + formatMoney(amount) +
                      ". Remaining balance: " + formatMoney(balance_) + " (simulated)."};
}

std::string WalletPayment::getMethodName() const {
    return "Digital Wallet";
}

double WalletPayment::getBalance() const {
    return balance_;
}

const std::string& WalletPayment::getWalletId() const {
    return walletId_;
}
