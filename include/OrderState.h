#ifndef ORDER_STATE_H
#define ORDER_STATE_H

#include <memory>
#include <stdexcept>
#include <string>

class Order;  // forward declaration: states only need a reference to Order

// Thrown when a requested transition is not allowed from the current state.
class InvalidStateTransition : public std::logic_error {
public:
    using std::logic_error::logic_error;
};

// =====================================================================
// STATE PATTERN - State interface
// ---------------------------------------------------------------------
// There is one method per action the user can request. Each method
// returns the NEXT state if the action is allowed.
//
// The default implementations (in OrderState.cpp) REJECT the action by
// throwing InvalidStateTransition. Each concrete state overrides only the
// single action that is valid for it. That is how invalid transitions are
// prevented without any switch statement.
//
// States do not change the Order themselves; they only decide. Order
// applies the new state and then notifies observers. This keeps Order's
// data private and guarantees that notifications are sent only after a
// successful transition.
// =====================================================================
class OrderState {
public:
    virtual ~OrderState() = default;

    virtual std::string getName() const = 0;
    virtual std::string getNextStep() const = 0;
    virtual bool isFinal() const;

    virtual std::unique_ptr<OrderState> startPreparing(const Order& order) const;
    virtual std::unique_ptr<OrderState> dispatch(const Order& order) const;
    virtual std::unique_ptr<OrderState> deliver(const Order& order) const;

protected:
    // Builds a clear error message and throws InvalidStateTransition.
    [[noreturn]] void rejectTransition(const std::string& action) const;
};

#endif  // ORDER_STATE_H
