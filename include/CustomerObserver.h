#ifndef CUSTOMER_OBSERVER_H
#define CUSTOMER_OBSERVER_H

#include <iostream>
#include <string>
#include <vector>

#include "OrderObserver.h"

// OBSERVER PATTERN - Concrete Observer: the customer.
// Prints a friendly notification and keeps a history of what it received
// (the history is what the automated tests check).
class CustomerObserver : public OrderObserver {
public:
    explicit CustomerObserver(std::string customerName, std::ostream& out = std::cout);

    void update(const OrderStatusUpdate& update) override;
    std::string getName() const override;

    const std::vector<std::string>& getNotifications() const;

private:
    std::string customerName_;
    std::ostream& out_;
    std::vector<std::string> notifications_;
};

#endif  // CUSTOMER_OBSERVER_H
