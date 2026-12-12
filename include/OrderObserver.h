#ifndef ORDER_OBSERVER_H
#define ORDER_OBSERVER_H

#include <string>

// The information sent to every observer after a status change.
struct OrderStatusUpdate {
    int orderId;
    std::string mealDescription;
    std::string previousStatus;
    std::string newStatus;
};

// =====================================================================
// OBSERVER PATTERN - Observer interface
// ---------------------------------------------------------------------
// Anything that wants to hear about order status changes implements
// update(). Order keeps a list of observers and calls update() on each
// one after every successful state transition.
// =====================================================================
class OrderObserver {
public:
    virtual ~OrderObserver() = default;

    virtual void update(const OrderStatusUpdate& update) = 0;
    virtual std::string getName() const = 0;
};

#endif  // ORDER_OBSERVER_H
