#ifndef CONSOLE_APP_H
#define CONSOLE_APP_H

#include <iostream>
#include <memory>
#include <string>

#include "CustomerObserver.h"
#include "KitchenObserver.h"
#include "Meal.h"
#include "Order.h"
#include "PaymentStrategy.h"

// =====================================================================
// ConsoleApp - the user interface (menus and input validation)
// ---------------------------------------------------------------------
// It is kept separate from Order so that Order only contains business
// logic. ConsoleApp reads from any std::istream and writes to any
// std::ostream, which lets the automated tests drive the whole menu
// with a scripted string instead of a keyboard.
// =====================================================================
class ConsoleApp {
public:
    // echoInput = true prints every line that was read (useful when the
    // input comes from a file, so the transcript stays readable).
    ConsoleApp(std::istream& in, std::ostream& out, bool echoInput = false);

    void run();

private:
    // Main menu actions
    void chooseMeal();
    void customizeMeal();
    void selectPaymentMethod();
    void confirmOrder();
    void displayOrderDetails() const;
    void trackOrder();
    void startNewOrder();

    // Helpers
    void printBanner() const;
    void printMainMenu() const;
    void payAndReport();
    std::string readLine(const std::string& prompt);
    int readMenuChoice(const std::string& prompt, int min, int max);
    double readAmount(const std::string& prompt);

    std::istream& in_;
    std::ostream& out_;
    bool echoInput_;

    std::string customerName_;
    int nextOrderId_;

    // Built step by step before the order is confirmed:
    std::unique_ptr<Meal> meal_;
    std::unique_ptr<PaymentStrategy> selectedPayment_;

    // Created when the order is confirmed (meal and payment move into it):
    std::unique_ptr<Order> order_;
    std::shared_ptr<CustomerObserver> customerObserver_;
    std::shared_ptr<KitchenObserver> kitchenObserver_;
};

#endif  // CONSOLE_APP_H
