#ifndef PREPARING_STATE_H
#define PREPARING_STATE_H

#include "OrderState.h"

// STATE PATTERN - Concrete State 2: the kitchen is preparing the meal.
// Valid next transition: dispatch() -> OutForDeliveryState
class PreparingState : public OrderState {
public:
    static constexpr const char* kName = "Preparing";

    std::string getName() const override;
    std::string getNextStep() const override;
    std::unique_ptr<OrderState> dispatch(const Order& order) const override;
};

#endif  // PREPARING_STATE_H
