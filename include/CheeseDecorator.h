#ifndef CHEESE_DECORATOR_H
#define CHEESE_DECORATOR_H

#include "MealDecorator.h"

// DECORATOR PATTERN - Concrete Decorator: adds extra cheese.
class CheeseDecorator : public MealDecorator {
public:
    static constexpr double kPrice = 1.50;
    static constexpr const char* kName = "Extra Cheese";

    explicit CheeseDecorator(std::unique_ptr<Meal> meal);

    std::string getDescription() const override;
    double getPrice() const override;
    std::vector<PriceLine> getPriceBreakdown() const override;
};

#endif  // CHEESE_DECORATOR_H
