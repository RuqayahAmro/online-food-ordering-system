#include "CustomerObserver.h"

#include <utility>

CustomerObserver::CustomerObserver(std::string customerName, std::ostream& out)
    : customerName_(std::move(customerName)), out_(out) {}

void CustomerObserver::update(const OrderStatusUpdate& update) {
    const std::string message = "Hi " + customerName_ + ", your order #" +
                                std::to_string(update.orderId) + " (" + update.mealDescription +
                                ") is now '" + update.newStatus + "'.";
    notifications_.push_back(message);
    out_ << "  [Notification -> Customer] " << message << '\n';
}

std::string CustomerObserver::getName() const {
    return "Customer (" + customerName_ + ")";
}

const std::vector<std::string>& CustomerObserver::getNotifications() const {
    return notifications_;
}
