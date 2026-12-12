#include "CashPayment.h"

#include "Formatting.h"

PaymentResult CashPayment::pay(double amount) {
    if (amount <= 0.0) {
        return {false, "Cash payment rejected: the amount must be greater than zero."};
    }
    return {true, "Cash on delivery confirmed. Please have " + formatMoney(amount) +
                      " ready for the courier (simulated)."};
}

std::string CashPayment::getMethodName() const {
    return "Cash on Delivery";
}
