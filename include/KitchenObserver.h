#ifndef KITCHEN_OBSERVER_H
#define KITCHEN_OBSERVER_H

#include <iostream>
#include <string>
#include <vector>

#include "OrderObserver.h"

// OBSERVER PATTERN - Concrete Observer: the restaurant kitchen.
// Prints an operational message and keeps a history of what it received.
class KitchenObserver : public OrderObserver {
public:
    explicit KitchenObserver(std::ostream& out = std::cout);

    void update(const OrderStatusUpdate& update) override;
    std::string getName() const override;

    const std::vector<std::string>& getNotifications() const;

private:
    std::ostream& out_;
    std::vector<std::string> notifications_;
};

#endif  // KITCHEN_OBSERVER_H
