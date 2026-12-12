#ifndef MEAL_H
#define MEAL_H

#include <string>
#include <vector>

// One line of an itemised bill, for example {"Extra Cheese", 1.50}.
struct PriceLine {
    std::string item;
    double price;
};

// =====================================================================
// DECORATOR PATTERN - Component interface
// ---------------------------------------------------------------------
// Every meal (plain or decorated) can describe itself, report its price
// and give an itemised price breakdown. Client code (Order, ConsoleApp)
// only talks to this interface, so it never needs to know whether it is
// holding a plain Burger or a Burger wrapped in three decorators.
// =====================================================================
class Meal {
public:
    virtual ~Meal() = default;  // virtual: meals are deleted through Meal*

    virtual std::string getDescription() const = 0;
    virtual double getPrice() const = 0;
    virtual std::vector<PriceLine> getPriceBreakdown() const = 0;
};

#endif  // MEAL_H
