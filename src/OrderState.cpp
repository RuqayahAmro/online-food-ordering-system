#include "OrderState.h"

bool OrderState::isFinal() const {
    return false;
}

// Default behaviour: every action is invalid. Concrete states override
// only the one action that is valid for them.
std::unique_ptr<OrderState> OrderState::startPreparing(const Order&) const {
    rejectTransition("start preparing");
}

std::unique_ptr<OrderState> OrderState::dispatch(const Order&) const {
    rejectTransition("send out for delivery");
}

std::unique_ptr<OrderState> OrderState::deliver(const Order&) const {
    rejectTransition("mark as delivered");
}

void OrderState::rejectTransition(const std::string& action) const {
    throw InvalidStateTransition("Invalid transition: cannot " + action +
                                 " an order whose status is '" + getName() + "'. " +
                                 getNextStep());
}
