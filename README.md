# Online Food Ordering System Using Design Patterns

A C++17 food ordering application with both a console interface and a local browser UI, built as a university project. The browser UI is served by a small C++ HTTP server and uses the same ordering classes as the console. The project uses four classic design patterns, each with a real job:

| Pattern | Job in this project | Key classes |
|---|---|---|
| **Decorator** | Add extras (cheese, sauce, drink) to a meal at runtime | `Meal`, `Burger`, `Pizza`, `MealDecorator`, `CheeseDecorator`, `SauceDecorator`, `DrinkDecorator` |
| **Strategy** | Pay by card, cash or wallet without changing `Order` | `PaymentStrategy`, `CardPayment`, `CashPayment`, `WalletPayment` |
| **State** | Move the order through Placed → Preparing → Out for Delivery → Delivered, and block invalid moves | `OrderState`, `PlacedState`, `PreparingState`, `OutForDeliveryState`, `DeliveredState` |
| **Observer** | Notify the customer and the kitchen after every status change | `OrderObserver`, `CustomerObserver`, `KitchenObserver` |

`Order` is the central class that holds one object from each pattern. `ConsoleApp` provides the terminal menus; `FoodOrderingWebServer` serves the browser interface and passes its requests to the same domain classes.

---

## Project structure

```
OnlineFoodOrderingSystem/
├── include/                 Header files (.h): one class per file
│   ├── Meal.h  Burger.h  Pizza.h
│   ├── MealDecorator.h  CheeseDecorator.h  SauceDecorator.h  DrinkDecorator.h
│   ├── PaymentStrategy.h  CardPayment.h  CashPayment.h  WalletPayment.h
│   ├── OrderState.h  PlacedState.h  PreparingState.h  OutForDeliveryState.h  DeliveredState.h
│   ├── OrderObserver.h  CustomerObserver.h  KitchenObserver.h
│   ├── Order.h  ConsoleApp.h  Formatting.h
├── src/                     Implementation files (.cpp), main.cpp and WebServer.cpp
├── web/                     Browser UI (HTML, CSS and JavaScript)
├── tests/
│   ├── TestFramework.h      Tiny self-written test framework (no external libraries)
│   ├── test_main.cpp        41 automated tests (T01-T41)
│   └── scripts/             Scripted keyboard input for demo runs
├── docs/
│   ├── UML_Diagram.md       Mermaid class, state and sequence diagrams
│   ├── Project_Report.md    Academic project report
│   ├── images/              Rendered PNGs of the diagrams
│   └── test_logs/           Real terminal output from the build and test runs
├── DISCUSSION_GUIDE.md      Study guide for the oral discussion (40 Q&A)
├── TESTING_REPORT.md        Evidence of compilation and testing
├── CMakeLists.txt
└── README.md
```

---

## Requirements

- A C++17 compiler: GCC 7+, Clang 5+, or Visual Studio 2017 (15.7)+
- CMake 3.10 or newer
- No external libraries

## Build and run with CMake (Linux / macOS / Windows with MinGW)

```bash
cmake -S . -B build
cmake --build build

./build/FoodOrderingApp          # run the application
./build/FoodOrderingTests        # run the 41 automated tests
cd build && ctest --output-on-failure   # run the tests through CTest
```

## Browser UI

The browser UI uses the same C++ ordering classes as the console application. Build and start the local server from the project directory (the directory containing `CMakeLists.txt`):

If PowerShell is in the downloaded parent directory, first enter the project folder:

```powershell
Set-Location .\OnlineFoodOrderingSystem
```

On Linux/macOS:

```bash
cmake -S . -B build
cmake --build build
./build/FoodOrderingWebServer
```

On Windows PowerShell:

```powershell
cmake -S . -B build
cmake --build build
.\build\FoodOrderingWebServer.exe
```

Then open `http://127.0.0.1:8080` in a browser. The server listens only on this computer; keep its terminal open while using the UI and press `Ctrl+C` to stop it. Orders are held in memory and reset when the server exits. Payments are simulated.

## Windows

**Visual Studio 2022 (recommended):** choose *File → Open → Folder…*, select the `OnlineFoodOrderingSystem` folder, and Visual Studio detects `CMakeLists.txt` automatically. Pick `FoodOrderingApp.exe`, `FoodOrderingTests.exe`, or `FoodOrderingWebServer.exe` from the *Select Startup Item* drop-down and press **F5**. For the browser UI, then open `http://127.0.0.1:8080`.

**Developer Command Prompt / PowerShell:**

```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\FoodOrderingApp.exe
.\build\Debug\FoodOrderingTests.exe
.\build\Debug\FoodOrderingWebServer.exe
```

Visual Studio puts executables and the matching web assets in a `Debug\` or `Release\` sub-folder. MinGW and Ninja put executables directly in `build\`.

**CLion / VS Code (CMake Tools extension):** open the project folder (the one containing `CMakeLists.txt`), let CMake configure, then run `FoodOrderingApp`, `FoodOrderingTests`, or `FoodOrderingWebServer`. For the browser UI, open `http://127.0.0.1:8080`.

**Without CMake (manual console build, g++/MinGW):**

```powershell
$sources = Get-ChildItem src -Filter *.cpp | Where-Object { $_.Name -ne 'WebServer.cpp' } | ForEach-Object FullName
g++ -std=c++17 -Wall -Wextra -Iinclude $sources -o FoodOrderingApp.exe
```

The manual command above builds only the console app. Use CMake to build the browser server and copy its web assets.

## Demo with scripted input

The `--echo` flag prints every line the program reads, so a transcript stays readable when input comes from a file:

```bash
./build/FoodOrderingApp --echo < tests/scripts/demo_full_journey.txt
./build/FoodOrderingApp --echo < tests/scripts/demo_edge_cases.txt
```

In PowerShell, use `Get-Content tests\scripts\demo_full_journey.txt | .\build\Debug\FoodOrderingApp.exe --echo`.

---

## Sample prices (simulation)

| Item | Price |
|---|---|
| Burger | $8.50 |
| Pizza | $10.00 |
| Extra Cheese | +$1.50 |
| Extra Sauce | +$0.75 |
| Drink | +$2.00 |

Each price is a `static constexpr` constant in its own class (for example `Burger::kBasePrice`, `CheeseDecorator::kPrice`). Extras can be added more than once.

**Examples:** Pizza + Cheese + Sauce + Drink = $14.25. Burger + Cheese + Cheese + Drink = $13.50.

## How to use the application

```
1. Choose Meal               Burger or Pizza
2. Customize Meal            Add Cheese / Sauce / Drink (repeat as needed), then Finish
3. Select Payment Method     Card (16 digits) / Cash on Delivery / Digital Wallet (ID + simulated balance)
4. Confirm Order (and pay)   Creates the order, subscribes Customer + Kitchen, processes the payment
5. Display Order Details     Itemised bill, total, payment method and result, status, subscribers
6. Track Order               Move to Preparing / Out for Delivery / Delivered
7. Start a New Order
0. Exit
```

**Business rules:**
- The kitchen cannot start preparing an unpaid order.
- Status can only move forward one step at a time. Invalid moves are rejected with a clear message.
- An order cannot be paid twice, and its payment method cannot change after it is paid.
- If a payment fails (for example, the wallet balance is too low), choose another method (3) and confirm again (4).
- The customer and the kitchen are notified only after a successful status change.

All payments are **simulated**. No real money or payment gateway is involved, and only the last 4 digits of a card number are stored.

## Documentation

- [`docs/UML_Diagram.md`](docs/UML_Diagram.md): class diagram, state machine and sequence diagram
- [`docs/Project_Report.md`](docs/Project_Report.md): full academic report
- [`DISCUSSION_GUIDE.md`](DISCUSSION_GUIDE.md): explanations and 40 likely instructor questions with answers
- [`TESTING_REPORT.md`](TESTING_REPORT.md): compiler, commands, test cases, real results
