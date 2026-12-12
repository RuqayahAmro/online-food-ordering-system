#ifndef PLACED_STATE_H
#define PLACED_STATE_H

#include "OrderState.h"

// STATE PATTERN - Concrete State 1: the order has been placed.
// Valid next transition: startPreparing() -> PreparingState
// (only if the payment has been completed).
class PlacedState : public OrderState {
public:
    static constexpr const char* kName = "Placed";

    std::string getName() const override;
    std::string getNextStep() const override;
    std::unique_ptr<OrderState> startPreparing(const Order& order) const override;
};

#endif  // PLACED_STATE_H
