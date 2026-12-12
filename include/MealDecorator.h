#ifndef MEAL_DECORATOR_H
#define MEAL_DECORATOR_H

#include <memory>

#include "Meal.h"

// =====================================================================
// DECORATOR PATTERN - Base Decorator
// ---------------------------------------------------------------------
// A decorator IS a Meal (inheritance) and HAS a Meal (composition).
// It owns the meal it wraps through std::unique_ptr, and by default it
// simply forwards every call to that wrapped meal. Concrete decorators
// (Cheese, Sauce, Drink) override the methods to add their own part.
//
// The constructor is protected, so MealDecorator itself cannot be
// created directly - only its concrete subclasses can.
// =====================================================================
class MealDecorator : public Meal {
public:
    ~MealDecorator() override = default;

    std::string getDescription() const override;
    double getPrice() const override;
    std::vector<PriceLine> getPriceBreakdown() const override;

protected:
    // Throws std::invalid_argument if meal is null.
    explicit MealDecorator(std::unique_ptr<Meal> meal);

private:
    std::unique_ptr<Meal> wrappedMeal_;
};

#endif  // MEAL_DECORATOR_H
