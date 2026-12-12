#ifndef OUT_FOR_DELIVERY_STATE_H
#define OUT_FOR_DELIVERY_STATE_H

#include "OrderState.h"

// STATE PATTERN - Concrete State 3: the courier is on the way.
// Valid next transition: deliver() -> DeliveredState
class OutForDeliveryState : public OrderState {
public:
    static constexpr const char* kName = "Out for Delivery";

    std::string getName() const override;
    std::string getNextStep() const override;
    std::unique_ptr<OrderState> deliver(const Order& order) const override;
};

#endif  // OUT_FOR_DELIVERY_STATE_H
