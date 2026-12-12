#include "OutForDeliveryState.h"

#include "DeliveredState.h"

std::string OutForDeliveryState::getName() const {
    return kName;
}

std::string OutForDeliveryState::getNextStep() const {
    return "Next valid step: move to 'Delivered'.";
}

std::unique_ptr<OrderState> OutForDeliveryState::deliver(const Order&) const {
    return std::make_unique<DeliveredState>();
}
