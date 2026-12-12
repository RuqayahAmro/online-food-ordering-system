#include "ConsoleApp.h"

#include <cctype>
#include <stdexcept>
#include <utility>

#include "Burger.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "CheeseDecorator.h"
#include "DrinkDecorator.h"
#include "Formatting.h"
#include "Pizza.h"
#include "SauceDecorator.h"
#include "WalletPayment.h"

namespace {

// Thrown when the input stream ends (e.g. Ctrl+D / Ctrl+Z or end of a script).
class InputClosedError : public std::runtime_error {
public:
    InputClosedError() : std::runtime_error("Input stream closed.") {}
};

// Removes spaces, tabs and Windows '\r' characters from both ends.
std::string trim(const std::string& text) {
    const char* whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

// Accepts only plain non-negative whole numbers such as "3".
bool parseInt(const std::string& text, int& value) {
    if (text.empty() || text.size() > 9) {
        return false;
    }
    for (const char ch : text) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    value = std::stoi(text);
    return true;
}

}  // namespace

ConsoleApp::ConsoleApp(std::istream& in, std::ostream& out, bool echoInput)
    : in_(in), out_(out), echoInput_(echoInput), customerName_("Guest"), nextOrderId_(1001) {}

// ------------------------------------------------------------------
// Main loop
// ------------------------------------------------------------------
void ConsoleApp::run() {
    printBanner();
    try {
        const std::string name = readLine("Please enter your name: ");
        if (!name.empty()) {
            customerName_ = name;
        }
        out_ << "Hello, " << customerName_ << "! Let's build your order.\n";

        bool running = true;
        while (running) {
            printMainMenu();
            const int choice = readMenuChoice("Select an option: ", 0, 7);
            switch (choice) {  // a simple menu dispatch, not order-state logic
                case 1: chooseMeal(); break;
                case 2: customizeMeal(); break;
                case 3: selectPaymentMethod(); break;
                case 4: confirmOrder(); break;
                case 5: displayOrderDetails(); break;
                case 6: trackOrder(); break;
                case 7: startNewOrder(); break;
                default: running = false; break;  // 0 = Exit
            }
        }
        out_ << "\nThank you for using the Online Food Ordering System. Goodbye!\n";
    } catch (const InputClosedError&) {
        out_ << "\n\nInput ended. Closing the application. Goodbye!\n";
    }
}

void ConsoleApp::printBanner() const {
    out_ << "==================================================\n";
    out_ << "     Welcome to Online Food Ordering System\n";
    out_ << "==================================================\n";
}

void ConsoleApp::printMainMenu() const {
    out_ << "\n================ MAIN MENU ================\n";
    if (order_) {
        out_ << "Current order: #" << order_->getId() << " | " << order_->getMeal().getDescription()
             << " | Status: " << order_->getStatus() << " | " << (order_->isPaid() ? "PAID" : "NOT PAID")
             << '\n';
    } else if (meal_) {
        out_ << "Meal in progress: " << meal_->getDescription() << " | Subtotal: "
             << formatMoney(meal_->getPrice()) << " | Payment: "
             << (selectedPayment_ ? selectedPayment_->getMethodName() : "not selected") << '\n';
    } else {
        out_ << "No meal selected yet.\n";
    }
    out_ << "  1. Choose Meal\n"
         << "  2. Customize Meal\n"
         << "  3. Select Payment Method\n"
         << "  4. Confirm Order (and pay)\n"
         << "  5. Display Order Details\n"
         << "  6. Track Order\n"
         << "  7. Start a New Order\n"
         << "  0. Exit\n";
}

// ------------------------------------------------------------------
// 1. Choose meal
// ------------------------------------------------------------------
void ConsoleApp::chooseMeal() {
    if (order_) {
        out_ << "  [!] Order #" << order_->getId()
             << " is already confirmed. Use option 7 to start a new order.\n";
        return;
    }
    out_ << "\n--- Choose Meal ---\n"
         << "  1. Burger (" << formatMoney(Burger::kBasePrice) << ")\n"
         << "  2. Pizza  (" << formatMoney(Pizza::kBasePrice) << ")\n"
         << "  0. Back\n";
    const int choice = readMenuChoice("Your choice: ", 0, 2);
    if (choice == 0) {
        return;
    }
    if (meal_) {
        out_ << "  Note: your previous meal and its extras were replaced.\n";
    }
    if (choice == 1) {
        meal_ = std::make_unique<Burger>();
    } else {
        meal_ = std::make_unique<Pizza>();
    }
    out_ << "  Selected: " << meal_->getDescription() << " - " << formatMoney(meal_->getPrice()) << '\n';
}

// ------------------------------------------------------------------
// 2. Customize meal (Decorator pattern in action)
// ------------------------------------------------------------------
void ConsoleApp::customizeMeal() {
    if (order_) {
        out_ << "  [!] Order #" << order_->getId()
             << " is already confirmed and cannot be customized. Use option 7 for a new order.\n";
        return;
    }
    if (!meal_) {
        out_ << "  [!] Please choose a meal first (option 1).\n";
        return;
    }

    bool customizing = true;
    while (customizing) {
        out_ << "\n--- Customize Meal ---\n"
             << "Current: " << meal_->getDescription() << " | Subtotal: " << formatMoney(meal_->getPrice())
             << '\n'
             << "  1. Add Cheese (+" << formatMoney(CheeseDecorator::kPrice) << ")\n"
             << "  2. Add Sauce  (+" << formatMoney(SauceDecorator::kPrice) << ")\n"
             << "  3. Add Drink  (+" << formatMoney(DrinkDecorator::kPrice) << ")\n"
             << "  4. Finish Customization\n";
        const int choice = readMenuChoice("Your choice: ", 1, 4);

        // Each extra WRAPS the current meal in a new decorator object.
        if (choice == 1) {
            meal_ = std::make_unique<CheeseDecorator>(std::move(meal_));
            out_ << "  Added " << CheeseDecorator::kName << ".\n";
        } else if (choice == 2) {
            meal_ = std::make_unique<SauceDecorator>(std::move(meal_));
            out_ << "  Added " << SauceDecorator::kName << ".\n";
        } else if (choice == 3) {
            meal_ = std::make_unique<DrinkDecorator>(std::move(meal_));
            out_ << "  Added " << DrinkDecorator::kName << ".\n";
        } else {
            customizing = false;
        }
    }
    out_ << "  Customization finished: " << meal_->getDescription() << " = "
         << formatMoney(meal_->getPrice()) << '\n';
}

// ------------------------------------------------------------------
// 3. Select payment method (Strategy pattern in action)
// ------------------------------------------------------------------
void ConsoleApp::selectPaymentMethod() {
    if (order_ && order_->isPaid()) {
        out_ << "  [!] Order #" << order_->getId()
             << " is already paid. The payment method can no longer be changed.\n";
        return;
    }
    out_ << "\n--- Select Payment Method ---\n"
         << "  1. Credit/Debit Card\n"
         << "  2. Cash on Delivery\n"
         << "  3. Digital Wallet\n"
         << "  0. Back\n";
    const int choice = readMenuChoice("Your choice: ", 0, 3);
    if (choice == 0) {
        return;
    }

    std::unique_ptr<PaymentStrategy> strategy;
    try {
        if (choice == 1) {
            const std::string number = readLine("Enter a 16-digit card number (simulated, e.g. 4242424242424242): ");
            strategy = std::make_unique<CardPayment>(number);
        } else if (choice == 2) {
            strategy = std::make_unique<CashPayment>();
        } else {
            const std::string walletId = readLine("Enter your wallet ID or phone number: ");
            const double balance = readAmount("Enter the wallet balance for this simulation: ");
            strategy = std::make_unique<WalletPayment>(walletId, balance);
        }
    } catch (const std::invalid_argument& error) {
        out_ << "  [!] " << error.what() << " Payment method not changed.\n";
        return;
    }

    out_ << "  Payment method selected: " << strategy->getMethodName() << '\n';
    if (order_) {
        order_->setPaymentStrategy(std::move(strategy));  // retry after a failed payment
        out_ << "  Use option 4 to retry the payment for order #" << order_->getId() << ".\n";
    } else {
        selectedPayment_ = std::move(strategy);
    }
}

// ------------------------------------------------------------------
// 4. Confirm order: creates the Order, attaches observers and pays
// ------------------------------------------------------------------
void ConsoleApp::confirmOrder() {
    if (order_) {
        if (order_->isPaid()) {
            // Demonstrates the duplicate-payment guard inside Order.
            try {
                order_->processPayment();
            } catch (const std::logic_error& error) {
                out_ << "  [!] " << error.what() << '\n';
            }
            return;
        }
        payAndReport();  // retry with the (possibly new) payment method
        return;
    }
    if (!meal_) {
        out_ << "  [!] Please choose a meal first (option 1).\n";
        return;
    }
    if (!selectedPayment_) {
        out_ << "  [!] Please select a payment method first (option 3).\n";
        return;
    }

    order_ = std::make_unique<Order>(nextOrderId_++, std::move(meal_));
    order_->setPaymentStrategy(std::move(selectedPayment_));

    customerObserver_ = std::make_shared<CustomerObserver>(customerName_, out_);
    kitchenObserver_ = std::make_shared<KitchenObserver>(out_);
    order_->attach(customerObserver_);
    order_->attach(kitchenObserver_);

    out_ << "  Order #" << order_->getId() << " created for " << customerName_ << ": "
         << order_->getMeal().getDescription() << " | Total: " << formatMoney(order_->getTotalPrice())
         << " | Status: " << order_->getStatus() << '\n';
    out_ << "  Subscribed to status updates: Customer and Kitchen.\n";
    payAndReport();
}

void ConsoleApp::payAndReport() {
    out_ << "  Processing payment of " << formatMoney(order_->getTotalPrice()) << " via "
         << order_->getPaymentMethodName() << "...\n";
    const PaymentResult result = order_->processPayment();
    if (result.success) {
        out_ << "  [Payment OK] " << result.message << '\n';
        out_ << "  Order #" << order_->getId() << " is placed and paid. Use option 6 to track it.\n";
    } else {
        out_ << "  [Payment FAILED] " << result.message << '\n';
        out_ << "  Select another payment method (option 3) and confirm again (option 4).\n";
    }
}

// ------------------------------------------------------------------
// 5. Display order details
// ------------------------------------------------------------------
void ConsoleApp::displayOrderDetails() const {
    if (order_) {
        order_->displayDetails(out_);
        return;
    }
    if (!meal_) {
        out_ << "  [!] Nothing to display yet. Choose a meal first (option 1).\n";
        return;
    }
    out_ << "\n------------- ORDER PREVIEW (not confirmed) -------------\n";
    out_ << "Meal           : " << meal_->getDescription() << '\n';
    const std::vector<PriceLine> lines = meal_->getPriceBreakdown();
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const std::string label = (i == 0 ? "" : "+ ") + lines[i].item;
        out_ << "    " << padRight(label, 26) << padLeft(formatMoney(lines[i].price), 10) << '\n';
    }
    out_ << "    " << std::string(36, '-') << '\n';
    out_ << "    " << padRight("TOTAL", 26) << padLeft(formatMoney(meal_->getPrice()), 10) << '\n';
    out_ << "Payment method : " << (selectedPayment_ ? selectedPayment_->getMethodName() : "Not selected")
         << '\n';
    out_ << "Order status   : Not confirmed yet (use option 4)\n";
    out_ << "--------------------------------------------------------\n";
}

// ------------------------------------------------------------------
// 6. Track order (State + Observer patterns in action)
// ------------------------------------------------------------------
void ConsoleApp::trackOrder() {
    if (!order_) {
        out_ << "  [!] There is no confirmed order to track. Confirm an order first (option 4).\n";
        return;
    }

    bool tracking = true;
    while (tracking) {
        out_ << "\n--- Track Order #" << order_->getId() << " ---\n"
             << "Current status: " << order_->getStatus() << '\n'
             << order_->getNextStep() << '\n'
             << "  1. Move to Preparing\n"
             << "  2. Move to Out for Delivery\n"
             << "  3. Move to Delivered\n"
             << "  0. Back to main menu\n";
        const int choice = readMenuChoice("Your choice: ", 0, 3);
        if (choice == 0) {
            tracking = false;
            continue;
        }
        try {
            if (choice == 1) {
                order_->startPreparing();
            } else if (choice == 2) {
                order_->dispatch();
            } else {
                order_->deliver();
            }
            out_ << "  Status updated successfully. Current status: " << order_->getStatus() << '\n';
        } catch (const InvalidStateTransition& error) {
            out_ << "  [Rejected] " << error.what() << '\n';
        }
    }
}

// ------------------------------------------------------------------
// 7. Start a new order
// ------------------------------------------------------------------
void ConsoleApp::startNewOrder() {
    if (order_ && !order_->isDelivered()) {
        out_ << "  Order #" << order_->getId() << " is still '" << order_->getStatus()
             << "'. Start a new order anyway?\n  1. Yes\n  2. No\n";
        if (readMenuChoice("Your choice: ", 1, 2) == 2) {
            return;
        }
    }
    order_.reset();
    meal_.reset();
    selectedPayment_.reset();
    customerObserver_.reset();
    kitchenObserver_.reset();
    out_ << "  Ready for a new order.\n";
}

// ------------------------------------------------------------------
// Input helpers
// ------------------------------------------------------------------
std::string ConsoleApp::readLine(const std::string& prompt) {
    out_ << prompt;
    std::string line;
    if (!std::getline(in_, line)) {
        throw InputClosedError();
    }
    line = trim(line);
    if (echoInput_) {
        out_ << line << '\n';
    }
    return line;
}

int ConsoleApp::readMenuChoice(const std::string& prompt, int min, int max) {
    while (true) {
        const std::string text = readLine(prompt);
        int value = 0;
        if (parseInt(text, value) && value >= min && value <= max) {
            return value;
        }
        out_ << "  [!] Invalid option \"" << text << "\". Please enter a number between " << min
             << " and " << max << ".\n";
    }
}

double ConsoleApp::readAmount(const std::string& prompt) {
    while (true) {
        const std::string text = readLine(prompt);
        try {
            std::size_t used = 0;
            const double value = std::stod(text, &used);
            if (used == text.size() && value >= 0.0) {
                return value;
            }
        } catch (const std::exception&) {
            // invalid_argument / out_of_range: fall through to the message below
        }
        out_ << "  [!] Invalid amount \"" << text << "\". Please enter a non-negative number such as 25.50.\n";
    }
}
