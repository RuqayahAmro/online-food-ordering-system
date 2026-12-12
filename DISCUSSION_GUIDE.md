# Discussion Guide: Online Food Ordering System

This guide prepares every team member to **understand, explain and defend** the project. It is written in simple English. Every explanation is based on the real code in `include/`, `src/` and `web/`, and every code example is copied from the project.

**How to study:** read sections 1–4 first (the big picture), then one pattern per day (sections 5–8), then section 9 (how they work together). Finish by practising the questions in section 14 out loud, without reading the answers.

---

## Contents

1. The project idea in one minute
2. System architecture
3. The most important class: `Order`
4. File map: where everything lives
5. Decorator pattern
6. Strategy pattern
7. State pattern
8. Observer pattern
9. How the four patterns work together
10. Step-by-step execution flow
11. Important C++ concepts used
12. Why smart pointers?
13. Why virtual destructors and `override`?
14. 40 likely instructor questions with answers
15. Common mistakes and how we avoided them
16. One-page cheat sheet

---

## 1. The project idea in one minute

> "Our project is a C++17 food ordering app with a console interface and a local browser UI. A customer picks a Burger or a Pizza, adds extras like cheese, sauce or a drink, pays by card, cash or digital wallet, and then follows the order through four statuses: Placed, Preparing, Out for Delivery and Delivered. Every time the status changes, the customer and the kitchen get a notification.
>
> We used four design patterns, each for one real job: **Decorator** for the extras, **Strategy** for payment, **State** for the order statuses, and **Observer** for the notifications. The `Order` class connects all four. It only talks to interfaces, so we can add a new meal, payment method, status or subscriber without changing `Order`."

Memorise this paragraph. It is the perfect opening answer to "Tell us about your project."

---

## 2. System architecture

The system has two user-interface paths and one shared domain:

```
Console: main.cpp -> ConsoleApp -------------------\
                                                    +--> Order --> four patterns
Browser: web/index.html + app.js -> HTTP/JSON -> FoodOrderingWebServer --/

FoodOrderingWebServer serves the web page and maps browser requests
to the same C++ Order, meal, payment and state classes.
```

**Why separate the interfaces from `Order`?** `Order` contains business rules only (it cannot be paid twice, it cannot be prepared before payment, and so on). `ConsoleApp` handles terminal input and printing; `FoodOrderingWebServer` serves browser requests. Both front ends use the same domain classes. This follows the **Single Responsibility Principle** and lets tests use `Order` directly, without a keyboard.

**Why can the tests drive the menus?** `ConsoleApp` takes `std::istream& in` and `std::ostream& out` in its constructor. The real program passes `std::cin` and `std::cout`. The tests pass a `std::istringstream` (a fake keyboard containing a script) and a `std::ostringstream` (a fake screen whose text they can check).

### Browser UI quick start

The browser UI is a local web page connected to the C++ domain through `FoodOrderingWebServer`. From the project folder (the one containing `CMakeLists.txt`), build and run:

```powershell
cmake -S . -B build
cmake --build build
.\build\FoodOrderingWebServer.exe
```

Open `http://127.0.0.1:8080` and keep the server terminal open. Press `Ctrl+C` to stop it. If the terminal starts in the downloaded parent directory, first enter the project folder with `Set-Location .\OnlineFoodOrderingSystem`. The server is local-only; orders reset when it exits and payments are simulated.

---

## 3. The most important class: `Order`

From `include/Order.h`:

```cpp
class Order {
    ...
private:
    int id_;
    std::unique_ptr<Meal> meal_;                              // DECORATOR
    std::unique_ptr<PaymentStrategy> paymentStrategy_;        // STRATEGY
    std::unique_ptr<OrderState> state_;                       // STATE
    std::vector<std::shared_ptr<OrderObserver>> observers_;   // OBSERVER
    bool paid_;
    std::string lastPaymentMessage_;
};
```

What `Order` does:

| Job | Method(s) |
|---|---|
| Store the customised meal | constructor `Order(int orderId, std::unique_ptr<Meal> meal)` |
| Store and use the payment strategy | `setPaymentStrategy()`, `processPayment()`, `isPaid()` |
| Manage the state | `startPreparing()`, `dispatch()`, `deliver()`, `getStatus()` |
| Manage observers | `attach()`, `detach()`, private `notifyObservers()` |
| Show information | `getTotalPrice()`, `displayDetails()` |

**Key sentence to say:** "`Order` depends on four *interfaces*, not on concrete classes. It does not know if the meal is a Pizza with cheese, if the payment is a card, or who the observers are."

---

## 4. File map: where everything lives

| Pattern / part | Header (`include/`) | Source (`src/`) |
|---|---|---|
| Decorator | `Meal.h`, `Burger.h`, `Pizza.h`, `MealDecorator.h`, `CheeseDecorator.h`, `SauceDecorator.h`, `DrinkDecorator.h` | matching `.cpp` files |
| Strategy | `PaymentStrategy.h`, `CardPayment.h`, `CashPayment.h`, `WalletPayment.h` | matching `.cpp` files |
| State | `OrderState.h`, `PlacedState.h`, `PreparingState.h`, `OutForDeliveryState.h`, `DeliveredState.h` | matching `.cpp` files |
| Observer | `OrderObserver.h`, `CustomerObserver.h`, `KitchenObserver.h` | matching `.cpp` files |
| Context | `Order.h` | `Order.cpp` |
| UI | `ConsoleApp.h` | `ConsoleApp.cpp`, `main.cpp` |
| Browser server | — | `WebServer.cpp` |
| Browser client | — | `web/index.html`, `web/styles.css`, `web/app.js` |
| Helpers | `Formatting.h` (`formatMoney`, `padRight`, `padLeft`) | `Formatting.cpp` |
| Tests | `tests/TestFramework.h` | `tests/test_main.cpp` |

Interfaces (`Meal.h`, `PaymentStrategy.h`, `OrderObserver.h`) have no `.cpp` file because they contain only pure virtual functions. `OrderState.h` does have a `.cpp`, because it contains the default "reject" implementations.

---

## 5. Decorator pattern

### Definition
**Decorator** attaches extra behaviour to an object *at runtime* by wrapping it in another object with the same interface. Wrappers can be stacked.

Real-life picture: a gift box. You put a gift in a box, then wrap the box in paper, then add a ribbon. It is still "a gift" from the outside, but each layer added something.

### The problem it solves
We have 2 meals and 3 extras, and each extra can be added many times (double cheese is allowed). Making one class per combination is impossible: `BurgerWithCheese`, `BurgerWithCheeseAndDrink`, `PizzaWithDoubleCheeseAndSauce`... the list never ends. Boolean flags like `hasCheese` also cannot represent "cheese twice", and every new extra would mean editing the meal class.

### Why we used it
- Extras are chosen **at runtime** by the customer.
- Any combination and any repeat count works with just **3 decorator classes**.
- A new extra (for example fries) means **one new class**. No existing class changes (Open/Closed Principle).

### Participating classes

| Role | Our class |
|---|---|
| Component (interface) | `Meal` |
| Concrete components | `Burger` ($8.50), `Pizza` ($10.00) |
| Base decorator | `MealDecorator` (is-a `Meal`, has-a `Meal`) |
| Concrete decorators | `CheeseDecorator` (+$1.50), `SauceDecorator` (+$0.75), `DrinkDecorator` (+$2.00) |

### How it works in our project

The interface (`include/Meal.h`):

```cpp
class Meal {
public:
    virtual ~Meal() = default;
    virtual std::string getDescription() const = 0;
    virtual double getPrice() const = 0;
    virtual std::vector<PriceLine> getPriceBreakdown() const = 0;
};
```

The base decorator **is a** `Meal` and **owns** the `Meal` it wraps (`include/MealDecorator.h`):

```cpp
class MealDecorator : public Meal {          // IS-A Meal
    ...
protected:
    explicit MealDecorator(std::unique_ptr<Meal> meal);
private:
    std::unique_ptr<Meal> wrappedMeal_;      // HAS-A Meal
};
```

By default it forwards calls to the wrapped meal (`src/MealDecorator.cpp`):

```cpp
double MealDecorator::getPrice() const {
    return wrappedMeal_->getPrice();
}
```

Each concrete decorator adds its own part (`src/CheeseDecorator.cpp`):

```cpp
std::string CheeseDecorator::getDescription() const {
    return MealDecorator::getDescription() + " + " + kName;   // "... + Extra Cheese"
}

double CheeseDecorator::getPrice() const {
    return MealDecorator::getPrice() + kPrice;                // wrapped price + 1.50
}
```

Adding an extra in the UI (`src/ConsoleApp.cpp`):

```cpp
meal_ = std::make_unique<CheeseDecorator>(std::move(meal_));
```

Read it as: "Take the current meal out of `meal_`, put it inside a new CheeseDecorator, and store the decorator back in `meal_`."

### Practical example
Customer chooses Pizza, then Cheese, Sauce and Drink. The objects look like this:

```
DrinkDecorator
  └── SauceDecorator
        └── CheeseDecorator
              └── Pizza
```

Calling `getPrice()` on the outer object:

```
Drink.getPrice()  = Sauce.getPrice()  + 2.00
Sauce.getPrice()  = Cheese.getPrice() + 0.75
Cheese.getPrice() = Pizza.getPrice()  + 1.50
Pizza.getPrice()  = 10.00
=> 10.00 + 1.50 + 0.75 + 2.00 = 14.25
```

The description becomes `"Pizza + Extra Cheese + Extra Sauce + Drink"`. Test **T05** checks exactly this.

### Why is `MealDecorator`'s constructor `protected`?
So nobody can create a "plain decorator" that adds nothing. Only subclasses (Cheese, Sauce, Drink) can call it. It also throws `std::invalid_argument` if the meal is null (test **T08**), so a decorator can never wrap nothing.

### How to explain it confidently
> "Decorator lets us add extras at runtime. Every extra is a class that IS a Meal and HAS a Meal inside it. When you ask the outer object for its price, the call goes inside layer by layer, and each layer adds its own price. So with only three decorator classes we support every combination, even double cheese, and `Order` just calls `getPrice()` without knowing what's inside."

---

## 6. Strategy pattern

### Definition
**Strategy** defines a family of interchangeable algorithms, puts each one in its own class behind a common interface, and lets the client choose one at runtime.

Real-life picture: at a cashier, the cashier doesn't care whether you pay by card, cash or phone. They just say "please pay", and *you* choose how.

### The problem it solves
Without Strategy, `Order` would contain something like:

```cpp
// BAD: not in our project
if (method == "card") { ... } else if (method == "cash") { ... } else if (method == "wallet") { ... }
```

Every new payment method would require editing and re-testing `Order`.

### Why we used it
- The customer chooses the payment method **at runtime**.
- `Order` stays the same when methods are added or changed.
- Each method has different rules: a card checks 16 digits, a wallet checks its balance. These rules live in their own classes.

### Participating classes

| Role | Our class |
|---|---|
| Strategy interface | `PaymentStrategy` |
| Concrete strategies | `CardPayment`, `CashPayment`, `WalletPayment` |
| Context | `Order` |
| Result type | `PaymentResult { bool success; std::string message; }` |

### How it works in our project

The interface (`include/PaymentStrategy.h`):

```cpp
class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;
    virtual PaymentResult pay(double amount) = 0;
    virtual std::string getMethodName() const = 0;
};
```

`Order` only delegates (`src/Order.cpp`):

```cpp
PaymentResult Order::processPayment() {
    if (paid_) {
        throw std::logic_error("Order #" + std::to_string(id_) +
                               " has already been paid. Duplicate payment rejected.");
    }
    if (!paymentStrategy_) {
        throw std::logic_error("Order #" + std::to_string(id_) + " has no payment method selected.");
    }
    const PaymentResult result = paymentStrategy_->pay(getTotalPrice());   // <- the Strategy call
    paid_ = result.success;
    lastPaymentMessage_ = result.message;
    return result;
}
```

The three strategies behave differently:
- **`CardPayment`**: the constructor rejects anything that is not exactly 16 digits (spaces allowed). It stores **only the last 4 digits** (privacy). `pay()` approves any positive amount.
- **`CashPayment`**: `pay()` confirms cash on delivery.
- **`WalletPayment`**: `pay()` fails with "Insufficient wallet balance" if `amount > balance_`; otherwise it deducts the amount.

```cpp
PaymentResult WalletPayment::pay(double amount) {
    ...
    if (amount > balance_) {
        return {false, "Insufficient wallet balance: ..."};
    }
    balance_ -= amount;
    return {true, "Digital wallet ... was charged ..."};
}
```

### Practical example
1. The customer chooses a wallet with $10.00 for a $15.00 order. The payment fails and the order is not paid.
2. They try "Move to Preparing". It is rejected because the order is unpaid.
3. They choose option 3 → Cash, then option 4 again. The payment succeeds.

`Order` never changed; only the strategy object was swapped (`order_->setPaymentStrategy(...)`). Tests **T22** and **T40** cover this.

### Extra business rules in `Order` (good points to mention)
- **No double payment:** a second `processPayment()` throws (test **T19**, which also proves the wallet was charged only once).
- **No changing the method after paying:** `setPaymentStrategy()` throws if already paid (test **T21**).

### Why is `pay()` not `const`?
Because `WalletPayment::pay()` changes `balance_`. The interface must allow strategies that modify their own data.

### How to explain it confidently
> "Strategy lets the customer choose the payment method at runtime. `Order` holds a `unique_ptr<PaymentStrategy>` and only calls `pay()`. Card, cash and wallet each implement `pay()` differently, for example the wallet can fail if the balance is low. To add PayPal, we would write one new class; `Order` stays exactly the same."

---

## 7. State pattern

### Definition
**State** lets an object change its behaviour when its internal state changes. Each state is a separate class, and the object delegates state-dependent work to its current state object.

Real-life picture: a traffic light. What happens when the timer fires depends on the current light. Green goes to yellow, yellow goes to red. Each light "knows" its next light.

### The problem it solves
An order can only move forward one step, a delivered order is final, and an unpaid order cannot be prepared. Without State, every method would need a big `switch (status)` with many `if`s. The rules would be scattered and easy to break.

### Why we used it
- Each state's rules live in **one small class**.
- Invalid moves are rejected **automatically**, because states only override what is allowed.
- Adding a new state (for example Cancelled) means adding a class, not editing a giant `switch`.

### Participating classes

| Role | Our class |
|---|---|
| State interface | `OrderState` (abstract, with default "reject" behaviour) |
| Concrete states | `PlacedState`, `PreparingState`, `OutForDeliveryState`, `DeliveredState` |
| Context | `Order` |
| Error type | `InvalidStateTransition` (inherits `std::logic_error`) |

### How it works in our project

**Step 1 — The base class rejects everything by default** (`src/OrderState.cpp`):

```cpp
std::unique_ptr<OrderState> OrderState::deliver(const Order&) const {
    rejectTransition("mark as delivered");
}

void OrderState::rejectTransition(const std::string& action) const {
    throw InvalidStateTransition("Invalid transition: cannot " + action +
                                 " an order whose status is '" + getName() + "'. " +
                                 getNextStep());
}
```

**Step 2 — Each state overrides only its one valid move** (`src/PreparingState.cpp`):

```cpp
std::unique_ptr<OrderState> PreparingState::dispatch(const Order&) const {
    return std::make_unique<OutForDeliveryState>();
}
```

| State | Overrides | Next state |
|---|---|---|
| `PlacedState` | `startPreparing()` (only if paid) | `PreparingState` |
| `PreparingState` | `dispatch()` | `OutForDeliveryState` |
| `OutForDeliveryState` | `deliver()` | `DeliveredState` |
| `DeliveredState` | nothing; `isFinal()` returns `true` | n/a |

**Step 3 — The payment guard lives in `PlacedState`** (`src/PlacedState.cpp`):

```cpp
std::unique_ptr<OrderState> PlacedState::startPreparing(const Order& order) const {
    if (!order.isPaid()) {
        throw InvalidStateTransition("Invalid transition: order #" + std::to_string(order.getId()) +
                                     " cannot start preparing because the payment has not been completed.");
    }
    return std::make_unique<PreparingState>();
}
```

**Step 4 — `Order` delegates, then applies the result** (`src/Order.cpp`):

```cpp
void Order::dispatch() {
    changeState(state_->dispatch(*this));
}

void Order::changeState(std::unique_ptr<OrderState> newState) {
    const std::string previousStatus = state_->getName();
    state_ = std::move(newState);       // old state object is destroyed here
    notifyObservers(previousStatus);    // notify only AFTER success
}
```

If `state_->dispatch(*this)` throws, C++ never calls `changeState()`. The state stays the same and nobody is notified. That is the "safe" design.

### Our design choice: states *return* the next state
In many textbook examples, the state calls `order.setState(new NextState())` itself. We chose to **return** the next state and let `Order` set it. We can defend this choice:
1. **No public `setState()`**: nobody outside can force an illegal state, so encapsulation is kept.
2. **No self-destruction bug**: if a state replaced itself inside `Order` while its own method was still running, it would be destroyed in the middle of its own function. Returning avoids that.
3. **Notification in one place**: `changeState()` is the only place where observers are called, so notifications always happen after a successful transition.
4. States take `const Order&`, so they can **read** (`isPaid()`, `getId()`) but cannot modify the order.

### Practical example
The order is paid and Placed. The customer chooses "Move to Delivered":

```
[Rejected] Invalid transition: cannot mark as delivered an order whose status is 'Placed'.
Next valid step: move to 'Preparing' (requires a completed payment).
```

Then Preparing → Out for Delivery → Delivered all succeed. Any further move on a Delivered order is rejected with "The order is complete; no further status changes are possible." Tests **T24–T29** cover all of this.

### How to explain it confidently
> "Each status is its own class. The base class `OrderState` rejects every transition by default by throwing `InvalidStateTransition`. Each concrete state overrides only the one move that's allowed and returns the next state. So invalid transitions are blocked automatically and there is no switch statement. `Order` just delegates to its current state and, if the state returns a new one, swaps it in and notifies observers."

---

## 8. Observer pattern

### Definition
**Observer** defines a one-to-many relationship: when one object (the *subject*) changes, all its registered *observers* are notified automatically.

Real-life picture: subscribing to a YouTube channel. When a video is uploaded, every subscriber is notified, and the channel doesn't need to know who they are personally.

### The problem it solves
The customer and the kitchen both need to know about status changes. If `Order` called `customer.notify()` and `kitchen.notify()` by name, adding a delivery driver later would mean editing `Order`.

### Why we used it
- **Loose coupling:** `Order` only knows the `OrderObserver` interface.
- **Any number of subscribers**, added or removed at runtime with `attach()` and `detach()`.
- **Automatic:** observers are notified inside `changeState()`, so no one can forget to do it.

### Participating classes

| Role | Our class |
|---|---|
| Subject | `Order` (`attach`, `detach`, private `notifyObservers`) |
| Observer interface | `OrderObserver` |
| Concrete observers | `CustomerObserver`, `KitchenObserver` |
| Event data | `OrderStatusUpdate { orderId, mealDescription, previousStatus, newStatus }` |

### How it works in our project

The interface (`include/OrderObserver.h`):

```cpp
class OrderObserver {
public:
    virtual ~OrderObserver() = default;
    virtual void update(const OrderStatusUpdate& update) = 0;
    virtual std::string getName() const = 0;
};
```

`Order` notifies everyone (`src/Order.cpp`):

```cpp
void Order::notifyObservers(const std::string& previousStatus) const {
    const OrderStatusUpdate update{id_, meal_->getDescription(), previousStatus, getStatus()};
    for (const auto& observer : observers_) {
        observer->update(update);
    }
}
```

Each observer reacts in its own way (`src/KitchenObserver.cpp`):

```cpp
void KitchenObserver::update(const OrderStatusUpdate& update) {
    const std::string message = "Order #" + std::to_string(update.orderId) + " [" +
                                update.mealDescription + "] changed from '" +
                                update.previousStatus + "' to '" + update.newStatus + "'.";
    notifications_.push_back(message);
    out_ << "  [Notification -> Kitchen ] " << message << '\n';
}
```

`attach()` rejects `nullptr` and ignores duplicates (test **T35**). Both observers keep a `notifications_` history, which is what the tests check.

### Practical example (real output)
```
[Notification -> Customer] Hi Demo Customer, your order #1001 (Pizza + Extra Cheese + Extra Sauce + Drink) is now 'Preparing'.
[Notification -> Kitchen ] Order #1001 [Pizza + Extra Cheese + Extra Sauce + Drink] changed from 'Placed' to 'Preparing'.
```

### Why `shared_ptr` for observers?
The observer objects are held by both the `Order` (to notify them) and its front-end owner (`ConsoleApp` or the web server); tests may also keep a reference to inspect notifications. Shared ownership is exactly what `std::shared_ptr` models. The object is destroyed only when the last owner releases it.

### Why does the observer take an `std::ostream&`?
So the same class can print to the screen in the app (`std::cout`) or to a string in the tests (`std::ostringstream`). This makes notifications testable.

### Is "Placed" notified?
No. An order is **created** in the Placed state, and observers are attached right after creation. The requirement says notifications happen *after state transitions*, and creation is not a transition. The confirmation screen shows "Order #1001 created ... Status: Placed" instead. If asked, explain this choice.

### How to explain it confidently
> "The Order is the subject; the customer and the kitchen are observers. They subscribe with `attach()`. Whenever a transition succeeds, `changeState()` calls `notifyObservers()`, which sends the same `OrderStatusUpdate` to every observer, and each one reacts in its own way. Because Order only knows the interface, we could add a driver observer without touching Order."

---

## 9. How the four patterns work together

Follow one order from start to finish:

| Step | What happens | Pattern |
|---|---|---|
| 1 | `Pizza` is created, then wrapped by `CheeseDecorator`, then `DrinkDecorator` | **Decorator** |
| 2 | `Order(1001, std::move(meal_))` takes ownership of the decorated meal and starts in `PlacedState` | Decorator + **State** |
| 3 | `setPaymentStrategy(std::make_unique<CardPayment>(...))` | **Strategy** |
| 4 | `attach(customer)` and `attach(kitchen)` | **Observer** |
| 5 | `processPayment()` calls `paymentStrategy_->pay(getTotalPrice())`, and `getTotalPrice()` calls `meal_->getPrice()`, which walks through the decorators | **Strategy** uses **Decorator** |
| 6 | `startPreparing()` → `PlacedState` checks `order.isPaid()`, which was set by the strategy's result | **State** uses **Strategy**'s result |
| 7 | The state returns `PreparingState`; `changeState()` swaps it in and calls `notifyObservers()` | **State** triggers **Observer** |
| 8 | Each observer prints a message that includes `meal_->getDescription()` | **Observer** uses **Decorator** |

**The key insight:** the patterns are independent (each can change without affecting the others), but they cooperate through `Order`:
- The **price** for the Strategy comes from the Decorator.
- The **State** checks the result of the Strategy (paid or not).
- A successful **State** change triggers the Observers.
- The **Observers** describe the meal using the Decorator.

---

## 10. Step-by-step execution flow

What happens inside the program during a normal session:

1. **`main()`** (`src/main.cpp`) creates `ConsoleApp app(std::cin, std::cout, echoInput)` and calls `app.run()`. Everything is inside `try/catch` as a final safety net.
2. **`run()`** prints the banner, reads the customer's name (empty means "Guest"), then loops: show the main menu, read a choice from 0 to 7, call the matching function.
3. **Input validation:** `readMenuChoice()` calls `readLine()` and accepts only digits in the allowed range. Otherwise it prints `[!] Invalid option "..."` and asks again. If the input ends (Ctrl+Z / Ctrl+D or the end of a script file), `readLine()` throws `InputClosedError`, which `run()` catches to close politely.
4. **Option 1, `chooseMeal()`:** `meal_ = std::make_unique<Burger>()` or `std::make_unique<Pizza>()`.
5. **Option 2, `customizeMeal()`:** loops, wrapping `meal_` with a decorator for each choice and showing the new description and subtotal.
6. **Option 3, `selectPaymentMethod()`:** creates the chosen strategy. Constructor validation can throw `std::invalid_argument` (bad card, empty wallet ID, negative balance), which is caught and shown. The strategy is stored in `selectedPayment_`, or given to the existing order if a payment is being retried.
7. **Option 4, `confirmOrder()`:**
   - Creates `order_ = std::make_unique<Order>(nextOrderId_++, std::move(meal_))`. The order starts in `PlacedState`, and `meal_` is now empty.
   - `order_->setPaymentStrategy(std::move(selectedPayment_))`.
   - Creates the two observers with `std::make_shared` and attaches them.
   - `payAndReport()` → `order_->processPayment()` → shows `[Payment OK]` or `[Payment FAILED]`.
   - If the order is already paid, it calls `processPayment()` again just to show the "Duplicate payment rejected" protection.
8. **Option 5, `displayOrderDetails()`:** calls `order_->displayDetails(out_)` (or shows a preview before confirmation).
9. **Option 6, `trackOrder()`:** calls `startPreparing()`, `dispatch()` or `deliver()` on the order inside `try/catch (const InvalidStateTransition&)`. Success prints the observers' notifications; failure prints `[Rejected] ...`.
10. **Option 7, `startNewOrder()`:** asks for confirmation if the current order isn't delivered, then `reset()`s all smart pointers.
11. **Option 0:** the loop ends and `run()` returns. When `app` goes out of scope, every `unique_ptr` and `shared_ptr` automatically deletes what it owns, including every decorator layer. No manual cleanup is needed.

---

## 11. Important C++ concepts used

| Concept | Where | Short explanation |
|---|---|---|
| **Abstract class / interface** | `Meal`, `PaymentStrategy`, `OrderObserver`, `OrderState` | A class with pure virtual functions (`= 0`). It cannot be instantiated and defines a contract. |
| **Inheritance** | `Burger : public Meal`, `CardPayment : public PaymentStrategy`, ... | A "is-a" relationship. The child must implement the parent's pure virtual functions. |
| **Polymorphism** | `meal_->getPrice()`, `paymentStrategy_->pay(...)` | One call, different behaviour depending on the real object type, resolved at runtime through virtual functions. |
| **Encapsulation** | All data members are `private`; `changeState()` and `notifyObservers()` are private | Other code can only use the public methods, so the rules can't be bypassed. |
| **Abstraction** | `Order` uses only interfaces | Hides the details of which meal, payment or observer is used. |
| **Composition** | `MealDecorator` owns a `Meal`; `Order` owns meal, strategy and state | "Has-a" relationships expressed with `unique_ptr`. |
| **`std::unique_ptr`** | meal, strategy, state, order | Single owner; deletes automatically; cannot be copied, only moved. |
| **`std::shared_ptr`** | observers | Shared ownership; deleted when the last owner is gone. |
| **`std::make_unique` / `std::make_shared`** | everywhere objects are created | Create objects safely without writing `new`. |
| **`std::move`** | `std::make_unique<CheeseDecorator>(std::move(meal_))` | Transfers ownership of a `unique_ptr`; the source becomes empty. |
| **Virtual destructor** | every base class | Ensures the derived destructor runs when deleting through a base pointer. |
| **`override`** | every overriding method | The compiler checks that we really override a base method. |
| **`const` member functions** | `getPrice() const`, `getStatus() const`, ... | Promise that the function doesn't modify the object. |
| **`const&` parameters** | `const OrderStatusUpdate&`, `const Order&` | Pass without copying and without allowing modification. |
| **`static constexpr`** | `Burger::kBasePrice`, `CheeseDecorator::kPrice`, `PlacedState::kName` | Compile-time constants belonging to the class (implicitly `inline` in C++17). |
| **Exceptions** | `InvalidStateTransition`, `std::invalid_argument`, `std::logic_error` | Report errors that the caller must handle; caught in `ConsoleApp`. |
| **Custom exception class** | `class InvalidStateTransition : public std::logic_error { using std::logic_error::logic_error; };` | Reuses the parent constructor; lets `ConsoleApp` catch exactly state errors. |
| **Deleted copy operations** | `Order(const Order&) = delete;` | An order is unique and owns `unique_ptr` members, so copying is forbidden on purpose. |
| **`explicit` constructors** | `explicit CheeseDecorator(std::unique_ptr<Meal>)` | Prevents accidental implicit conversions. |
| **`[[noreturn]]`** | `OrderState::rejectTransition` | Tells the compiler the function always throws, so no `return` is needed after it. |
| **Forward declaration** | `class Order;` in `OrderState.h` | Avoids circular includes; a reference only needs the name. |
| **Include guards** | `#ifndef MEAL_H ... #endif` | Prevent a header from being included twice. |
| **Anonymous namespace** | helpers in `ConsoleApp.cpp`, `CardPayment.cpp` | Makes helpers private to that `.cpp` file. |
| **Streams as dependencies** | `ConsoleApp(std::istream&, std::ostream&)` | Makes the UI testable with string streams. |

---

## 12. Why smart pointers?

**The problem with raw pointers:** with `new`, someone must remember to call `delete` exactly once. If you forget, memory leaks. If you delete twice, the program crashes. If an exception is thrown between `new` and `delete`, the `delete` is skipped and memory leaks.

**Smart pointers delete automatically** when they go out of scope (this idea is called **RAII**: *Resource Acquisition Is Initialization*).

**`std::unique_ptr` (one owner)** is used when exactly one object owns another:
- `Order` owns its meal, payment strategy and state.
- `MealDecorator` owns the meal it wraps. When the outer decorator is destroyed, it destroys the next layer, which destroys the next, all the way down to the Pizza. The entire chain is cleaned up automatically.
- `ConsoleApp` owns the current `Order`.

**State replacement is automatic:** `state_ = std::move(newState);` destroys the old state object immediately. With raw pointers we would have to `delete` it manually.

**`std::shared_ptr` (shared owners)** is used for observers, because both the `Order` and the `ConsoleApp` (or test) need them.

**Proof:** we searched the code for `new` and `delete` and found none (only `= delete` on copy operations). All tests also ran under **AddressSanitizer**, which reported **no memory errors**.

---

## 13. Why virtual destructors and `override`?

### Virtual destructors
We delete objects through base-class pointers, for example a `std::unique_ptr<Meal>` that actually holds a `CheeseDecorator`. When that pointer is destroyed:

- **With** `virtual ~Meal()`, C++ calls `~CheeseDecorator()` first, which destroys its `wrappedMeal_` and therefore the whole chain, then `~Meal()`. Correct.
- **Without** it, deleting a derived object through a base pointer is *undefined behaviour*. Typically only `~Meal()` runs, the decorator's `wrappedMeal_` is never destroyed, and memory leaks.

That is why `Meal`, `PaymentStrategy`, `OrderState` and `OrderObserver` all declare `virtual ~X() = default;`. **Rule:** if a class has virtual functions and is used polymorphically, give it a virtual destructor.

### `override`
`override` asks the compiler to check that a function really overrides a virtual function from the base class. Without it, a small typo silently creates a *new* function instead:

```cpp
double getprice() const;            // typo: lowercase p, compiles but overrides nothing!
double getprice() const override;   // compiler ERROR: catches the typo
double getPrice() override;         // compiler ERROR: forgot const, signature doesn't match
```

Every overriding function in our project uses `override`.

---

## 14. 40 likely instructor questions with answers

### General and architecture

**Q1. What does your project do?**
A C++17 food ordering app with a console UI and a local browser UI. A customer orders a Burger or Pizza, adds extras, pays by card, cash or wallet, and tracks the order through Placed, Preparing, Out for Delivery and Delivered. Both interfaces use the same C++ domain classes, and the customer and kitchen are notified on status changes. It uses Decorator, Strategy, State and Observer.

**Q2. Why did you use design patterns at all?**
To keep the code easy to change. Each pattern isolates one thing that varies: the extras (Decorator), the payment method (Strategy), the status behaviour (State) and the subscribers (Observer). New features become new classes instead of edits to existing ones.

**Q3. Which class is the centre of the system, and why?**
`Order`. It holds one object from each pattern: `unique_ptr<Meal>`, `unique_ptr<PaymentStrategy>`, `unique_ptr<OrderState>`, and `vector<shared_ptr<OrderObserver>>`. It coordinates them while depending only on their interfaces.

**Q4. Why is the menu code in `ConsoleApp` and not in `Order` or `main`?**
Single Responsibility. `Order` holds business rules; `ConsoleApp` handles input and output. It also makes `Order` easy to test, and `ConsoleApp` itself is testable because it takes `istream&`/`ostream&`.

**Q5. Which SOLID principles does the project show?**
- **S**ingle Responsibility: each class has one job (for example `KitchenObserver` only reacts to updates).
- **O**pen/Closed: new extras, payments, states or observers are new classes; `Order` is not modified.
- **L**iskov Substitution: any `Meal` (plain or decorated) or any `PaymentStrategy` can be used wherever the base type is expected.
- **I**nterface Segregation: small, focused interfaces (`PaymentStrategy` has only 2 methods).
- **D**ependency Inversion: `Order` depends on abstractions, not on `CardPayment` or `Burger`.

**Q6. Does `Order` depend on any concrete class?**
Only on `PlacedState`, because every new order must start in that state (`state_(std::make_unique<PlacedState>())` in the constructor). Everything else is used through interfaces.

### Decorator

**Q7. Explain the Decorator pattern in your project.**
`Meal` is the interface. `Burger` and `Pizza` are plain meals. `MealDecorator` is a `Meal` that also owns another `Meal`. `CheeseDecorator`, `SauceDecorator` and `DrinkDecorator` each add their name and price on top of the wrapped meal's values. They can be stacked in any order and any number of times.

**Q8. Why not just use boolean fields like `hasCheese`?**
Booleans can't represent "double cheese". Every new extra would require editing the meal class (violating Open/Closed), and the price logic would become a long list of `if`s.

**Q9. Why does `MealDecorator` both inherit from `Meal` and contain a `Meal`?**
Inheriting makes a decorated meal usable anywhere a `Meal` is expected (`Order` doesn't notice the difference). Containing lets it delegate to the wrapped meal and add to its result.

**Q10. How is the price of "Pizza + Cheese + Sauce + Drink" calculated?**
The outermost decorator calls `MealDecorator::getPrice()` (which forwards inward) and adds its own price, recursively: 10.00 + 1.50 + 0.75 + 2.00 = $14.25. Test T05 checks it.

**Q11. Can a customer add the same extra twice?**
Yes. Each addition creates a new wrapper. Burger + Cheese + Cheese = $11.50 (test T06).

**Q12. What happens if someone wraps a null meal?**
The `MealDecorator` constructor throws `std::invalid_argument` (test T08). Its constructor is also `protected`, so only real decorators can be created.

**Q13. What is `getPriceBreakdown()` for?**
It returns a list of `PriceLine{item, price}` so we can print an itemised bill. Base meals return one line, and each decorator appends its own line. Test T07 checks that the lines sum to the total.

### Strategy

**Q14. Explain the Strategy pattern in your project.**
`PaymentStrategy` has `pay(amount)` and `getMethodName()`. `CardPayment`, `CashPayment` and `WalletPayment` implement it. `Order` stores a `unique_ptr<PaymentStrategy>` and calls `pay(getTotalPrice())` without knowing which method it is.

**Q15. How would you add PayPal?**
Create `class PayPalPayment : public PaymentStrategy` with `pay()` and `getMethodName()`, and add a menu option in `ConsoleApp`. `Order` doesn't change.

**Q16. Can the payment method change at runtime?**
Yes, before a successful payment: `setPaymentStrategy()` replaces the strategy (test T18). After a failed wallet payment, the user can pick another method and retry (tests T22 and T40). After a successful payment it is locked (test T21).

**Q17. How do you prevent paying twice?**
`Order::processPayment()` checks `paid_` first and throws `std::logic_error("... Duplicate payment rejected.")`. Test T19 also proves the wallet balance was deducted only once.

**Q18. Why does `pay()` return a `PaymentResult` instead of throwing on failure?**
A declined payment (for example, insufficient balance) is a normal business outcome, not a programming error, so we return `success = false` with a message. Exceptions are used for misuse, such as paying twice or paying with no method.

**Q19. Is real card data stored?**
No. `CardPayment` validates that there are 16 digits and keeps only the last four (`lastFourDigits_`). Everything is simulated.

**Q20. What is the difference between Strategy and State? They look similar.**
Both delegate to an object behind an interface. In **Strategy**, the *client chooses* the object, and strategies don't know about each other (the customer picks Card). In **State**, the *states themselves decide* the next state, and the object changes behaviour as it moves through a lifecycle (Placed returns Preparing).

### State

**Q21. Explain the State pattern in your project.**
`OrderState` has three transition methods. By default each one throws `InvalidStateTransition`. Each concrete state overrides only its one valid transition and returns the next state object. `Order` holds `unique_ptr<OrderState>`, delegates to it, and swaps in the returned state.

**Q22. How exactly are invalid transitions prevented?**
By *not overriding* them. For example, `PlacedState` does not override `deliver()`, so the base version runs and throws. There is no `switch` or status `if` anywhere for this.

**Q23. Why does a state return the next state instead of calling `order.setState()`?**
Three reasons. (1) `Order` doesn't need a public `setState()`, so nobody can jump to an illegal state. (2) It avoids destroying a state object while its own method is still running. (3) All notifications happen in one place, `changeState()`, after a successful transition.

**Q24. Where is the "must be paid before preparing" rule, and why there?**
In `PlacedState::startPreparing()`. It is a rule about leaving the Placed state, so it belongs to that state. The state reads `order.isPaid()` through a `const Order&`.

**Q25. What happens if the user tries to deliver before preparation?**
`Order::deliver()` calls `state_->deliver(*this)`; `PlacedState` doesn't override it, so `OrderState::deliver` throws "cannot mark as delivered an order whose status is 'Placed'". `changeState()` never runs, so the status stays Placed and no notification is sent (tests T26 and T33).

**Q26. What happens if you track an already delivered order?**
`DeliveredState` overrides no transitions, so all three requests throw, with the message "The order is complete; no further status changes are possible." `isFinal()` returns true (test T28).

**Q27. How would you add a "Cancelled" state?**
Create `CancelledState` (final, like Delivered), add a `cancel()` method to `OrderState` whose default throws, override `cancel()` in `PlacedState` (and maybe `PreparingState`) to return `CancelledState`, and add `Order::cancel()` that calls `changeState(state_->cancel(*this))`.

**Q28. Why is `InvalidStateTransition` derived from `std::logic_error`?**
Requesting an impossible transition is a logic error in how the object is used. Deriving from a standard exception means it can be caught as `std::exception` too, while `ConsoleApp` can catch this specific type to print `[Rejected]`.

### Observer

**Q29. Explain the Observer pattern in your project.**
`Order` is the subject, with `attach()`, `detach()` and `notifyObservers()`. `OrderObserver` is the interface with `update()`. `CustomerObserver` and `KitchenObserver` implement it. After every successful transition, `Order` sends an `OrderStatusUpdate` to all attached observers.

**Q30. When exactly are observers notified?**
Only inside `Order::changeState()`, after the new state has been stored. If a transition is rejected, an exception is thrown before `changeState()`, so no one is notified (test T33).

**Q31. How would you add a delivery driver who gets notified?**
Write `class DriverObserver : public OrderObserver` with `update()` and `getName()`, then `order.attach(std::make_shared<DriverObserver>(...))`. `Order` doesn't change.

**Q32. Why `shared_ptr` for observers but `unique_ptr` for everything else?**
Observers are used by both the `Order` and the `ConsoleApp`/tests, which is shared ownership. The meal, strategy and state belong to exactly one order, which is unique ownership.

**Q33. What happens if the same observer is attached twice, or a null one?**
Null throws `std::invalid_argument`. A duplicate is ignored (checked with `std::find`), so it won't receive double notifications (test T35).

**Q34. Why do observers receive an `OrderStatusUpdate` struct instead of the whole `Order`?**
It gives them exactly the data they need (id, meal description, old and new status) and keeps them independent of `Order`'s full interface. It also lets the kitchen show "from X to Y".

### C++ specifics

**Q35. Why are there no `new` or `delete` in the code?**
We use `std::make_unique` and `std::make_shared`. Smart pointers free memory automatically (RAII), even if an exception is thrown. This avoids leaks, double deletes and dangling pointers.

**Q36. Why do base classes have virtual destructors?**
Because we destroy derived objects through base pointers (`unique_ptr<Meal>` holding a `CheeseDecorator`). Without a virtual destructor, only the base destructor would run. That is undefined behaviour and would leak the wrapped meals.

**Q37. What does `override` do and why use it?**
It tells the compiler "this must override a base virtual function". If the name or signature doesn't match (for example, a missing `const`), compilation fails instead of silently creating a new function.

**Q38. What does `std::move(meal_)` do in `std::make_unique<CheeseDecorator>(std::move(meal_))`?**
A `unique_ptr` cannot be copied. `std::move` transfers ownership of the current meal into the new decorator, leaving `meal_` empty for a moment; then the decorator is assigned back to `meal_`.

**Q39. Why is `Order`'s copy constructor deleted?**
An order is a unique business object, and it owns `unique_ptr` members that can't be copied anyway. `= delete` makes the intent explicit and gives a clear compile error if someone tries.

**Q40. How did you test the project, and how do you know the tests are meaningful?**
41 automated tests (T01–T41) cover every pattern, the edge cases, full integration, and the console menus driven by scripted input. All pass with GCC and Clang, and under AddressSanitizer/UBSan. To show that the tests can catch bugs, we temporarily injected two faults into a copy (a wrong cheese price, and a disabled unpaid-order guard), and 9 tests failed. We also ran the real app with scripted sessions and checked browser checkout validation and a successful simulated order. Everything is documented in `TESTING_REPORT.md`.

### Bonus questions (if time allows)

- **Why `double` for money?** It keeps the code simple for a simulation. All our prices (8.50, 10.00, 1.50, 0.75, 2.00) are exact in binary because they are multiples of 0.25, so sums are exact. A real system would store integer cents. The tests compare with a tiny tolerance (`1e-9`) anyway.
- **Why `static constexpr` prices?** One clear place per price, known at compile time, and the UI reads the same constant (`CheeseDecorator::kPrice`) to print the menu, so the menu and the bill can never disagree.
- **Why does the program print only ASCII characters?** So it displays correctly in the Windows console, which may not show Unicode symbols properly.
- **How do I run the browser UI?** From the project folder run `cmake --build build`, then `.\build\FoodOrderingWebServer.exe`, and open `http://127.0.0.1:8080`. The local server must stay open; orders are in-memory and payments are simulated.

---

## 15. Common mistakes and how we avoided them

| Mistake | Why it's bad | What we did |
|---|---|---|
| Forgetting the virtual destructor in a base class | Derived destructor doesn't run → leaks / undefined behaviour | `virtual ~X() = default;` in `Meal`, `PaymentStrategy`, `OrderState`, `OrderObserver` |
| Missing `override` | Typos create new functions silently | `override` on every overriding method |
| Using raw `new`/`delete` | Leaks, double deletes, exception-unsafe | `make_unique` / `make_shared` only |
| Copying a `unique_ptr` | Compile error | `std::move` to transfer ownership |
| Using `meal_` after `std::move(meal_)` | It's empty, so dereferencing crashes | In `confirmOrder()` we only use `order_->getMeal()` after moving |
| Decorator that doesn't call the wrapped object | Loses the inner price/description | Each decorator calls `MealDecorator::getPrice()` first |
| Decorator not inheriting from `Meal` | It couldn't be wrapped again or stored as a `Meal` | `MealDecorator : public Meal` |
| State logic in a `switch` inside `Order` | Not the State pattern; fragile | Each state class owns its rule; defaults reject |
| State deleting itself inside its own method | Use-after-free crash | States *return* the next state; `Order` swaps it |
| Notifying observers before the transition is confirmed | Observers hear about changes that didn't happen | `notifyObservers()` runs only at the end of `changeState()` |
| Strategy chosen with `if/else` inside `Order` | Not the Strategy pattern | `Order` only calls `paymentStrategy_->pay()` |
| Allowing double payment | Customer charged twice | `paid_` check throws in `processPayment()` |
| Storing full card numbers | Privacy problem | Only the last 4 digits are kept |
| Crashing on bad input (`std::stoi("abc")`) | Program terminates | `parseInt()` checks digits first; `readAmount()` catches exceptions |
| Infinite loop when input ends | App hangs | `readLine()` throws `InputClosedError` on end of input; `run()` exits gracefully (test T41) |
| Mixing UI and logic | Hard to test and change | `ConsoleApp` vs `Order` separation |

---

## 16. One-page cheat sheet

```
DECORATOR  Meal <- Burger, Pizza
           Meal <- MealDecorator (owns unique_ptr<Meal>) <- Cheese(+1.50), Sauce(+0.75), Drink(+2.00)
           "Each extra wraps the meal and adds its price."   Pizza+C+S+D = 14.25

STRATEGY   PaymentStrategy <- CardPayment, CashPayment, WalletPayment
           Order::processPayment() -> paymentStrategy_->pay(getTotalPrice())
           "Swap how we pay without changing Order."  Pay twice -> logic_error

STATE      OrderState (defaults THROW) <- Placed -> Preparing -> OutForDelivery -> Delivered
           Each state overrides ONE valid move and RETURNS the next state.
           Placed->Preparing requires isPaid().   Delivered: isFinal() = true

OBSERVER   OrderObserver <- CustomerObserver, KitchenObserver
           Order::changeState(): state_ = next; notifyObservers(previous)
           "Notified only AFTER a successful transition."

ORDER      unique_ptr<Meal> | unique_ptr<PaymentStrategy> | unique_ptr<OrderState> | vector<shared_ptr<OrderObserver>>

C++        unique_ptr = one owner   shared_ptr = shared   virtual ~Base()   override   const   exceptions
TESTS      41/41 pass (GCC + Clang + ASan/UBSan). Mutation check: 2 injected bugs -> 9 failures.
WEB UI     cmake --build build; .\build\FoodOrderingWebServer.exe
           Open http://127.0.0.1:8080. Local-only; simulated payment; orders reset on exit.
```


Good luck in the discussion!
