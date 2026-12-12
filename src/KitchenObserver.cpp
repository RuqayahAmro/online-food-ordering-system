#include "KitchenObserver.h"

KitchenObserver::KitchenObserver(std::ostream& out) : out_(out) {}

void KitchenObserver::update(const OrderStatusUpdate& update) {
    const std::string message = "Order #" + std::to_string(update.orderId) + " [" +
                                update.mealDescription + "] changed from '" +
                                update.previousStatus + "' to '" + update.newStatus + "'.";
    notifications_.push_back(message);
    out_ << "  [Notification -> Kitchen ] " << message << '\n';
}

std::string KitchenObserver::getName() const {
    return "Kitchen";
}

const std::vector<std::string>& KitchenObserver::getNotifications() const {
    return notifications_;
}
