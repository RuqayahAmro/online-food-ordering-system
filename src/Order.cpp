#include "Order.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "Formatting.h"
#include "PlacedState.h"

Order::Order(int orderId, std::unique_ptr<Meal> meal)
    : id_(orderId),
      meal_(std::move(meal)),
      paymentStrategy_(nullptr),
      state_(std::make_unique<PlacedState>()),  // every order starts as "Placed"
      paid_(false),
      lastPaymentMessage_("No payment attempted yet.") {
    if (!meal_) {
        throw std::invalid_argument("An order must contain a meal (got null).");
    }
}

// Defined here (not in the header) so all owned types are complete.
Order::~Order() = default;

// ===================== Strategy pattern =====================

void Order::setPaymentStrategy(std::unique_ptr<PaymentStrategy> strategy) {
    if (!strategy) {
        throw std::invalid_argument("Payment strategy cannot be null.");
    }
    if (paid_) {
        throw std::logic_error("Order #" + std::to_string(id_) +
                               " is already paid; the payment method can no longer be changed.");
    }
    paymentStrategy_ = std::move(strategy);
}

bool Order::hasPaymentStrategy() const {
    return paymentStrategy_ != nullptr;
}

PaymentResult Order::processPayment() {
    if (paid_) {
        throw std::logic_error("Order #" + std::to_string(id_) +
                               " has already been paid. Duplicate payment rejected.");
    }
    if (!paymentStrategy_) {
        throw std::logic_error("Order #" + std::to_string(id_) + " has no payment method selected.");
    }

    // Order does not know HOW the payment works - it just delegates.
    const PaymentResult result = paymentStrategy_->pay(getTotalPrice());
    paid_ = result.success;
    lastPaymentMessage_ = result.message;
    return result;
}

bool Order::isPaid() const {
    return paid_;
}

std::string Order::getPaymentMethodName() const {
    return paymentStrategy_ ? paymentStrategy_->getMethodName() : "Not selected";
}

const std::string& Order::getLastPaymentMessage() const {
    return lastPaymentMessage_;
}

// ===================== Observer pattern =====================

void Order::attach(std::shared_ptr<OrderObserver> observer) {
    if (!observer) {
        throw std::invalid_argument("Cannot attach a null observer.");
    }
    const bool alreadyAttached =
        std::find(observers_.begin(), observers_.end(), observer) != observers_.end();
    if (!alreadyAttached) {
        observers_.push_back(std::move(observer));
    }
}

void Order::detach(const std::shared_ptr<OrderObserver>& observer) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer),
                     observers_.end());
}

std::size_t Order::getObserverCount() const {
    return observers_.size();
}

void Order::notifyObservers(const std::string& previousStatus) const {
    const OrderStatusUpdate update{id_, meal_->getDescription(), previousStatus, getStatus()};
    for (const auto& observer : observers_) {
        observer->update(update);
    }
}

// ===================== State pattern =====================
// Each action asks the CURRENT state for the next state. If the action
// is invalid, the state throws and nothing below that line runs, so the
// state does not change and nobody is notified.

void Order::startPreparing() {
    changeState(state_->startPreparing(*this));
}

void Order::dispatch() {
    changeState(state_->dispatch(*this));
}

void Order::deliver() {
    changeState(state_->deliver(*this));
}

void Order::changeState(std::unique_ptr<OrderState> newState) {
    const std::string previousStatus = state_->getName();
    state_ = std::move(newState);       // the old state object is destroyed here
    notifyObservers(previousStatus);    // notify only AFTER a successful transition
}

std::string Order::getStatus() const {
    return state_->getName();
}

std::string Order::getNextStep() const {
    return state_->getNextStep();
}

bool Order::isDelivered() const {
    return state_->isFinal();
}

// ===================== General information =====================

int Order::getId() const {
    return id_;
}

const Meal& Order::getMeal() const {
    return *meal_;
}

double Order::getTotalPrice() const {
    return meal_->getPrice();
}

void Order::displayDetails(std::ostream& out) const {
    const std::size_t nameWidth = 26;
    const std::size_t priceWidth = 10;

    out << "\n=============== ORDER #" << id_ << " DETAILS ===============\n";
    out << "Meal           : " << meal_->getDescription() << '\n';
    out << "Itemised bill  :\n";

    const std::vector<PriceLine> lines = meal_->getPriceBreakdown();
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const std::string label = (i == 0 ? "" : "+ ") + lines[i].item;
        out << "    " << padRight(label, nameWidth) << padLeft(formatMoney(lines[i].price), priceWidth)
            << '\n';
    }
    out << "    " << std::string(nameWidth + priceWidth, '-') << '\n';
    out << "    " << padRight("TOTAL", nameWidth) << padLeft(formatMoney(getTotalPrice()), priceWidth)
        << '\n';

    out << "Payment method : " << getPaymentMethodName() << '\n';
    out << "Payment status : " << (paid_ ? "PAID" : "NOT PAID") << '\n';
    out << "Payment result : " << lastPaymentMessage_ << '\n';
    out << "Order status   : " << getStatus() << '\n';
    out << "Next step      : " << getNextStep() << '\n';
    out << "Subscribers    : ";
    if (observers_.empty()) {
        out << "none";
    }
    for (std::size_t i = 0; i < observers_.size(); ++i) {
        out << (i == 0 ? "" : ", ") << observers_[i]->getName();
    }
    out << "\n=================================================\n";
}
