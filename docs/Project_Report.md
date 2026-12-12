# Online Food Ordering System Using Design Patterns

**Project Report**

| | |
|---|---|
| Course | *Design Patterns* |
| Instructor | *DR/Marwa* |
| Team members | *Waleed Abdelhamed - 192200360*, *Ruqayah Amro - 192200367*, *Mariam Ahmed - 192200346*, *Mohamed Samir - 192200355* |
| Language / Standard | C++17 |
| Build system | CMake 3.10+ |
| Date | December 2026 |

---

## Table of Contents

1. Introduction
2. Problem Statement
3. Project Objectives
4. Functional Requirements
5. Non-Functional Requirements
6. System Architecture
7. Decorator Pattern
8. Strategy Pattern
9. State Pattern
10. Observer Pattern
11. Class Responsibilities
12. UML Diagram
13. System Workflow
14. Testing and Results
15. Conclusion

---

## 1. Introduction

Online food ordering is a familiar example of software that must handle change. Customers want to personalise their meals, pay in different ways, and follow their order until it reaches the door. Restaurants, meanwhile, need to know when to start cooking and when an order has left the kitchen. Hard-coding every combination of these features quickly produces large classes full of conditional logic that are difficult to extend and test.

This project implements an Online Food Ordering System in C++17 with both a console application and a local browser UI. It addresses these concerns with four well-known object-oriented design patterns from the "Gang of Four" catalogue: **Decorator**, **Strategy**, **State** and **Observer**. Each pattern is used for one specific, real responsibility. The patterns meet in a single class, `Order`, which shows how independent design patterns can work together in one coherent system.

The system is fully simulated: it has no database or real payment gateway. It includes a console interface and a local browser UI backed by the same C++ domain classes. The focus is on clean object-oriented design, correct use of modern C++ features (smart pointers, virtual destructors, `override`, `const` correctness, exceptions), and verifiable behaviour through automated tests.

## 2. Problem Statement

A naive implementation of a food ordering system runs into four design problems:

1. **Combinatorial explosion of meal classes.** With 2 meals and 3 optional extras that can each be added any number of times, creating a class for every combination (`BurgerWithCheese`, `BurgerWithCheeseAndDrink`, `PizzaWithDoubleCheeseAndSauce`, ...) is impossible to maintain.
2. **Payment logic tightly coupled to the order.** If `Order` contains `if (method == "card") ... else if (method == "cash") ...`, then every new payment method requires modifying and re-testing `Order`.
3. **Complex status logic.** An order passes through Placed, Preparing, Out for Delivery and Delivered. Allowing only valid transitions with flags and `switch` statements spreads fragile conditionals across the code and makes illegal moves (such as delivering an order that was never prepared) easy to introduce by mistake.
4. **Hard-wired notifications.** The customer and the kitchen both need to know when the status changes. If `Order` calls them directly, adding a new subscriber (such as a delivery driver) requires changing `Order`.

The goal is a design in which each of these concerns can change independently.

## 3. Project Objectives

- Build a complete, working C++17 console application for ordering a Burger or a Pizza with optional extras.
- Provide a browser UI served locally by C++ and connected to the same ordering classes.
- Apply the **Decorator** pattern for meal customisation, the **Strategy** pattern for payment, the **State** pattern for the order lifecycle, and the **Observer** pattern for notifications.
- Keep `Order` as the central context that connects all four patterns through interfaces only.
- Use modern C++ correctly: `std::unique_ptr`/`std::shared_ptr` instead of raw `new`/`delete`, virtual destructors, `override`, `const` correctness, and exception handling.
- Separate business logic (`Order` and the pattern classes) from both user interfaces (`ConsoleApp` and the browser server).
- Verify the system with automated tests, including edge cases, and document genuine results.

## 4. Functional Requirements

| ID | Requirement | Implemented by |
|---|---|---|
| FR1 | The customer can choose a Burger ($8.50) or a Pizza ($10.00). | `Burger`, `Pizza`, `ConsoleApp::chooseMeal` |
| FR2 | The customer can add Extra Cheese (+$1.50), Extra Sauce (+$0.75) and a Drink (+$2.00); the console supports repeated extras, while the browser UI offers one selection of each. | Decorators, `ConsoleApp::customizeMeal`, `web/` |
| FR3 | The system shows the meal description, an itemised price for each component, and the total. | `Meal::getPriceBreakdown`, `Order::displayDetails` |
| FR4 | The customer can pay by Credit/Debit Card, Cash on Delivery or Digital Wallet (simulated). | `PaymentStrategy` and its subclasses |
| FR5 | Each payment method shows a confirmation (or failure) message. | `PaymentResult` |
| FR6 | An order cannot be paid twice, and the payment method cannot change after payment. | `Order::processPayment`, `Order::setPaymentStrategy` |
| FR7 | An order moves through Placed → Preparing → Out for Delivery → Delivered. | State classes |
| FR8 | Invalid transitions (skipping, going backwards, tracking a delivered order, preparing an unpaid order) are rejected with a clear message. | `OrderState` defaults, `PlacedState` guard |
| FR9 | The customer and the kitchen are notified automatically after every successful status change. | `CustomerObserver`, `KitchenObserver`, `Order::notifyObservers` |
| FR10 | Invalid menu input is rejected and the user is asked again. | `ConsoleApp::readMenuChoice` |
| FR11 | A customer can create and track an order from a local browser UI. | `FoodOrderingWebServer`, `web/app.js`, `Order` |

## 5. Non-Functional Requirements

| ID | Requirement | How it is met |
|---|---|---|
| NFR1 | **Standard:** C++17, portable, no external libraries | `CMAKE_CXX_STANDARD 17`, extensions off. Verified with GCC 13.3 and Clang 18.1. |
| NFR2 | **Memory safety:** no raw `new`/`delete`, no leaks | Smart pointers only. Tests run cleanly under AddressSanitizer and UndefinedBehaviorSanitizer. |
| NFR3 | **Maintainability:** one class per header/source pair; each class has one responsibility | 22 headers and 21 implementation files (including `main.cpp` and `WebServer.cpp`) |
| NFR4 | **Extensibility:** new meals, extras, payment methods, states or subscribers can be added without modifying `Order` | Order depends only on interfaces (Open/Closed Principle) |
| NFR5 | **Robustness:** invalid input and invalid operations never crash the program | Input validation, exceptions caught at the UI layer, graceful handling of end-of-input |
| NFR6 | **Testability:** core logic testable without a keyboard | `ConsoleApp` and observers accept any `std::istream`/`std::ostream`. 41 automated tests. |
| NFR7 | **Code quality:** compiles without warnings | `-Wall -Wextra -Wpedantic` (and `-Werror` in the verification builds) |
| NFR8 | **Usability:** clear menus, readable prices, helpful error messages | Prices formatted as `$x.xx`, every rejection explains the valid next step |
| NFR9 | **Portability of output:** works in the Windows console | Program output uses ASCII characters only |

## 6. System Architecture

The system has two presentation paths into one shared domain:

```
Console: main.cpp -> ConsoleApp -------------------\
                                                    +--> Order --> four pattern families
Browser: web/index.html + app.js -> HTTP/JSON -> FoodOrderingWebServer --/
```

**Key architectural decisions:**

1. **`Order` depends only on abstractions.** It stores `Meal`, `PaymentStrategy`, `OrderState` and `OrderObserver` through base-class pointers. The only concrete class `Order` names is `PlacedState`, because every order must start in that state.
2. **Ownership is expressed in the types.** Things that belong exclusively to one owner use `std::unique_ptr`: an order's meal, payment method and current state, and a decorator's wrapped meal. Observers are shared between the order and the UI, so they use `std::shared_ptr`.
3. **States decide, the Order acts.** A state method returns the next state (or throws). `Order::changeState` applies it and then notifies observers. This keeps `Order`'s data private and guarantees that notifications happen only after a successful transition.
4. **The interfaces are separated from the logic.** `ConsoleApp` handles terminal input/output, while `FoodOrderingWebServer` handles local HTTP requests and serves the browser assets. Both paths create and operate on the same `Order` and pattern classes.

### Browser UI and running the local server

The browser client is in `web/` (HTML, CSS and JavaScript). `FoodOrderingWebServer` in `src/WebServer.cpp` serves those files and exposes a small local JSON API. The server constructs the same `Burger`/`Pizza`, decorators, payment strategies, observers and `Order` objects used by the console application. The browser currently allows each extra to be selected once; the console still supports repeating decorators. It listens only on `127.0.0.1:8080`; it does not expose a public network service. Orders are held in memory and disappear when the server stops. Payments are simulated.

From the project directory (the one containing `CMakeLists.txt`), build and run it in PowerShell:

```powershell
cmake -S . -B build
cmake --build build
.\build\FoodOrderingWebServer.exe
```

Open `http://127.0.0.1:8080` in a browser and keep the server terminal open. Press `Ctrl+C` in that terminal to stop it. If PowerShell starts in the downloaded parent directory, first run `Set-Location .\OnlineFoodOrderingSystem`.

## 7. Decorator Pattern

**Problem it solves.** Customers can combine any extras with any meal, any number of times. Writing a subclass for every combination is impossible, and putting boolean flags (`hasCheese`, `hasSauce`, ...) in the meal class breaks the Open/Closed Principle and cannot represent "double cheese".

**Why we selected it.** Decorator adds responsibilities to an individual object at runtime by wrapping it, without changing its class. Each wrapper adds exactly one extra, and wrappers can be stacked in any order and any number of times.

**Classes involved.**
- **Component:** `Meal`, an abstract interface with `getDescription()`, `getPrice()` and `getPriceBreakdown()`.
- **Concrete components:** `Burger` ($8.50) and `Pizza` ($10.00).
- **Base decorator:** `MealDecorator`, which *is a* `Meal` (inheritance) and *has a* `Meal` (it owns `std::unique_ptr<Meal> wrappedMeal_`). By default it forwards every call to the wrapped meal. Its constructor is `protected` and rejects a null meal.
- **Concrete decorators:** `CheeseDecorator` (+$1.50), `SauceDecorator` (+$0.75) and `DrinkDecorator` (+$2.00).

**How it works.** Each concrete decorator calls the base implementation (which forwards to the wrapped meal) and adds its own part:

```cpp
double CheeseDecorator::getPrice() const {
    return MealDecorator::getPrice() + kPrice;   // wrapped meal's price + 1.50
}
```

When the customer adds an extra, the current meal is moved into a new decorator:

```cpp
meal_ = std::make_unique<CheeseDecorator>(std::move(meal_));
```

A call to `getPrice()` on the outermost object travels inward through every layer to the base meal, and each layer adds its price on the way back out.

**Connection to `Order`.** `Order` stores the finished meal as `std::unique_ptr<Meal> meal_`. `getTotalPrice()` simply returns `meal_->getPrice()`, and `displayDetails()` prints `meal_->getPriceBreakdown()`. `Order` does not know which extras were added.

**Practical example.** Pizza + Cheese + Sauce + Drink is the object chain `DrinkDecorator → SauceDecorator → CheeseDecorator → Pizza`, with the description "Pizza + Extra Cheese + Extra Sauce + Drink" and the price 10.00 + 1.50 + 0.75 + 2.00 = **$14.25** (verified by test T05).

## 8. Strategy Pattern

**Problem it solves.** The order must be payable in several ways, and new methods may be added later. Embedding the payment logic in `Order` with conditionals would make `Order` change every time a payment method changes.

**Why we selected it.** Strategy defines a family of interchangeable algorithms behind one interface. The context (`Order`) holds one of them and calls it without knowing which one it is. The algorithm can be swapped at runtime.

**Classes involved.**
- **Strategy interface:** `PaymentStrategy` with `pay(double amount)` returning a `PaymentResult {success, message}`, and `getMethodName()`.
- **Concrete strategies:**
  - `CardPayment`: validates a 16-digit number in the constructor, stores only the last four digits, and always approves a positive amount (simulated).
  - `CashPayment`: confirms cash on delivery.
  - `WalletPayment`: holds a wallet ID and balance. It fails with "Insufficient wallet balance" if the amount exceeds the balance; otherwise it deducts the amount.

**How it works.** The UI creates the strategy chosen by the customer and hands ownership to the order. `Order::processPayment()` delegates with a single line, `paymentStrategy_->pay(getTotalPrice())`, and records whether it succeeded.

**Connection to `Order`.** `Order` holds `std::unique_ptr<PaymentStrategy> paymentStrategy_` and contains no payment-specific code. It adds two business rules around the strategy: paying twice throws `std::logic_error` ("Duplicate payment rejected"), and the strategy cannot be replaced after a successful payment. A failed payment can be retried after selecting another strategy.

**Practical example.** A customer chooses a wallet with $10.00 for a $15.00 order. The payment fails, the order stays unpaid, and the kitchen cannot start preparing. The customer then switches to Cash on Delivery and confirms again, and the payment succeeds. `Order` was never modified; only the strategy object changed (tests T22 and T40).

## 9. State Pattern

**Problem it solves.** The order lifecycle has strict rules: only the next step is allowed, a delivered order is final, and unpaid orders cannot be prepared. Implementing this with a status enum and `switch` statements in every method scatters the rules and makes mistakes likely.

**Why we selected it.** The State pattern puts each state's behaviour in its own class. The object's behaviour changes when its state object changes, and adding or changing a state touches only that state's class.

**Classes involved.**
- **State interface:** `OrderState` declares `getName()`, `getNextStep()`, `isFinal()` and three transition requests: `startPreparing()`, `dispatch()` and `deliver()`. The default implementation of each transition calls `rejectTransition()`, which throws `InvalidStateTransition` (derived from `std::logic_error`).
- **Concrete states:** each overrides only the transition that is valid for it.

| State | Overrides | Returns |
|---|---|---|
| `PlacedState` | `startPreparing()` (only if `order.isPaid()`) | `PreparingState` |
| `PreparingState` | `dispatch()` | `OutForDeliveryState` |
| `OutForDeliveryState` | `deliver()` | `DeliveredState` |
| `DeliveredState` | nothing (`isFinal()` returns `true`) | n/a |

**How it works.** Invalid transitions are prevented by *not overriding* them. For example, `PlacedState` does not override `deliver()`, so the base-class version runs and throws "cannot mark as delivered an order whose status is 'Placed'". No `switch` statement is needed anywhere.

**Connection to `Order`.** `Order` holds `std::unique_ptr<OrderState> state_` and delegates:

```cpp
void Order::dispatch() {
    changeState(state_->dispatch(*this));
}
```

If the state throws, `changeState` is never called, so the order is unchanged. States receive `const Order&`, which lets them read `isPaid()` and `getId()` but not modify the order. Returning the next state, instead of letting the state replace itself inside `Order`, avoids a dangerous situation where an object destroys itself while one of its own methods is still running.

**Practical example.** After paying, a customer selects "Move to Delivered" while the order is still Placed. The request is rejected with a message naming the next valid step, "move to 'Preparing'". Selecting the steps in the correct order succeeds, and any further request on a Delivered order is rejected (tests T24–T28).

## 10. Observer Pattern

**Problem it solves.** Several parties need to know when an order's status changes. Calling them directly from `Order` couples it to every subscriber.

**Why we selected it.** Observer defines a one-to-many dependency: when the subject changes, all registered observers are notified automatically. The subject only knows the observer interface.

**Classes involved.**
- **Subject:** `Order` with `attach()`, `detach()` and the private `notifyObservers()`.
- **Observer interface:** `OrderObserver` with `update(const OrderStatusUpdate&)` and `getName()`.
- **Event data:** `OrderStatusUpdate {orderId, mealDescription, previousStatus, newStatus}`.
- **Concrete observers:** `CustomerObserver` prints a friendly message to the customer by name. `KitchenObserver` prints an operational message showing the old and new status. Both keep a history of received messages, which the tests inspect.

**How it works.** `Order` keeps a `std::vector<std::shared_ptr<OrderObserver>>`. After a successful transition, `changeState()` calls `notifyObservers(previousStatus)`, which builds one `OrderStatusUpdate` and calls `update()` on every observer. A null observer is rejected, and attaching the same observer twice is ignored.

**Connection to `Order`.** Notification is triggered only from `Order::changeState()`, which runs only after the state has accepted the transition. Rejected transitions therefore never produce notifications (test T33).

**Practical example.** When the order moves to "Out for Delivery", the console shows:

```
[Notification -> Customer] Hi Demo Customer, your order #1001 (Pizza + Extra Cheese + Extra Sauce + Drink) is now 'Out for Delivery'.
[Notification -> Kitchen ] Order #1001 [Pizza + Extra Cheese + Extra Sauce + Drink] changed from 'Preparing' to 'Out for Delivery'.
```

A `DriverObserver` could be added later without changing `Order` at all.

## 11. Class Responsibilities

| Class | Kind | Responsibility |
|---|---|---|
| `Meal` | Interface | Describe a meal, its price and its itemised breakdown |
| `Burger`, `Pizza` | Concrete component | Base meals with fixed prices |
| `MealDecorator` | Abstract decorator | Own a wrapped meal and forward calls to it |
| `CheeseDecorator`, `SauceDecorator`, `DrinkDecorator` | Concrete decorators | Add one extra's name and price |
| `PaymentStrategy` | Interface | Pay an amount, name the method |
| `CardPayment`, `CashPayment`, `WalletPayment` | Concrete strategies | Simulate one payment method each |
| `PaymentResult` | Struct | Carry success and confirmation message |
| `OrderState` | Abstract state | Default rejection of transitions, clear error messages |
| `PlacedState`, `PreparingState`, `OutForDeliveryState`, `DeliveredState` | Concrete states | Allow exactly one valid next transition (none for Delivered) |
| `InvalidStateTransition` | Exception | Signal a rejected transition |
| `OrderObserver` | Interface | Receive status updates |
| `CustomerObserver`, `KitchenObserver` | Concrete observers | Show notifications to the customer and the kitchen |
| `OrderStatusUpdate` | Struct | Carry the event data to observers |
| `Order` | Context / subject | Hold the meal, payment, state and observers. Process payment, run transitions, notify, display details |
| `ConsoleApp` | User interface | Menus, input validation, creating objects from user choices |
| `FoodOrderingWebServer` | Local web server | Serve browser files and map JSON requests to the shared C++ domain objects |
| `Formatting` (functions) | Utility | Format money and align columns |

## 12. UML Diagram

The full Mermaid source is in `docs/UML_Diagram.md`, and rendered images are in `docs/images/`. The diagrams were rendered with the Mermaid CLI to confirm that they are syntactically valid, and checked class by class against the header files.

**Overview: Order connecting the four patterns**

![Order and the four patterns](images/02_order_and_patterns.png)

**Complete class diagram**

![Full class diagram](images/01_full_class_diagram.png)

**Order lifecycle (State pattern)**

![Order state machine](images/03_order_state_machine.png)

**One status change (State + Observer)**

![Status change sequence](images/04_status_change_sequence.png)

## 13. System Workflow

1. **Start.** `main()` creates a `ConsoleApp` with `std::cin`/`std::cout` and calls `run()`. The user enters their name.
2. **Choose meal (option 1).** `ConsoleApp` creates `std::make_unique<Burger>()` or `std::make_unique<Pizza>()` and stores it in `meal_`.
3. **Customise (option 2).** Each chosen extra wraps the current meal: `meal_ = std::make_unique<CheeseDecorator>(std::move(meal_))`. The running description and subtotal are shown after every step.
4. **Select payment (option 3).** The chosen strategy is created (card numbers and wallet data are validated) and stored in `selectedPayment_`.
5. **Confirm (option 4).** `ConsoleApp` creates `Order(1001, std::move(meal_))`, which starts in `PlacedState`. It moves the strategy in with `setPaymentStrategy()`, attaches a `CustomerObserver` and a `KitchenObserver`, and calls `processPayment()`. The payment result is shown. If payment fails, the user can choose another method and confirm again. Confirming an already-paid order demonstrates the duplicate-payment guard.
6. **Display (option 5).** `Order::displayDetails()` prints the meal, the itemised bill, the total, the payment method and result, the status, the next valid step, and the subscribers.
7. **Track (option 6).** Each request calls `startPreparing()`, `dispatch()` or `deliver()` on the order. Valid requests change the state and trigger both notifications. Invalid ones print `[Rejected]` and the reason.
8. **New order (option 7) or exit (option 0).** All smart pointers release their objects automatically.

The browser flow uses the same domain operations: the page posts a meal and payment choice to the local server, which creates and pays an `Order`; the page then requests valid next-state transitions through the same `Order` methods.

## 14. Testing and Results

Full evidence, including commands and raw terminal output, is in `TESTING_REPORT.md` and `docs/test_logs/`.

**Environment.** The comprehensive GCC 13.3.0, Clang 18.1.3, sanitizer and scripted-console runs were recorded on Ubuntu 24.04.5 LTS. A later Windows MinGW/Ninja build, CTest run and local browser smoke test are recorded in `TESTING_REPORT.md`; MSVC and macOS remain unverified.

**Automated tests.** A small self-written framework (`tests/TestFramework.h`) runs 41 test cases, also registered with CTest:

| Area | Tests | Examples |
|---|---|---|
| Decorator and pricing | T01–T10 | Burger/Pizza creation, one decorator, all three combined, double cheese, breakdown sums to total, null meal rejected |
| Strategy | T11–T22 | Each payment method, invalid card or wallet data, insufficient balance, switching methods, paying twice, paying with no method, retry after failure |
| State | T23–T29 | Full lifecycle, preparing unpaid order, delivering before preparation, skipping and going backwards, tracking a delivered order |
| Observer | T30–T35 | Customer and kitchen notifications, both on one transition, none on rejected transitions, detach, null and duplicate attach |
| Integration | T36 | All four patterns in one order |
| Console UI | T37–T41 | Invalid menu options, full scripted journey, actions in the wrong order, failed wallet then card retry, end of input |

**Results.** All **41 of 41 tests passed** with GCC. The same tests also passed with Clang using `-Werror`, and with GCC under AddressSanitizer and UndefinedBehaviorSanitizer, which reported no memory or undefined-behaviour errors. The project compiled with zero warnings under `-Wall -Wextra -Wpedantic`.

To show that the tests can detect real faults, two bugs were temporarily injected into a copy of the project (a wrong cheese price, and a disabled "unpaid order" guard). Nine tests failed as expected. The delivered code was not changed by this check.

The interactive application was also run end-to-end with scripted input covering the full customer journey and every listed edge case. Both transcripts are saved in `docs/test_logs/`.

**Limitation.** The original full compiler, sanitizer and console test matrix was run on Linux. The Windows check used MinGW, not Visual Studio/MSVC; macOS was not tested.

## 15. Conclusion

The project shows that each of the four design patterns solves a concrete problem in a food ordering system:

- **Decorator** removes the class explosion of meal combinations and supports unlimited, repeatable extras.
- **Strategy** lets the payment method change, or new methods be added, without touching `Order`.
- **State** replaces fragile conditionals with small classes that each know their single valid next step, and makes invalid transitions impossible by default.
- **Observer** decouples the order from the parties interested in it, so subscribers can be added or removed freely.

`Order` ties the patterns together while depending only on their interfaces. The console and browser interfaces both use the same domain classes, and modern C++ features make ownership explicit and memory management automatic. The automated test suite, sanitizer runs, browser smoke checks and scripted demonstrations give confidence that the behaviour matches the requirements.

**Possible future work:** persistent storage of orders, a cancellation state (for example, Placed → Cancelled), a `DriverObserver`, discount decorators, prices stored in integer cents for real financial accuracy, and production deployment of the local browser UI.
