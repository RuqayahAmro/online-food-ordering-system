#include "PlacedState.h"

#include <string>

#include "Order.h"
#include "PreparingState.h"

std::string PlacedState::getName() const {
    return kName;
}

std::string PlacedState::getNextStep() const {
    return "Next valid step: move to 'Preparing' (requires a completed payment).";
}

std::unique_ptr<OrderState> PlacedState::startPreparing(const Order& order) const {
    // Business rule: the kitchen only starts cooking paid orders.
    if (!order.isPaid()) {
        throw InvalidStateTransition("Invalid transition: order #" + std::to_string(order.getId()) +
                                     " cannot start preparing because the payment has not been completed.");
    }
    return std::make_unique<PreparingState>();
}
