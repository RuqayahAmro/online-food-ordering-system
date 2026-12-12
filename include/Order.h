#ifndef ORDER_H
#define ORDER_H

#include <cstddef>
#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "Meal.h"
#include "OrderObserver.h"
#include "OrderState.h"
#include "PaymentStrategy.h"

// =====================================================================
// Order - the central class that connects all four patterns
// ---------------------------------------------------------------------
//  Decorator : owns the customised meal         (std::unique_ptr<Meal>)
//  Strategy  : owns the chosen payment method   (std::unique_ptr<PaymentStrategy>)
//  State     : owns the current lifecycle state (std::unique_ptr<OrderState>)
//  Observer  : shares a list of subscribers     (std::shared_ptr<OrderObserver>)
//
// Order depends only on the four INTERFACES, never on concrete classes
// such as Burger, CardPayment or KitchenObserver. The one exception is
// that the constructor creates the first state (PlacedState).
// =====================================================================
class Order {
public:
    // Throws std::invalid_argument if meal is null. Starts in PlacedState.
    Order(int orderId, std::unique_ptr<Meal> meal);
    ~Order();

    // An order is a unique business object: copying it makes no sense.
    Order(const Order&) = delete;
    Order& operator=(const Order&) = delete;

    // ---------- Strategy pattern ----------
    // Throws std::invalid_argument for null, std::logic_error if already paid.
    void setPaymentStrategy(std::unique_ptr<PaymentStrategy> strategy);
    bool hasPaymentStrategy() const;
    // Throws std::logic_error if no strategy is set or the order is already paid.
    PaymentResult processPayment();
    bool isPaid() const;
    std::string getPaymentMethodName() const;
    const std::string& getLastPaymentMessage() const;

    // ---------- Observer pattern ----------
    // Throws std::invalid_argument for null. Attaching the same observer twice is ignored.
    void attach(std::shared_ptr<OrderObserver> observer);
    void detach(const std::shared_ptr<OrderObserver>& observer);
    std::size_t getObserverCount() const;

    // ---------- State pattern ----------
    // Each method asks the current state for the next state.
    // Throws InvalidStateTransition if the move is not allowed.
    void startPreparing();
    void dispatch();
    void deliver();
    std::string getStatus() const;
    std::string getNextStep() const;
    bool isDelivered() const;

    // ---------- General information ----------
    int getId() const;
    const Meal& getMeal() const;
    double getTotalPrice() const;
    void displayDetails(std::ostream& out) const;

private:
    void changeState(std::unique_ptr<OrderState> newState);
    void notifyObservers(const std::string& previousStatus) const;

    int id_;
    std::unique_ptr<Meal> meal_;
    std::unique_ptr<PaymentStrategy> paymentStrategy_;
    std::unique_ptr<OrderState> state_;
    std::vector<std::shared_ptr<OrderObserver>> observers_;
    bool paid_;
    std::string lastPaymentMessage_;
};

#endif  // ORDER_H
