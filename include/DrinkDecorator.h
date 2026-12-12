#ifndef DRINK_DECORATOR_H
#define DRINK_DECORATOR_H

#include "MealDecorator.h"

// DECORATOR PATTERN - Concrete Decorator: adds a drink.
class DrinkDecorator : public MealDecorator {
public:
    static constexpr double kPrice = 2.00;
    static constexpr const char* kName = "Drink";

    explicit DrinkDecorator(std::unique_ptr<Meal> meal);

    std::string getDescription() const override;
    double getPrice() const override;
    std::vector<PriceLine> getPriceBreakdown() const override;
};

#endif  // DRINK_DECORATOR_H
