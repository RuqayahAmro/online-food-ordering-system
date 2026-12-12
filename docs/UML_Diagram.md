# UML Class Diagram: Online Food Ordering System

These diagrams are written in **Mermaid**. They render automatically on GitHub, in VS Code (with a Mermaid extension), and at <https://mermaid.live> (paste the code block there to export PNG or SVG for the report).

Every class, attribute and method below exists with the same name in `include/` and `src/`. Types are written without the `std::` prefix to keep the diagram readable (for example `unique_ptr~Meal~` means `std::unique_ptr<Meal>`).

## Notation used

| Symbol | Meaning | Example in this project |
|---|---|---|
| `<\|--` | Inheritance (is-a) | `Burger` is a `Meal` |
| `*--` | Composition: the owner controls the part's lifetime (`unique_ptr`) | `Order` owns its `Meal` |
| `o--` | Aggregation: shared, the part can outlive the owner (`shared_ptr`) | `Order` shares its observers |
| `..>` | Dependency: uses, creates or throws, but does not store | `PlacedState` creates `PreparingState` |
| `*` after a method | Pure virtual (abstract) method | `getPrice()*` |
| `$` after a member | Static member | `kBasePrice$` |

---

## 1. Complete class diagram

```mermaid
classDiagram
    direction TB

    %% ================= DECORATOR =================
    class Meal {
        <<interface>>
        +~Meal()
        +getDescription()* string
        +getPrice()* double
        +getPriceBreakdown()* vector~PriceLine~
    }
    class PriceLine {
        <<struct>>
        +string item
        +double price
    }
    class Burger {
        +kBasePrice$ double = 8.50
        +getDescription() string
        +getPrice() double
        +getPriceBreakdown() vector~PriceLine~
    }
    class Pizza {
        +kBasePrice$ double = 10.00
        +getDescription() string
        +getPrice() double
        +getPriceBreakdown() vector~PriceLine~
    }
    class MealDecorator {
        <<abstract>>
        -unique_ptr~Meal~ wrappedMeal_
        #MealDecorator(unique_ptr~Meal~ meal)
        +~MealDecorator()
        +getDescription() string
        +getPrice() double
        +getPriceBreakdown() vector~PriceLine~
    }
    class CheeseDecorator {
        +kPrice$ double = 1.50
        +kName$ string = "Extra Cheese"
        +CheeseDecorator(unique_ptr~Meal~ meal)
        +getDescription() string
        +getPrice() double
        +getPriceBreakdown() vector~PriceLine~
    }
    class SauceDecorator {
        +kPrice$ double = 0.75
        +kName$ string = "Extra Sauce"
        +SauceDecorator(unique_ptr~Meal~ meal)
        +getDescription() string
        +getPrice() double
        +getPriceBreakdown() vector~PriceLine~
    }
    class DrinkDecorator {
        +kPrice$ double = 2.00
        +kName$ string = "Drink"
        +DrinkDecorator(unique_ptr~Meal~ meal)
        +getDescription() string
        +getPrice() double
        +getPriceBreakdown() vector~PriceLine~
    }

    Meal <|-- Burger
    Meal <|-- Pizza
    Meal <|-- MealDecorator
    MealDecorator <|-- CheeseDecorator
    MealDecorator <|-- SauceDecorator
    MealDecorator <|-- DrinkDecorator
    MealDecorator *-- "1" Meal : wraps
    Meal ..> PriceLine : returns

    %% ================= STRATEGY =================
    class PaymentStrategy {
        <<interface>>
        +~PaymentStrategy()
        +pay(double amount)* PaymentResult
        +getMethodName()* string
    }
    class PaymentResult {
        <<struct>>
        +bool success
        +string message
    }
    class CardPayment {
        -string lastFourDigits_
        +CardPayment(string cardNumber)
        +pay(double amount) PaymentResult
        +getMethodName() string
        +getMaskedNumber() string
        +isValidCardNumber(string cardNumber)$ bool
    }
    class CashPayment {
        +pay(double amount) PaymentResult
        +getMethodName() string
    }
    class WalletPayment {
        -string walletId_
        -double balance_
        +WalletPayment(string walletId, double balance)
        +pay(double amount) PaymentResult
        +getMethodName() string
        +getBalance() double
        +getWalletId() string
    }

    PaymentStrategy <|-- CardPayment
    PaymentStrategy <|-- CashPayment
    PaymentStrategy <|-- WalletPayment
    PaymentStrategy ..> PaymentResult : returns

    %% ================= STATE =================
    class OrderState {
        <<abstract>>
        +~OrderState()
        +getName()* string
        +getNextStep()* string
        +isFinal() bool
        +startPreparing(Order order) unique_ptr~OrderState~
        +dispatch(Order order) unique_ptr~OrderState~
        +deliver(Order order) unique_ptr~OrderState~
        #rejectTransition(string action) void
    }
    class PlacedState {
        +kName$ string = "Placed"
        +getName() string
        +getNextStep() string
        +startPreparing(Order order) unique_ptr~OrderState~
    }
    class PreparingState {
        +kName$ string = "Preparing"
        +getName() string
        +getNextStep() string
        +dispatch(Order order) unique_ptr~OrderState~
    }
    class OutForDeliveryState {
        +kName$ string = "Out for Delivery"
        +getName() string
        +getNextStep() string
        +deliver(Order order) unique_ptr~OrderState~
    }
    class DeliveredState {
        +kName$ string = "Delivered"
        +getName() string
        +getNextStep() string
        +isFinal() bool
    }
    class InvalidStateTransition {
        <<exception>>
    }
    class logic_error {
        <<std>>
    }

    OrderState <|-- PlacedState
    OrderState <|-- PreparingState
    OrderState <|-- OutForDeliveryState
    OrderState <|-- DeliveredState
    logic_error <|-- InvalidStateTransition
    OrderState ..> InvalidStateTransition : throws
    PlacedState ..> PreparingState : creates
    PreparingState ..> OutForDeliveryState : creates
    OutForDeliveryState ..> DeliveredState : creates

    %% ================= OBSERVER =================
    class OrderObserver {
        <<interface>>
        +~OrderObserver()
        +update(OrderStatusUpdate update)* void
        +getName()* string
    }
    class OrderStatusUpdate {
        <<struct>>
        +int orderId
        +string mealDescription
        +string previousStatus
        +string newStatus
    }
    class CustomerObserver {
        -string customerName_
        -ostream& out_
        -vector~string~ notifications_
        +CustomerObserver(string customerName, ostream& out)
        +update(OrderStatusUpdate update) void
        +getName() string
        +getNotifications() vector~string~
    }
    class KitchenObserver {
        -ostream& out_
        -vector~string~ notifications_
        +KitchenObserver(ostream& out)
        +update(OrderStatusUpdate update) void
        +getName() string
        +getNotifications() vector~string~
    }

    OrderObserver <|-- CustomerObserver
    OrderObserver <|-- KitchenObserver
    OrderObserver ..> OrderStatusUpdate : receives

    %% ================= CONTEXT: ORDER =================
    class Order {
        -int id_
        -unique_ptr~Meal~ meal_
        -unique_ptr~PaymentStrategy~ paymentStrategy_
        -unique_ptr~OrderState~ state_
        -vector~shared_ptr~OrderObserver~~ observers_
        -bool paid_
        -string lastPaymentMessage_
        +Order(int orderId, unique_ptr~Meal~ meal)
        +~Order()
        +setPaymentStrategy(unique_ptr~PaymentStrategy~ strategy) void
        +hasPaymentStrategy() bool
        +processPayment() PaymentResult
        +isPaid() bool
        +getPaymentMethodName() string
        +getLastPaymentMessage() string
        +attach(shared_ptr~OrderObserver~ observer) void
        +detach(shared_ptr~OrderObserver~ observer) void
        +getObserverCount() size_t
        +startPreparing() void
        +dispatch() void
        +deliver() void
        +getStatus() string
        +getNextStep() string
        +isDelivered() bool
        +getId() int
        +getMeal() Meal
        +getTotalPrice() double
        +displayDetails(ostream& out) void
        -changeState(unique_ptr~OrderState~ newState) void
        -notifyObservers(string previousStatus) void
    }

    Order *-- "1" Meal : meal_
    Order *-- "0..1" PaymentStrategy : paymentStrategy_
    Order *-- "1" OrderState : state_
    Order o-- "0..*" OrderObserver : observers_
    Order ..> PlacedState : creates initial state
    Order ..> OrderStatusUpdate : creates
    OrderState ..> Order : reads isPaid(), getId()

    %% ================= USER INTERFACE =================
    class ConsoleApp {
        -istream& in_
        -ostream& out_
        -bool echoInput_
        -string customerName_
        -int nextOrderId_
        -unique_ptr~Meal~ meal_
        -unique_ptr~PaymentStrategy~ selectedPayment_
        -unique_ptr~Order~ order_
        -shared_ptr~CustomerObserver~ customerObserver_
        -shared_ptr~KitchenObserver~ kitchenObserver_
        +ConsoleApp(istream& in, ostream& out, bool echoInput)
        +run() void
        -chooseMeal() void
        -customizeMeal() void
        -selectPaymentMethod() void
        -confirmOrder() void
        -displayOrderDetails() void
        -trackOrder() void
        -startNewOrder() void
        -payAndReport() void
        -printBanner() void
        -printMainMenu() void
        -readLine(string prompt) string
        -readMenuChoice(string prompt, int min, int max) int
        -readAmount(string prompt) double
    }

    ConsoleApp *-- "0..1" Order : order_
    ConsoleApp *-- "0..1" Meal : meal_ (before confirm)
    ConsoleApp *-- "0..1" PaymentStrategy : selectedPayment_ (before confirm)
    ConsoleApp o-- "0..1" CustomerObserver
    ConsoleApp o-- "0..1" KitchenObserver
```

> `Order`'s copy constructor and copy assignment operator are declared `= delete` (an order cannot be copied); Mermaid has no syntax for deleted functions, so they are mentioned here instead.
>
> `Formatting.h` (`formatMoney`, `padRight`, `padLeft`) contains free functions, not a class, so it is not shown. `main.cpp` creates the console `ConsoleApp`; `src/WebServer.cpp` is a separate HTTP entry point, not a domain class.

## 1.1 Browser UI integration

The browser UI is a second presentation path into the same C++ domain. `FoodOrderingWebServer` serves the files in `web/` and maps local JSON requests to the existing order, meal, payment and status classes.

```mermaid
flowchart LR
    Browser["Browser UI<br/>web/index.html, app.js, styles.css"]
    Server["FoodOrderingWebServer<br/>src/WebServer.cpp"]
    Domain["food_ordering_core<br/>Order + pattern classes"]

    Browser -->|"HTTP / JSON<br/>127.0.0.1:8080"| Server
    Server -->|"constructs and calls"| Domain
```

### Start the browser UI

From the project directory (the directory containing `CMakeLists.txt`), build and run the local server in PowerShell:

```powershell
cmake -S . -B build
cmake --build build
.\build\FoodOrderingWebServer.exe
```

Open `http://127.0.0.1:8080` and leave the server terminal running. Use `Ctrl+C` to stop it. If the terminal opens in the downloaded parent directory, first enter the project folder with `Set-Location .\OnlineFoodOrderingSystem`. The server binds to this computer only; order data is in memory and payments are simulated.

---

## 2. Focused view: how Order connects the four patterns

The full diagram is large. This smaller view is the one to draw on the board during the discussion.

```mermaid
classDiagram
    direction LR
    class Order {
        -unique_ptr~Meal~ meal_
        -unique_ptr~PaymentStrategy~ paymentStrategy_
        -unique_ptr~OrderState~ state_
        -vector~shared_ptr~OrderObserver~~ observers_
        +processPayment() PaymentResult
        +startPreparing() void
        +dispatch() void
        +deliver() void
        +attach(observer) void
    }
    class Meal { <<interface>> }
    class PaymentStrategy { <<interface>> }
    class OrderState { <<abstract>> }
    class OrderObserver { <<interface>> }

    Order *-- Meal : DECORATOR
    Order *-- PaymentStrategy : STRATEGY
    Order *-- OrderState : STATE
    Order o-- OrderObserver : OBSERVER
```

---

## 3. State machine of an order

This diagram matches the overridden methods in `PlacedState`, `PreparingState` and `OutForDeliveryState`. Every arrow that is **not** drawn is rejected with `InvalidStateTransition` by the default implementations in `OrderState.cpp`.

```mermaid
stateDiagram-v2
    [*] --> Placed : new Order(...)
    Placed --> Preparing : startPreparing() [isPaid]
    Preparing --> OutForDelivery : dispatch()
    OutForDelivery --> Delivered : deliver()
    Delivered --> [*]

    state "Out for Delivery" as OutForDelivery
```

---

## 4. Sequence: one status change (State + Observer working together)

```mermaid
sequenceDiagram
    participant UI as ConsoleApp
    participant O as Order
    participant S as PreparingState (current)
    participant C as CustomerObserver
    participant K as KitchenObserver

    UI->>O: dispatch()
    O->>S: dispatch(*this)
    S-->>O: make_unique<OutForDeliveryState>()
    Note over O: changeState(): remember "Preparing",<br/>replace state_ (old state destroyed)
    O->>C: update({id, meal, "Preparing", "Out for Delivery"})
    O->>K: update({id, meal, "Preparing", "Out for Delivery"})
    O-->>UI: return (success)

    Note over UI,K: If the state throws InvalidStateTransition,<br/>changeState() never runs, so no observer is notified.
```
