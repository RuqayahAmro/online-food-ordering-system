#include "PreparingState.h"

#include "OutForDeliveryState.h"

std::string PreparingState::getName() const {
    return kName;
}

std::string PreparingState::getNextStep() const {
    return "Next valid step: move to 'Out for Delivery'.";
}

std::unique_ptr<OrderState> PreparingState::dispatch(const Order&) const {
    return std::make_unique<OutForDeliveryState>();
}
