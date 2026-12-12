#ifndef DELIVERED_STATE_H
#define DELIVERED_STATE_H

#include "OrderState.h"

// STATE PATTERN - Concrete State 4: final state.
// It overrides no transition, so every action is rejected by the
// default implementations in OrderState.
class DeliveredState : public OrderState {
public:
    static constexpr const char* kName = "Delivered";

    std::string getName() const override;
    std::string getNextStep() const override;
    bool isFinal() const override;
};

#endif  // DELIVERED_STATE_H
