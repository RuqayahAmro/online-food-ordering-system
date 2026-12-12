# Testing Report: Online Food Ordering System

This report records **how the project was compiled and tested, and what actually happened**. The original terminal logs below are from the console-only version tested on 11 December 2026 and are copied from `docs/test_logs/`; the test-results table is generated from `docs/test_logs/02_unit_tests_output.txt`. The browser UI was added afterward; its current Windows build, CTest and browser checks are recorded in section 7.3.

For public sharing, the sample customer name and phone-like wallet ID in the test fixtures and saved transcripts have been replaced with `Demo Customer` and `wallet-test-01`; these remain synthetic test values.

---

## 1. Test environment

| Item | Value |
|---|---|
| Operating system | Ubuntu 24.04.5 LTS, Linux kernel 6.18 (x86_64), a cloud Linux workspace |
| Primary compiler | GCC (g++) 13.3.0 (`g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`) |
| Second compiler | Clang 18.1.3 (`Ubuntu clang version 18.1.3 (1ubuntu1)`) |
| Build system | CMake 3.28.3 (Unix Makefiles generator) |
| C++ standard | **C++17**: `CMAKE_CXX_STANDARD 17`, `CMAKE_CXX_STANDARD_REQUIRED ON`, `CMAKE_CXX_EXTENSIONS OFF`. Verified that the compile flags contain `-std=c++17` (in `build/CMakeFiles/food_ordering_core.dir/flags.make`). |
| Warning flags | `-Wall -Wextra -Wpedantic` (always); `-Werror` added in the sanitizer and Clang verification builds |
| Test framework | Self-written, `tests/TestFramework.h` (no external libraries), registered with CTest |
| Date of runs | 11 December 2026 |

---

## 2. Build commands

```bash
# Configure (Debug) and build with GCC
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build

# Run the automated tests directly and through CTest
./build/FoodOrderingTests
cd build && ctest --output-on-failure

# Memory and undefined-behaviour check (GCC + AddressSanitizer + UBSan, warnings as errors)
cmake -S . -B /tmp/asan -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer -Werror"
cmake --build /tmp/asan && /tmp/asan/FoodOrderingTests

# Second compiler (Clang, warnings as errors)
CXX=clang++ cmake -S . -B /tmp/clangb -DCMAKE_CXX_FLAGS="-Werror"
cmake --build /tmp/clangb && /tmp/clangb/FoodOrderingTests

# Interactive application driven by scripted keyboard input
./build/FoodOrderingApp --echo < tests/scripts/demo_full_journey.txt
./build/FoodOrderingApp --echo < tests/scripts/demo_edge_cases.txt

# Browser UI (from the project directory)
cmake --build build
./build/FoodOrderingWebServer
# Open http://127.0.0.1:8080 in a browser; stop the server with Ctrl+C
```

On Windows PowerShell, run `.\build\FoodOrderingWebServer.exe` instead of `./build/FoodOrderingWebServer`. If the terminal opens in the downloaded parent directory, first enter the project folder with `Set-Location .\OnlineFoodOrderingSystem`. Keep the server process open while using the browser UI.

---

## 3. Compilation results

The following rows document the original 11 December 2026 console-only builds; at that time the web-server target did not exist. Current Windows build and browser UI verification are recorded in section 7.3.

| Build | Result | Warnings | Errors |
|---|---|---|---|
| GCC 13.3, Debug, `-Wall -Wextra -Wpedantic` | Built all 3 targets (`food_ordering_core`, `FoodOrderingApp`, `FoodOrderingTests`) | **0** | **0** |
| GCC 13.3 + ASan/UBSan + `-Werror` | Built all 3 targets | **0** | **0** |
| Clang 18.1 + `-Wall -Wextra -Wpedantic -Werror` | Built all 3 targets | **0** | **0** |

Additional static checks performed:
- Searched `src/` and `include/` for the words `new` and `delete`: **no raw `new`/`delete`** (the only `delete` is `= delete` on `Order`'s copy operations).
- Searched all source files and both program-output transcripts for non-ASCII characters: **none** (so the output displays correctly in the Windows console).

**Raw GCC build output** (`docs/test_logs/01_build_output.txt`):

```text
$ cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
-- The CXX compiler identification is GNU 13.3.0
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Configuring done (0.2s)
-- Generating done (0.0s)
-- Build files have been written to: /home/claude/OnlineFoodOrderingSystem/build
$ cmake --build build
[  4%] Building CXX object CMakeFiles/food_ordering_core.dir/src/Burger.cpp.o
[  8%] Building CXX object CMakeFiles/food_ordering_core.dir/src/Pizza.cpp.o
[ 12%] Building CXX object CMakeFiles/food_ordering_core.dir/src/MealDecorator.cpp.o
[ 16%] Building CXX object CMakeFiles/food_ordering_core.dir/src/CheeseDecorator.cpp.o
[ 20%] Building CXX object CMakeFiles/food_ordering_core.dir/src/SauceDecorator.cpp.o
[ 25%] Building CXX object CMakeFiles/food_ordering_core.dir/src/DrinkDecorator.cpp.o
[ 29%] Building CXX object CMakeFiles/food_ordering_core.dir/src/Formatting.cpp.o
[ 33%] Building CXX object CMakeFiles/food_ordering_core.dir/src/CardPayment.cpp.o
[ 37%] Building CXX object CMakeFiles/food_ordering_core.dir/src/CashPayment.cpp.o
[ 41%] Building CXX object CMakeFiles/food_ordering_core.dir/src/WalletPayment.cpp.o
[ 45%] Building CXX object CMakeFiles/food_ordering_core.dir/src/OrderState.cpp.o
[ 50%] Building CXX object CMakeFiles/food_ordering_core.dir/src/PlacedState.cpp.o
[ 54%] Building CXX object CMakeFiles/food_ordering_core.dir/src/PreparingState.cpp.o
[ 58%] Building CXX object CMakeFiles/food_ordering_core.dir/src/OutForDeliveryState.cpp.o
[ 62%] Building CXX object CMakeFiles/food_ordering_core.dir/src/DeliveredState.cpp.o
[ 66%] Building CXX object CMakeFiles/food_ordering_core.dir/src/CustomerObserver.cpp.o
[ 70%] Building CXX object CMakeFiles/food_ordering_core.dir/src/KitchenObserver.cpp.o
[ 75%] Building CXX object CMakeFiles/food_ordering_core.dir/src/Order.cpp.o
[ 79%] Building CXX object CMakeFiles/food_ordering_core.dir/src/ConsoleApp.cpp.o
[ 83%] Linking CXX static library libfood_ordering_core.a
[ 83%] Built target food_ordering_core
[ 87%] Building CXX object CMakeFiles/FoodOrderingApp.dir/src/main.cpp.o
[ 91%] Linking CXX executable FoodOrderingApp
[ 91%] Built target FoodOrderingApp
[ 95%] Building CXX object CMakeFiles/FoodOrderingTests.dir/tests/test_main.cpp.o
[100%] Linking CXX executable FoodOrderingTests
[100%] Built target FoodOrderingTests
```

---

## 4. Automated test cases: expected vs. actual

`FoodOrderingTests` contains 41 test cases. The **Actual** column is taken directly from the real output in section 5.

| ID | Test | Expected result | Actual |
|---|---|---|---|
| T01 | Decorator: Burger creation (description and base price) | Description "Burger", price $8.50, 1 breakdown line | **PASS** |
| T02 | Decorator: Pizza creation (description and base price) | Description "Pizza", price $10.00, 1 breakdown line | **PASS** |
| T03 | Decorator: adding one decorator (Burger + Cheese) | "Burger + Extra Cheese", $10.00 | **PASS** |
| T04 | Decorator: each decorator adds its own name and price | Pizza+Sauce = $10.75, Pizza+Drink = $12.00, correct descriptions | **PASS** |
| T05 | Decorator: combining Cheese + Sauce + Drink on a Pizza | "Pizza + Extra Cheese + Extra Sauce + Drink", $14.25, 4 lines in order | **PASS** |
| T06 | Decorator edge case: adding the same extra twice (double cheese) | "Burger + Extra Cheese + Extra Cheese", $11.50, 3 lines | **PASS** |
| T07 | Decorator: itemised breakdown always sums to the total price | Sum of breakdown lines = total = $12.00 | **PASS** |
| T08 | Decorator edge case: wrapping a null meal throws invalid_argument | std::invalid_argument | **PASS** |
| T09 | Order: total price equals the decorated meal price | Order total $12.00 = meal price | **PASS** |
| T10 | Order edge case: creating an order without a meal throws | std::invalid_argument | **PASS** |
| T11 | Strategy: card payment succeeds and masks the card number | Success; masked "**** **** **** 1234"; message has $12.50 | **PASS** |
| T12 | Strategy edge case: invalid card numbers are rejected | std::invalid_argument for "1234", letters, empty | **PASS** |
| T13 | Strategy: cash on delivery payment succeeds | Success; message has $9.25 | **PASS** |
| T14 | Strategy: wallet payment succeeds and deducts the balance | Success; balance 50.00 -> 35.75 | **PASS** |
| T15 | Strategy edge case: wallet with insufficient balance fails safely | Failure "Insufficient..."; balance stays $5.00 | **PASS** |
| T16 | Strategy edge case: wallet requires an ID and a non-negative balance | std::invalid_argument for empty ID / negative balance | **PASS** |
| T17 | Strategy: Order works with every strategy through the same interface | Card, cash, wallet all succeed via the same Order code | **PASS** |
| T18 | Strategy: switching the payment method before paying | Method replaced by Card before paying; payment succeeds | **PASS** |
| T19 | Strategy edge case: paying twice is rejected and charges only once | 2nd payment throws logic_error; wallet charged once (11.50) | **PASS** |
| T20 | Strategy edge case: paying without a payment method throws | std::logic_error; order stays unpaid | **PASS** |
| T21 | Strategy edge case: changing the payment method after paying throws | logic_error after paid; invalid_argument for null | **PASS** |
| T22 | Strategy: failed payment can be retried with another method | Wallet fails, cash then succeeds | **PASS** |
| T23 | State: a new order starts in 'Placed' | Status "Placed", not delivered | **PASS** |
| T24 | State: successful transitions Placed -> Preparing -> Out for Delivery -> Delivered | Placed -> Preparing -> Out for Delivery -> Delivered | **PASS** |
| T25 | State edge case: cannot start preparing before payment | InvalidStateTransition; stays Placed | **PASS** |
| T26 | State edge case: delivering before preparation is rejected | deliver/dispatch from Placed throw; stays Placed | **PASS** |
| T27 | State edge case: skipping a step or going backwards is rejected | Skip, repeat and backward moves throw | **PASS** |
| T28 | State edge case: tracking an already delivered order is rejected | All 3 actions throw on Delivered | **PASS** |
| T29 | State: rejection message explains the current status and next step | Message mentions "Placed" and next step "Preparing" | **PASS** |
| T30 | Observer: customer receives every status change | 3 customer messages, correct statuses, name and id | **PASS** |
| T31 | Observer: kitchen receives every status change with old and new status | 3 kitchen messages with "from X to Y" | **PASS** |
| T32 | Observer: customer and kitchen are both notified on one transition | 1 message each after one transition | **PASS** |
| T33 | Observer: no notification is sent for a rejected transition | 0 notifications, empty output | **PASS** |
| T34 | Observer: a detached observer stops receiving notifications | Customer 2 messages, kitchen 1 (after detach) | **PASS** |
| T35 | Observer edge case: null observer rejected, duplicate attach ignored | null throws; duplicate ignored (count 1) | **PASS** |
| T36 | Integration: Decorator + Strategy + State + Observer in one order | $14.25 paid by wallet (5.75 left), 3+3 notifications, details correct | **PASS** |
| T37 | Console edge case: invalid menu options are rejected and re-asked | "9", "abc", "", "-1" rejected; app exits normally | **PASS** |
| T38 | Console integration: full customer journey through the menus | $13.50, payment OK, duplicate rejected, early delivery rejected, 6 notifications, Delivered | **PASS** |
| T39 | Console edge cases: actions in the wrong order are refused politely | Three "please ... first" refusals | **PASS** |
| T40 | Console: failed wallet payment, then retry with card | Wallet fails, preparing rejected, bad card rejected, card charged $10.00 | **PASS** |
| T41 | Console edge case: unexpected end of input closes the app gracefully | "Input ended", returns normally | **PASS** |

### Coverage of the required test list

| Required test (from the assignment) | Test IDs |
|---|---|
| 1. Burger creation | T01 |
| 2. Pizza creation | T02 |
| 3. Adding one decorator | T03, T04 |
| 4. Combining multiple decorators | T05, T07 |
| 5. Correct total price calculation | T05, T06, T07, T09, T36, T38 |
| 6. Each payment strategy | T11, T13, T14, T17 |
| 7. Successful state transitions | T24 |
| 8. Rejection of invalid state transitions | T25, T26, T27, T28, T29 |
| 9. Customer observer notifications | T30, T32 |
| 10. Kitchen observer notifications | T31, T32 |
| 11. Full integration of all four patterns | T36, T38 |
| Edge: delivering before preparation | T26, T38 |
| Edge: paying twice | T19, T38 |
| Edge: invalid menu option | T37 |
| Edge: adding multiple extras | T05, T06, T38 |
| Edge: tracking an already delivered order | T28, T38 |
| Extra: preparing an unpaid order | T25, T40 |
| Extra: invalid card / wallet data | T12, T16, T40 |
| Extra: insufficient wallet balance and retry | T15, T22, T40 |
| Extra: no notification on rejected transition | T33 |
| Extra: end of input handled gracefully | T41 |

---

## 5. Actual test output

**GCC build: `./build/FoodOrderingTests`** (`docs/test_logs/02_unit_tests_output.txt`):

```text
Running 41 tests...

[PASS] T01 Decorator: Burger creation (description and base price)
[PASS] T02 Decorator: Pizza creation (description and base price)
[PASS] T03 Decorator: adding one decorator (Burger + Cheese)
[PASS] T04 Decorator: each decorator adds its own name and price
[PASS] T05 Decorator: combining Cheese + Sauce + Drink on a Pizza
[PASS] T06 Decorator edge case: adding the same extra twice (double cheese)
[PASS] T07 Decorator: itemised breakdown always sums to the total price
[PASS] T08 Decorator edge case: wrapping a null meal throws invalid_argument
[PASS] T09 Order: total price equals the decorated meal price
[PASS] T10 Order edge case: creating an order without a meal throws
[PASS] T11 Strategy: card payment succeeds and masks the card number
[PASS] T12 Strategy edge case: invalid card numbers are rejected
[PASS] T13 Strategy: cash on delivery payment succeeds
[PASS] T14 Strategy: wallet payment succeeds and deducts the balance
[PASS] T15 Strategy edge case: wallet with insufficient balance fails safely
[PASS] T16 Strategy edge case: wallet requires an ID and a non-negative balance
[PASS] T17 Strategy: Order works with every strategy through the same interface
[PASS] T18 Strategy: switching the payment method before paying
[PASS] T19 Strategy edge case: paying twice is rejected and charges only once
[PASS] T20 Strategy edge case: paying without a payment method throws
[PASS] T21 Strategy edge case: changing the payment method after paying throws
[PASS] T22 Strategy: failed payment can be retried with another method
[PASS] T23 State: a new order starts in 'Placed'
[PASS] T24 State: successful transitions Placed -> Preparing -> Out for Delivery -> Delivered
[PASS] T25 State edge case: cannot start preparing before payment
[PASS] T26 State edge case: delivering before preparation is rejected
[PASS] T27 State edge case: skipping a step or going backwards is rejected
[PASS] T28 State edge case: tracking an already delivered order is rejected
[PASS] T29 State: rejection message explains the current status and next step
[PASS] T30 Observer: customer receives every status change
[PASS] T31 Observer: kitchen receives every status change with old and new status
[PASS] T32 Observer: customer and kitchen are both notified on one transition
[PASS] T33 Observer: no notification is sent for a rejected transition
[PASS] T34 Observer: a detached observer stops receiving notifications
[PASS] T35 Observer edge case: null observer rejected, duplicate attach ignored
[PASS] T36 Integration: Decorator + Strategy + State + Observer in one order
[PASS] T37 Console edge case: invalid menu options are rejected and re-asked
[PASS] T38 Console integration: full customer journey through the menus
[PASS] T39 Console edge cases: actions in the wrong order are refused politely
[PASS] T40 Console: failed wallet payment, then retry with card
[PASS] T41 Console edge case: unexpected end of input closes the app gracefully

========================================
Total: 41 | Passed: 41 | Failed: 0
========================================
```

**CTest** (`docs/test_logs/03_ctest_output.txt`):

```text
Test project /home/claude/OnlineFoodOrderingSystem/build
    Start 1: AllUnitAndIntegrationTests
1/1 Test #1: AllUnitAndIntegrationTests .......   Passed    0.00 sec

100% tests passed, 0 tests failed out of 1

Total Test time (real) =   0.00 sec
```

**AddressSanitizer + UndefinedBehaviorSanitizer + `-Werror`** (`docs/test_logs/05_sanitizer_werror_output.txt`). The sanitizers were also active while the full edge-case session of the real application ran:

```text
$ cmake -S . -B /tmp/asan -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer -Werror"
-- Build files have been written to: /tmp/asan
$ cmake --build /tmp/asan
[ 83%] Built target food_ordering_core
[ 95%] Built target FoodOrderingApp
[100%] Built target FoodOrderingTests
$ /tmp/asan/FoodOrderingTests
========================================
Total: 41 | Passed: 41 | Failed: 0
========================================
exit code: 0
sanitizer reports found: 0
$ /tmp/asan/FoodOrderingApp --echo < tests/scripts/demo_edge_cases.txt
exit code: 0, sanitizer reports found: 0
```

**Clang 18 + `-Werror`** (`docs/test_logs/06_clang_build_output.txt`):

```text
$ CXX=clang++ cmake -S . -B /tmp/clangb -DCMAKE_CXX_FLAGS="-Werror"
-- The CXX compiler identification is Clang 18.1.3
-- Build files have been written to: /tmp/clangb
$ cmake --build /tmp/clangb
[ 83%] Built target food_ordering_core
[ 95%] Built target FoodOrderingApp
[100%] Built target FoodOrderingTests
$ /tmp/clangb/FoodOrderingTests
========================================
Total: 41 | Passed: 41 | Failed: 0
========================================
exit code: 0
```

---

## 6. Do the tests actually detect bugs? (mutation check)

A test suite that always passes proves nothing unless it can also fail. To check this, two realistic bugs were injected into a **temporary copy** of the project (the delivered code was not modified):

1. The cheese price was changed from $1.50 to $1.25 (a Decorator / pricing bug).
2. The rule "an unpaid order cannot start preparing" was disabled (a State / Strategy business-rule bug).

**Result: 9 of the 41 tests failed, as expected.** The failures point exactly at the decorator pricing, the unpaid-order guard, the "no notification on rejected transition" rule, the full integration test, and two console scenarios.

```text
MUTATION CHECK - run on a temporary COPY of the project; the delivered code is NOT changed.
Fault 1: include/CheeseDecorator.h   kPrice = 1.50  ->  kPrice = 1.25
Fault 2: src/PlacedState.cpp        if (!order.isPaid())  ->  if (false && !order.isPaid())   (unpaid guard disabled)
Purpose: prove that the test suite detects real faults.
$ ./build/FoodOrderingTests
Running 41 tests...

[PASS] T01 Decorator: Burger creation (description and base price)
[PASS] T02 Decorator: Pizza creation (description and base price)
[FAIL] T03 Decorator: adding one decorator (Burger + Cheese)
       /tmp/mut/tests/test_main.cpp:56: CHECK_NEAR failed: meal->getPrice() actual 9.75, expected 10
[PASS] T04 Decorator: each decorator adds its own name and price
[FAIL] T05 Decorator: combining Cheese + Sauce + Drink on a Pizza
       /tmp/mut/tests/test_main.cpp:73: CHECK_NEAR failed: meal->getPrice() actual 14, expected 14.25
[FAIL] T06 Decorator edge case: adding the same extra twice (double cheese)
       /tmp/mut/tests/test_main.cpp:88: CHECK_NEAR failed: meal->getPrice() actual 11, expected 11.5
[PASS] T07 Decorator: itemised breakdown always sums to the total price
[PASS] T08 Decorator edge case: wrapping a null meal throws invalid_argument
[FAIL] T09 Order: total price equals the decorated meal price
       /tmp/mut/tests/test_main.cpp:114: CHECK_NEAR failed: order.getTotalPrice() actual 11.75, expected 12
[PASS] T10 Order edge case: creating an order without a meal throws
[PASS] T11 Strategy: card payment succeeds and masks the card number
[PASS] T12 Strategy edge case: invalid card numbers are rejected
[PASS] T13 Strategy: cash on delivery payment succeeds
[PASS] T14 Strategy: wallet payment succeeds and deducts the balance
[PASS] T15 Strategy edge case: wallet with insufficient balance fails safely
[PASS] T16 Strategy edge case: wallet requires an ID and a non-negative balance
[PASS] T17 Strategy: Order works with every strategy through the same interface
[PASS] T18 Strategy: switching the payment method before paying
[PASS] T19 Strategy edge case: paying twice is rejected and charges only once
[PASS] T20 Strategy edge case: paying without a payment method throws
[PASS] T21 Strategy edge case: changing the payment method after paying throws
[PASS] T22 Strategy: failed payment can be retried with another method
[PASS] T23 State: a new order starts in 'Placed'
[PASS] T24 State: successful transitions Placed -> Preparing -> Out for Delivery -> Delivered
[FAIL] T25 State edge case: cannot start preparing before payment
       /tmp/mut/tests/test_main.cpp:257: order.startPreparing() did not throw InvalidStateTransition
[PASS] T26 State edge case: delivering before preparation is rejected
[PASS] T27 State edge case: skipping a step or going backwards is rejected
[PASS] T28 State edge case: tracking an already delivered order is rejected
[PASS] T29 State: rejection message explains the current status and next step
[PASS] T30 Observer: customer receives every status change
[PASS] T31 Observer: kitchen receives every status change with old and new status
[PASS] T32 Observer: customer and kitchen are both notified on one transition
[FAIL] T33 Observer: no notification is sent for a rejected transition
       /tmp/mut/tests/test_main.cpp:365: order.startPreparing() did not throw InvalidStateTransition
[PASS] T34 Observer: a detached observer stops receiving notifications
[PASS] T35 Observer edge case: null observer rejected, duplicate attach ignored
[FAIL] T36 Integration: Decorator + Strategy + State + Observer in one order
       /tmp/mut/tests/test_main.cpp:424: CHECK_NEAR failed: walletView->getBalance() actual 6, expected 5.75
[PASS] T37 Console edge case: invalid menu options are rejected and re-asked
[FAIL] T38 Console integration: full customer journey through the menus
       /tmp/mut/tests/test_main.cpp:481: CHECK_CONTAINS failed: text does not contain "$13.50"
[PASS] T39 Console edge cases: actions in the wrong order are refused politely
[FAIL] T40 Console: failed wallet payment, then retry with card
       /tmp/mut/tests/test_main.cpp:521: CHECK_CONTAINS failed: text does not contain "cannot start preparing because the payment has not been completed"
[PASS] T41 Console edge case: unexpected end of input closes the app gracefully

========================================
Total: 41 | Passed: 32 | Failed: 9
========================================
exit code: 1
```

---

## 7. Manual / end-to-end testing of the real application

The real `FoodOrderingApp` executable was run twice, with keyboard input supplied from a script file (`--echo` prints each input line so the transcript is readable). The complete transcripts are in `docs/test_logs/07_app_full_journey_output.txt` (234 lines) and `docs/test_logs/08_app_edge_cases_output.txt` (441 lines). Both runs ended with exit code 0.

### 7.1 Session A: main customer journey (`tests/scripts/demo_full_journey.txt`)

Steps: name "Demo Customer" → Pizza → add Cheese, Sauce, Drink → Card `4242 4242 4242 4242` → preview → confirm → Preparing → Out for Delivery → Delivered → order details → exit.

| Check | Expected | Actual (from transcript) | Result |
|---|---|---|---|
| Running subtotal while customising | $10.00 → $11.50 → $12.25 → $14.25 | Exactly these values printed | PASS |
| Itemised bill | Pizza $10.00, Extra Cheese $1.50, Extra Sauce $0.75, Drink $2.00, TOTAL $14.25 | Same | PASS |
| Card payment | Card masked, charged $14.25 | `[Payment OK] Card **** **** **** 4242 was charged $14.25. Payment approved (simulated).` | PASS |
| 3 transitions, 2 notifications each | 6 notification lines, customer + kitchen | 6 lines present, in the correct order | PASS |
| Final details | Status Delivered, PAID, subscribers Customer (Demo Customer), Kitchen | Same | PASS |

Key excerpt:

```text
Select an option: 4
  Order #1001 created for Demo Customer: Pizza + Extra Cheese + Extra Sauce + Drink | Total: $14.25 | Status: Placed
  Subscribed to status updates: Customer and Kitchen.
  Processing payment of $14.25 via Credit/Debit Card...
  [Payment OK] Card **** **** **** 4242 was charged $14.25. Payment approved (simulated).
  Order #1001 is placed and paid. Use option 6 to track it.
Select an option: 6
Your choice: 1
  [Notification -> Customer] Hi Demo Customer, your order #1001 (Pizza + Extra Cheese + Extra Sauce + Drink) is now 'Preparing'.
  [Notification -> Kitchen ] Order #1001 [Pizza + Extra Cheese + Extra Sauce + Drink] changed from 'Placed' to 'Preparing'.
  Status updated successfully. Current status: Preparing
Your choice: 2
  [Notification -> Customer] Hi Demo Customer, your order #1001 (Pizza + Extra Cheese + Extra Sauce + Drink) is now 'Out for Delivery'.
  [Notification -> Kitchen ] Order #1001 [Pizza + Extra Cheese + Extra Sauce + Drink] changed from 'Preparing' to 'Out for Delivery'.
  Status updated successfully. Current status: Out for Delivery
Your choice: 3
  [Notification -> Customer] Hi Demo Customer, your order #1001 (Pizza + Extra Cheese + Extra Sauce + Drink) is now 'Delivered'.
  [Notification -> Kitchen ] Order #1001 [Pizza + Extra Cheese + Extra Sauce + Drink] changed from 'Out for Delivery' to 'Delivered'.
  Status updated successfully. Current status: Delivered
```

### 7.2 Session B: edge cases (`tests/scripts/demo_edge_cases.txt`)

| # | Action | Expected | Actual (from transcript) | Result |
|---|---|---|---|---|
| 1 | Enter `9` and `hello` in the main menu | Rejected, asked again | `[!] Invalid option "9"...`, `[!] Invalid option "hello"...` | PASS |
| 2 | Customise before choosing a meal | Refused | `[!] Please choose a meal first (option 1).` | PASS |
| 3 | Track before any order exists | Refused | `[!] There is no confirmed order to track...` | PASS |
| 4 | Burger + Cheese ×3 + Drink | $8.50 + 3×$1.50 + $2.00 = $15.00 | Total $15.00 | PASS |
| 5 | Confirm without a payment method | Refused | `[!] Please select a payment method first (option 3).` | PASS |
| 6 | Wallet with $10.00 for a $15.00 order | Payment fails, order unpaid | `[Payment FAILED] Insufficient wallet balance: wallet wallet-test-01 has $10.00 but the order costs $15.00.` | PASS |
| 7 | Move to Preparing while unpaid | Rejected | `[Rejected] ... cannot start preparing because the payment has not been completed.` | PASS |
| 8 | Move to Delivered while Placed | Rejected | `[Rejected] Invalid transition: cannot mark as delivered an order whose status is 'Placed'...` | PASS |
| 9 | Card number `12345` | Rejected, method unchanged | `[!] Invalid card number: it must contain exactly 16 digits. Payment method not changed.` | PASS |
| 10 | Switch to Cash and confirm again | Payment succeeds | `[Payment OK] Cash on delivery confirmed. Please have $15.00 ready...` | PASS |
| 11 | Confirm again (pay twice) | Rejected | `[!] Order #1001 has already been paid. Duplicate payment rejected.` | PASS |
| 12 | Change payment method after paying | Refused | `[!] Order #1001 is already paid. The payment method can no longer be changed.` | PASS |
| 13 | Delivered / Out for Delivery while Placed | Both rejected | Two `[Rejected]` lines | PASS |
| 14 | Preparing → Out for Delivery → Delivered | 3 successful transitions, 6 notifications | Present | PASS |
| 15 | Delivered / Out for Delivery on a delivered order | Rejected | `...whose status is 'Delivered'. The order is complete; no further status changes are possible.` | PASS |
| 16 | Start a new order, then exit | Reset, then goodbye | `Ready for a new order.` then `Goodbye!` | PASS |

Key lines from Session B (`grep` of the transcript, line numbers on the left):

```text
18:  [!] Invalid option "9". Please enter a number between 0 and 7.
20:  [!] Invalid option "hello". Please enter a number between 0 and 7.
22:  [!] Please choose a meal first (option 1).
35:  [!] There is no confirmed order to track. Confirm an order first (option 4).
111:  Customization finished: Burger + Extra Cheese + Extra Cheese + Extra Cheese + Drink = $15.00
124:  [!] Please select a payment method first (option 3).
162:  [Payment FAILED] Insufficient wallet balance: wallet wallet-test-01 has $10.00 but the order costs $15.00.
185:  [Rejected] Invalid transition: order #1001 cannot start preparing because the payment has not been completed.
195:  [Rejected] Invalid transition: cannot mark as delivered an order whose status is 'Placed'. Next valid step: move to 'Preparing' (requires a completed payment).
225:  [!] Invalid card number: it must contain exactly 16 digits. Payment method not changed.
260:  [Payment OK] Cash on delivery confirmed. Please have $15.00 ready for the courier (simulated).
274:  [!] Order #1001 has already been paid. Duplicate payment rejected.
287:  [!] Order #1001 is already paid. The payment method can no longer be changed.
309:  [Rejected] Invalid transition: cannot mark as delivered an order whose status is 'Placed'. Next valid step: move to 'Preparing' (requires a completed payment).
319:  [Rejected] Invalid transition: cannot send out for delivery an order whose status is 'Placed'. Next valid step: move to 'Preparing' (requires a completed payment).
329:  [Notification -> Customer] Hi Demo Customer, your order #1001 (Burger + Extra Cheese + Extra Cheese + Extra Cheese + Drink) is now 'Preparing'.
330:  [Notification -> Kitchen ] Order #1001 [Burger + Extra Cheese + Extra Cheese + Extra Cheese + Drink] changed from 'Placed' to 'Preparing'.
341:  [Notification -> Customer] Hi Demo Customer, your order #1001 (Burger + Extra Cheese + Extra Cheese + Extra Cheese + Drink) is now 'Out for Delivery'.
342:  [Notification -> Kitchen ] Order #1001 [Burger + Extra Cheese + Extra Cheese + Extra Cheese + Drink] changed from 'Preparing' to 'Out for Delivery'.
353:  [Notification -> Customer] Hi Demo Customer, your order #1001 (Burger + Extra Cheese + Extra Cheese + Extra Cheese + Drink) is now 'Delivered'.
354:  [Notification -> Kitchen ] Order #1001 [Burger + Extra Cheese + Extra Cheese + Extra Cheese + Drink] changed from 'Out for Delivery' to 'Delivered'.
365:  [Rejected] Invalid transition: cannot mark as delivered an order whose status is 'Delivered'. The order is complete; no further status changes are possible.
375:  [Rejected] Invalid transition: cannot send out for delivery an order whose status is 'Delivered'. The order is complete; no further status changes are possible.
427:  Ready for a new order.
441:Thank you for using the Online Food Ordering System. Goodbye!
```

### 7.3 Browser UI and Windows local verification

The browser UI is served by `FoodOrderingWebServer` and uses the same C++ domain classes as the console app. The server binds to `127.0.0.1:8080`, serves the `web/` assets, and keeps orders in process memory; order data is cleared when it exits. Payments remain simulated.

On 12 December 2026, the current project was built on Windows with MinGW GCC 15.2.0, CMake 4.2.0 and Ninja. `cmake --build build` completed, and CTest passed (1/1 registered test; all 41 cases in the test executable passed). A browser smoke test verified:

| Check | Result |
|---|---|
| Browser page, CSS and JavaScript served locally | PASS |
| Menu and prices received from the C++ API | PASS |
| Invalid card length shows a helpful message and re-enables the submit button | PASS |
| Valid simulated card payment creates an order and exposes only the masked last four digits | PASS |
| Cash and card API requests; insufficient wallet balance rejected | PASS |
| Order status API progresses Placed → Preparing → Out for Delivery → Delivered | PASS |

---

## 8. Bugs and issues discovered, and how they were fixed

| # | Found by | Problem | Fix |
|---|---|---|---|
| 1 | Reading the Session A transcript | In the **order preview** (option 5 before confirming), there was no dashed separator line above `TOTAL`, while the confirmed-order view had one. This was cosmetic, not a logic error. | Added the separator line in `ConsoleApp::displayOrderDetails()`. Rebuilt and re-ran every test, the sanitizer build, the Clang build, the mutation check and both scripted sessions. All logs in this report come from the runs **after** the fix. |
| 2 | Rendering the UML with the Mermaid CLI | In the state diagram, the label `startPreparing()\n[order.isPaid()]` showed a literal `\n`. | Changed the label to `startPreparing() [isPaid]` and re-rendered all four diagrams successfully. |

**Honest note:** the first full compile produced no errors or warnings, and all 41 automated tests passed on their first execution. Because a suite that never fails can be suspicious, the mutation check in section 6 was added to show that the tests do fail when the code is wrong.

---

## 9. What was NOT tested

| Item | Status | Reason / note |
|---|---|---|
| Building with **Microsoft Visual Studio (MSVC)** on Windows | **Not executed** | No Windows machine was available in the test environment. The code uses only standard C++17, the program output is pure ASCII, and `CMakeLists.txt` contains MSVC flags (`/W4 /permissive-`). It is still recommended to build once in Visual Studio before the discussion. |
| macOS / Apple Clang | **Not executed** | Not available. |
| A human typing live at the keyboard | **Not executed** by the tester | The real executable was driven through standard input from script files. The program reads `std::cin` the same way in both cases, but the team should still do one live run-through. |
| Real payment gateways | Not applicable | Payments are simulated by design (requirement). |
| Performance / load testing | Not applicable | Single-user local application; no load target is specified. |

---

## 10. Final testing summary

| Area | Result |
|---|---|
| C++17 compilation (GCC 13.3) | PASS, 0 warnings, 0 errors |
| C++17 compilation (Clang 18.1, `-Werror`) | PASS, 0 warnings, 0 errors |
| Automated tests (GCC) | **41 / 41 passed** |
| Automated tests (Clang) | **41 / 41 passed** |
| Automated tests under ASan + UBSan | **41 / 41 passed, 0 sanitizer reports** |
| CTest | 1 / 1 test executable passed |
| Mutation check (2 injected bugs) | 9 tests failed as expected, so the suite detects faults |
| End-to-end Session A (main journey) | PASS: prices, payment, 4 states, 6 notifications |
| End-to-end Session B (edge cases) | PASS: all 16 checks |
| Windows MinGW build and CTest | PASS: current browser-server target builds; 1/1 CTest test passed |
| Local browser UI smoke test | PASS: menu, validation, simulated payment and order API |
| Decorator / Strategy / State / Observer | All verified individually and together |
| Raw `new` / `delete` | None found |
| MSVC / Windows build | **Not executed** (see section 9) |

**Conclusion:** the original Linux GCC/Clang test matrix passed, and the current Windows MinGW build, CTest suite and browser smoke checks also passed. No test failures are hidden. The only failing runs in this report are the intentional mutation-check runs on a temporary copy.
