// Automated tests for the Online Food Ordering System.
// Each TEST_CASE name starts with an ID (T01, T02, ...) that is used in
// docs/TESTING_REPORT.md.

#include <memory>
#include <sstream>
#include <string>

#include "Burger.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "CheeseDecorator.h"
#include "ConsoleApp.h"
#include "CustomerObserver.h"
#include "DrinkDecorator.h"
#include "KitchenObserver.h"
#include "Order.h"
#include "Pizza.h"
#include "SauceDecorator.h"
#include "TestFramework.h"
#include "WalletPayment.h"

namespace {

// Creates an order that is already paid in cash, ready for state tests.
std::unique_ptr<Order> makePaidOrder(int id = 1) {
    auto order = std::make_unique<Order>(id, std::make_unique<Burger>());
    order->setPaymentStrategy(std::make_unique<CashPayment>());
    order->processPayment();
    return order;
}

}  // namespace

// =====================================================================
// Decorator pattern
// =====================================================================

TEST_CASE(burgerCreation, "T01 Decorator: Burger creation (description and base price)") {
    Burger burger;
    CHECK_EQ(burger.getDescription(), std::string("Burger"));
    CHECK_NEAR(burger.getPrice(), 8.50);
    CHECK_EQ(burger.getPriceBreakdown().size(), static_cast<std::size_t>(1));
}

TEST_CASE(pizzaCreation, "T02 Decorator: Pizza creation (description and base price)") {
    Pizza pizza;
    CHECK_EQ(pizza.getDescription(), std::string("Pizza"));
    CHECK_NEAR(pizza.getPrice(), 10.00);
    CHECK_EQ(pizza.getPriceBreakdown().size(), static_cast<std::size_t>(1));
}

TEST_CASE(oneDecorator, "T03 Decorator: adding one decorator (Burger + Cheese)") {
    auto meal = std::make_unique<CheeseDecorator>(std::make_unique<Burger>());
    CHECK_EQ(meal->getDescription(), std::string("Burger + Extra Cheese"));
    CHECK_NEAR(meal->getPrice(), 10.00);  // 8.50 + 1.50
}

TEST_CASE(eachDecoratorPrice, "T04 Decorator: each decorator adds its own name and price") {
    CHECK_NEAR(SauceDecorator(std::make_unique<Pizza>()).getPrice(), 10.75);  // 10.00 + 0.75
    CHECK_NEAR(DrinkDecorator(std::make_unique<Pizza>()).getPrice(), 12.00);  // 10.00 + 2.00
    CHECK_EQ(SauceDecorator(std::make_unique<Pizza>()).getDescription(), std::string("Pizza + Extra Sauce"));
    CHECK_EQ(DrinkDecorator(std::make_unique<Pizza>()).getDescription(), std::string("Pizza + Drink"));
}

TEST_CASE(multipleDecorators, "T05 Decorator: combining Cheese + Sauce + Drink on a Pizza") {
    std::unique_ptr<Meal> meal = std::make_unique<Pizza>();
    meal = std::make_unique<CheeseDecorator>(std::move(meal));
    meal = std::make_unique<SauceDecorator>(std::move(meal));
    meal = std::make_unique<DrinkDecorator>(std::move(meal));

    CHECK_EQ(meal->getDescription(), std::string("Pizza + Extra Cheese + Extra Sauce + Drink"));
    CHECK_NEAR(meal->getPrice(), 14.25);  // 10.00 + 1.50 + 0.75 + 2.00

    const auto lines = meal->getPriceBreakdown();
    CHECK_EQ(lines.size(), static_cast<std::size_t>(4));
    CHECK_EQ(lines[0].item, std::string("Pizza"));
    CHECK_EQ(lines[1].item, std::string("Extra Cheese"));
    CHECK_EQ(lines[2].item, std::string("Extra Sauce"));
    CHECK_EQ(lines[3].item, std::string("Drink"));
}

TEST_CASE(sameExtraTwice, "T06 Decorator edge case: adding the same extra twice (double cheese)") {
    std::unique_ptr<Meal> meal = std::make_unique<Burger>();
    meal = std::make_unique<CheeseDecorator>(std::move(meal));
    meal = std::make_unique<CheeseDecorator>(std::move(meal));
    CHECK_EQ(meal->getDescription(), std::string("Burger + Extra Cheese + Extra Cheese"));
    CHECK_NEAR(meal->getPrice(), 11.50);  // 8.50 + 1.50 + 1.50
    CHECK_EQ(meal->getPriceBreakdown().size(), static_cast<std::size_t>(3));
}

TEST_CASE(breakdownSumsToTotal, "T07 Decorator: itemised breakdown always sums to the total price") {
    std::unique_ptr<Meal> meal = std::make_unique<Burger>();
    meal = std::make_unique<DrinkDecorator>(std::move(meal));
    meal = std::make_unique<SauceDecorator>(std::move(meal));
    meal = std::make_unique<SauceDecorator>(std::move(meal));
    double sum = 0.0;
    for (const PriceLine& line : meal->getPriceBreakdown()) {
        sum += line.price;
    }
    CHECK_NEAR(sum, meal->getPrice());
    CHECK_NEAR(meal->getPrice(), 12.00);  // 8.50 + 2.00 + 0.75 + 0.75
}

TEST_CASE(nullDecoratorRejected, "T08 Decorator edge case: wrapping a null meal throws invalid_argument") {
    CHECK_THROWS_AS(CheeseDecorator(nullptr), std::invalid_argument);
}

TEST_CASE(orderTotalPrice, "T09 Order: total price equals the decorated meal price") {
    std::unique_ptr<Meal> meal = std::make_unique<Burger>();
    meal = std::make_unique<CheeseDecorator>(std::move(meal));
    meal = std::make_unique<DrinkDecorator>(std::move(meal));
    Order order(1, std::move(meal));
    CHECK_NEAR(order.getTotalPrice(), 12.00);  // 8.50 + 1.50 + 2.00
    CHECK_EQ(order.getMeal().getDescription(), std::string("Burger + Extra Cheese + Drink"));
}

TEST_CASE(nullMealOrderRejected, "T10 Order edge case: creating an order without a meal throws") {
    CHECK_THROWS_AS(Order(1, nullptr), std::invalid_argument);
}

// =====================================================================
// Strategy pattern
// =====================================================================

TEST_CASE(cardPayment, "T11 Strategy: card payment succeeds and masks the card number") {
    CardPayment card("4242 4242 4242 1234");
    CHECK_EQ(card.getMethodName(), std::string("Credit/Debit Card"));
    CHECK_EQ(card.getMaskedNumber(), std::string("**** **** **** 1234"));
    const PaymentResult result = card.pay(12.50);
    CHECK(result.success);
    CHECK_CONTAINS(result.message, "$12.50");
    CHECK_CONTAINS(result.message, "1234");
}

TEST_CASE(cardValidation, "T12 Strategy edge case: invalid card numbers are rejected") {
    CHECK_THROWS_AS(CardPayment("1234"), std::invalid_argument);
    CHECK_THROWS_AS(CardPayment("4242abcd42424242"), std::invalid_argument);
    CHECK_THROWS_AS(CardPayment(""), std::invalid_argument);
    CHECK(CardPayment::isValidCardNumber("4242424242424242"));
}

TEST_CASE(cashPayment, "T13 Strategy: cash on delivery payment succeeds") {
    CashPayment cash;
    CHECK_EQ(cash.getMethodName(), std::string("Cash on Delivery"));
    const PaymentResult result = cash.pay(9.25);
    CHECK(result.success);
    CHECK_CONTAINS(result.message, "$9.25");
}

TEST_CASE(walletPaymentSuccess, "T14 Strategy: wallet payment succeeds and deducts the balance") {
    WalletPayment wallet("wallet-test-01", 50.00);
    CHECK_EQ(wallet.getMethodName(), std::string("Digital Wallet"));
    const PaymentResult result = wallet.pay(14.25);
    CHECK(result.success);
    CHECK_NEAR(wallet.getBalance(), 35.75);
    CHECK_CONTAINS(result.message, "$35.75");
}

TEST_CASE(walletInsufficient, "T15 Strategy edge case: wallet with insufficient balance fails safely") {
    WalletPayment wallet("wallet-test-01", 5.00);
    const PaymentResult result = wallet.pay(8.50);
    CHECK(!result.success);
    CHECK_CONTAINS(result.message, "Insufficient");
    CHECK_NEAR(wallet.getBalance(), 5.00);  // unchanged
}

TEST_CASE(walletValidation, "T16 Strategy edge case: wallet requires an ID and a non-negative balance") {
    CHECK_THROWS_AS(WalletPayment("", 10.0), std::invalid_argument);
    CHECK_THROWS_AS(WalletPayment("W-1", -1.0), std::invalid_argument);
}

TEST_CASE(orderUsesAnyStrategy, "T17 Strategy: Order works with every strategy through the same interface") {
    Order cardOrder(1, std::make_unique<Burger>());
    cardOrder.setPaymentStrategy(std::make_unique<CardPayment>("4242424242424242"));
    CHECK(cardOrder.processPayment().success);
    CHECK_EQ(cardOrder.getPaymentMethodName(), std::string("Credit/Debit Card"));

    Order cashOrder(2, std::make_unique<Burger>());
    cashOrder.setPaymentStrategy(std::make_unique<CashPayment>());
    CHECK(cashOrder.processPayment().success);
    CHECK_EQ(cashOrder.getPaymentMethodName(), std::string("Cash on Delivery"));

    Order walletOrder(3, std::make_unique<Burger>());
    walletOrder.setPaymentStrategy(std::make_unique<WalletPayment>("W-1", 100.0));
    CHECK(walletOrder.processPayment().success);
    CHECK_EQ(walletOrder.getPaymentMethodName(), std::string("Digital Wallet"));
}

TEST_CASE(switchStrategyBeforePaying, "T18 Strategy: switching the payment method before paying") {
    Order order(1, std::make_unique<Pizza>());
    order.setPaymentStrategy(std::make_unique<CashPayment>());
    order.setPaymentStrategy(std::make_unique<CardPayment>("4242424242424242"));  // replaces cash
    CHECK_EQ(order.getPaymentMethodName(), std::string("Credit/Debit Card"));
    CHECK(order.processPayment().success);
}

TEST_CASE(payTwiceRejected, "T19 Strategy edge case: paying twice is rejected and charges only once") {
    auto wallet = std::make_unique<WalletPayment>("W-1", 20.00);
    WalletPayment* walletView = wallet.get();  // non-owning pointer, only for checking the balance
    Order order(1, std::make_unique<Burger>());
    order.setPaymentStrategy(std::move(wallet));

    CHECK(order.processPayment().success);
    CHECK_NEAR(walletView->getBalance(), 11.50);  // 20.00 - 8.50
    CHECK_THROWS_AS(order.processPayment(), std::logic_error);
    CHECK_NEAR(walletView->getBalance(), 11.50);  // NOT charged again
    CHECK(order.isPaid());
}

TEST_CASE(payWithoutStrategy, "T20 Strategy edge case: paying without a payment method throws") {
    Order order(1, std::make_unique<Burger>());
    CHECK(!order.hasPaymentStrategy());
    CHECK_THROWS_AS(order.processPayment(), std::logic_error);
    CHECK(!order.isPaid());
}

TEST_CASE(changeStrategyAfterPaid, "T21 Strategy edge case: changing the payment method after paying throws") {
    auto order = makePaidOrder();
    CHECK_THROWS_AS(order->setPaymentStrategy(std::make_unique<CashPayment>()), std::logic_error);
    CHECK_THROWS_AS(order->setPaymentStrategy(nullptr), std::invalid_argument);
}

TEST_CASE(retryAfterFailedPayment, "T22 Strategy: failed payment can be retried with another method") {
    Order order(1, std::make_unique<Pizza>());
    order.setPaymentStrategy(std::make_unique<WalletPayment>("W-1", 1.00));
    CHECK(!order.processPayment().success);
    CHECK(!order.isPaid());
    order.setPaymentStrategy(std::make_unique<CashPayment>());
    CHECK(order.processPayment().success);
    CHECK(order.isPaid());
}

// =====================================================================
// State pattern
// =====================================================================

TEST_CASE(initialState, "T23 State: a new order starts in 'Placed'") {
    Order order(1, std::make_unique<Burger>());
    CHECK_EQ(order.getStatus(), std::string("Placed"));
    CHECK(!order.isDelivered());
}

TEST_CASE(fullLifecycle, "T24 State: successful transitions Placed -> Preparing -> Out for Delivery -> Delivered") {
    auto order = makePaidOrder();
    order->startPreparing();
    CHECK_EQ(order->getStatus(), std::string("Preparing"));
    order->dispatch();
    CHECK_EQ(order->getStatus(), std::string("Out for Delivery"));
    order->deliver();
    CHECK_EQ(order->getStatus(), std::string("Delivered"));
    CHECK(order->isDelivered());
}

TEST_CASE(prepareUnpaidRejected, "T25 State edge case: cannot start preparing before payment") {
    Order order(1, std::make_unique<Burger>());
    CHECK_THROWS_AS(order.startPreparing(), InvalidStateTransition);
    CHECK_EQ(order.getStatus(), std::string("Placed"));
}

TEST_CASE(deliverBeforePreparation, "T26 State edge case: delivering before preparation is rejected") {
    auto order = makePaidOrder();
    CHECK_THROWS_AS(order->deliver(), InvalidStateTransition);   // Placed -> Delivered
    CHECK_THROWS_AS(order->dispatch(), InvalidStateTransition);  // Placed -> Out for Delivery
    CHECK_EQ(order->getStatus(), std::string("Placed"));
}

TEST_CASE(skipAndBackwardRejected, "T27 State edge case: skipping a step or going backwards is rejected") {
    auto order = makePaidOrder();
    order->startPreparing();
    CHECK_THROWS_AS(order->deliver(), InvalidStateTransition);         // skip Out for Delivery
    CHECK_THROWS_AS(order->startPreparing(), InvalidStateTransition);  // repeat the same step
    order->dispatch();
    CHECK_THROWS_AS(order->startPreparing(), InvalidStateTransition);  // go backwards
    CHECK_EQ(order->getStatus(), std::string("Out for Delivery"));
}

TEST_CASE(trackDeliveredRejected, "T28 State edge case: tracking an already delivered order is rejected") {
    auto order = makePaidOrder();
    order->startPreparing();
    order->dispatch();
    order->deliver();
    CHECK_THROWS_AS(order->startPreparing(), InvalidStateTransition);
    CHECK_THROWS_AS(order->dispatch(), InvalidStateTransition);
    CHECK_THROWS_AS(order->deliver(), InvalidStateTransition);
    CHECK_EQ(order->getStatus(), std::string("Delivered"));
}

TEST_CASE(rejectionMessage, "T29 State: rejection message explains the current status and next step") {
    auto order = makePaidOrder();
    try {
        order->deliver();
        CHECK(false);  // must not reach this line
    } catch (const InvalidStateTransition& error) {
        CHECK_CONTAINS(error.what(), "Placed");
        CHECK_CONTAINS(error.what(), "Preparing");
    }
}

// =====================================================================
// Observer pattern
// =====================================================================

TEST_CASE(customerNotifications, "T30 Observer: customer receives every status change") {
    std::ostringstream screen;
    auto customer = std::make_shared<CustomerObserver>("Demo Customer", screen);
    auto order = makePaidOrder(1001);
    order->attach(customer);

    order->startPreparing();
    order->dispatch();
    order->deliver();

    const auto& messages = customer->getNotifications();
    CHECK_EQ(messages.size(), static_cast<std::size_t>(3));
    CHECK_CONTAINS(messages[0], "'Preparing'");
    CHECK_CONTAINS(messages[1], "'Out for Delivery'");
    CHECK_CONTAINS(messages[2], "'Delivered'");
    CHECK_CONTAINS(messages[0], "Demo Customer");
    CHECK_CONTAINS(messages[0], "#1001");
    CHECK_CONTAINS(screen.str(), "[Notification -> Customer]");
}

TEST_CASE(kitchenNotifications, "T31 Observer: kitchen receives every status change with old and new status") {
    std::ostringstream screen;
    auto kitchen = std::make_shared<KitchenObserver>(screen);
    auto order = makePaidOrder(7);
    order->attach(kitchen);

    order->startPreparing();
    order->dispatch();
    order->deliver();

    const auto& messages = kitchen->getNotifications();
    CHECK_EQ(messages.size(), static_cast<std::size_t>(3));
    CHECK_CONTAINS(messages[0], "from 'Placed' to 'Preparing'");
    CHECK_CONTAINS(messages[1], "from 'Preparing' to 'Out for Delivery'");
    CHECK_CONTAINS(messages[2], "from 'Out for Delivery' to 'Delivered'");
    CHECK_CONTAINS(screen.str(), "[Notification -> Kitchen ]");
}

TEST_CASE(bothObserversNotified, "T32 Observer: customer and kitchen are both notified on one transition") {
    std::ostringstream screen;
    auto customer = std::make_shared<CustomerObserver>("Sara", screen);
    auto kitchen = std::make_shared<KitchenObserver>(screen);
    auto order = makePaidOrder();
    order->attach(customer);
    order->attach(kitchen);
    CHECK_EQ(order->getObserverCount(), static_cast<std::size_t>(2));

    order->startPreparing();
    CHECK_EQ(customer->getNotifications().size(), static_cast<std::size_t>(1));
    CHECK_EQ(kitchen->getNotifications().size(), static_cast<std::size_t>(1));
}

TEST_CASE(noNotificationOnRejected, "T33 Observer: no notification is sent for a rejected transition") {
    std::ostringstream screen;
    auto customer = std::make_shared<CustomerObserver>("Demo Customer", screen);
    auto kitchen = std::make_shared<KitchenObserver>(screen);
    Order order(1, std::make_unique<Burger>());  // NOT paid
    order.attach(customer);
    order.attach(kitchen);

    CHECK_THROWS_AS(order.deliver(), InvalidStateTransition);
    CHECK_THROWS_AS(order.startPreparing(), InvalidStateTransition);  // unpaid
    CHECK(customer->getNotifications().empty());
    CHECK(kitchen->getNotifications().empty());
    CHECK(screen.str().empty());
}

TEST_CASE(detachObserver, "T34 Observer: a detached observer stops receiving notifications") {
    std::ostringstream screen;
    auto customer = std::make_shared<CustomerObserver>("Demo Customer", screen);
    auto kitchen = std::make_shared<KitchenObserver>(screen);
    auto order = makePaidOrder();
    order->attach(customer);
    order->attach(kitchen);

    order->startPreparing();
    order->detach(kitchen);
    order->dispatch();

    CHECK_EQ(customer->getNotifications().size(), static_cast<std::size_t>(2));
    CHECK_EQ(kitchen->getNotifications().size(), static_cast<std::size_t>(1));
}

TEST_CASE(attachValidation, "T35 Observer edge case: null observer rejected, duplicate attach ignored") {
    std::ostringstream screen;
    auto kitchen = std::make_shared<KitchenObserver>(screen);
    Order order(1, std::make_unique<Burger>());
    CHECK_THROWS_AS(order.attach(nullptr), std::invalid_argument);
    order.attach(kitchen);
    order.attach(kitchen);
    CHECK_EQ(order.getObserverCount(), static_cast<std::size_t>(1));
}

// =====================================================================
// Integration of all four patterns
// =====================================================================

TEST_CASE(fullIntegration, "T36 Integration: Decorator + Strategy + State + Observer in one order") {
    std::ostringstream screen;

    // Decorator: Pizza + Cheese + Sauce + Drink = $14.25
    std::unique_ptr<Meal> meal = std::make_unique<Pizza>();
    meal = std::make_unique<CheeseDecorator>(std::move(meal));
    meal = std::make_unique<SauceDecorator>(std::move(meal));
    meal = std::make_unique<DrinkDecorator>(std::move(meal));

    Order order(2001, std::move(meal));

    // Observer
    auto customer = std::make_shared<CustomerObserver>("Demo Customer", screen);
    auto kitchen = std::make_shared<KitchenObserver>(screen);
    order.attach(customer);
    order.attach(kitchen);

    // Strategy: wallet with $20.00
    auto wallet = std::make_unique<WalletPayment>("01000000000", 20.00);
    WalletPayment* walletView = wallet.get();
    order.setPaymentStrategy(std::move(wallet));
    const PaymentResult result = order.processPayment();
    CHECK(result.success);
    CHECK_NEAR(walletView->getBalance(), 5.75);  // 20.00 - 14.25

    // State
    order.startPreparing();
    order.dispatch();
    order.deliver();
    CHECK(order.isDelivered());

    CHECK_EQ(customer->getNotifications().size(), static_cast<std::size_t>(3));
    CHECK_EQ(kitchen->getNotifications().size(), static_cast<std::size_t>(3));

    std::ostringstream details;
    order.displayDetails(details);
    CHECK_CONTAINS(details.str(), "Pizza + Extra Cheese + Extra Sauce + Drink");
    CHECK_CONTAINS(details.str(), "$14.25");
    CHECK_CONTAINS(details.str(), "Digital Wallet");
    CHECK_CONTAINS(details.str(), "PAID");
    CHECK_CONTAINS(details.str(), "Delivered");
    CHECK_CONTAINS(details.str(), "Customer (Demo Customer), Kitchen");
}

// =====================================================================
// Console application (menu) tests - scripted input, captured output
// =====================================================================

TEST_CASE(consoleInvalidMenuOption, "T37 Console edge case: invalid menu options are rejected and re-asked") {
    std::istringstream input("Demo Customer\n9\nabc\n\n-1\n0\n");
    std::ostringstream output;
    ConsoleApp app(input, output);
    app.run();
    CHECK_CONTAINS(output.str(), "Invalid option \"9\"");
    CHECK_CONTAINS(output.str(), "Invalid option \"abc\"");
    CHECK_CONTAINS(output.str(), "Invalid option \"\"");
    CHECK_CONTAINS(output.str(), "Invalid option \"-1\"");
    CHECK_CONTAINS(output.str(), "Goodbye!");
}

TEST_CASE(consoleFullJourney, "T38 Console integration: full customer journey through the menus") {
    // name, choose Burger, add Cheese x2 + Drink, pay cash, confirm, confirm again (duplicate),
    // track: deliver too early, then Preparing, Out for Delivery, Delivered, Delivered again,
    // back, display details, exit.
    std::istringstream input(
        "Demo Customer\n"
        "1\n1\n"
        "2\n1\n1\n3\n4\n"
        "3\n2\n"
        "4\n"
        "4\n"
        "6\n3\n1\n2\n3\n3\n0\n"
        "5\n"
        "0\n");
    std::ostringstream output;
    ConsoleApp app(input, output);
    app.run();
    const std::string text = output.str();

    CHECK_CONTAINS(text, "Burger + Extra Cheese + Extra Cheese + Drink");
    CHECK_CONTAINS(text, "$13.50");  // 8.50 + 1.50 + 1.50 + 2.00
    CHECK_CONTAINS(text, "[Payment OK]");
    CHECK_CONTAINS(text, "Duplicate payment rejected");
    CHECK_CONTAINS(text, "[Rejected] Invalid transition: cannot mark as delivered an order whose status is 'Placed'");
    CHECK_CONTAINS(text, "[Notification -> Customer] Hi Demo Customer, your order #1001");
    CHECK_CONTAINS(text, "[Notification -> Kitchen ] Order #1001");
    CHECK_CONTAINS(text, "from 'Out for Delivery' to 'Delivered'");
    CHECK_CONTAINS(text, "cannot mark as delivered an order whose status is 'Delivered'");
    CHECK_CONTAINS(text, "Order status   : Delivered");
}

TEST_CASE(consoleMenuGuards, "T39 Console edge cases: actions in the wrong order are refused politely") {
    // customize before choosing, confirm without meal, track without order,
    // choose Pizza, confirm without payment, then exit.
    std::istringstream input("Ali\n2\n4\n6\n1\n2\n4\n0\n");
    std::ostringstream output;
    ConsoleApp app(input, output);
    app.run();
    const std::string text = output.str();
    CHECK_CONTAINS(text, "Please choose a meal first");
    CHECK_CONTAINS(text, "There is no confirmed order to track");
    CHECK_CONTAINS(text, "Please select a payment method first");
}

TEST_CASE(consoleWalletFailureRetry, "T40 Console: failed wallet payment, then retry with card") {
    std::istringstream input(
        "Demo Customer\n"
        "1\n2\n"                     // Pizza $10.00
        "3\n3\nW-77\n5\n"           // wallet with only $5.00
        "4\n"                        // confirm -> payment fails
        "6\n1\n0\n"                  // preparing rejected (unpaid)
        "3\n1\n1234\n"               // invalid card number
        "3\n1\n4242424242424242\n"   // valid card
        "4\n"                        // retry payment -> OK
        "0\n");
    std::ostringstream output;
    ConsoleApp app(input, output);
    app.run();
    const std::string text = output.str();
    CHECK_CONTAINS(text, "[Payment FAILED] Insufficient wallet balance");
    CHECK_CONTAINS(text, "cannot start preparing because the payment has not been completed");
    CHECK_CONTAINS(text, "Invalid card number");
    CHECK_CONTAINS(text, "[Payment OK] Card **** **** **** 4242 was charged $10.00");
}

TEST_CASE(consoleInputEnds, "T41 Console edge case: unexpected end of input closes the app gracefully") {
    std::istringstream input("Demo Customer\n1\n");
    std::ostringstream output;
    ConsoleApp app(input, output);
    app.run();  // must return normally, not throw or loop forever
    CHECK_CONTAINS(output.str(), "Input ended");
}


int main() {
    return testing::runAllTests();
}
