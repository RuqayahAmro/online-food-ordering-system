#include "DeliveredState.h"

std::string DeliveredState::getName() const {
    return kName;
}

std::string DeliveredState::getNextStep() const {
    return "The order is complete; no further status changes are possible.";
}

bool DeliveredState::isFinal() const {
    return true;
}
