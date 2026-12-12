#ifndef SAUCE_DECORATOR_H
#define SAUCE_DECORATOR_H

#include "MealDecorator.h"

// DECORATOR PATTERN - Concrete Decorator: adds extra sauce.
class SauceDecorator : public MealDecorator {
public:
    static constexpr double kPrice = 0.75;
    static constexpr const char* kName = "Extra Sauce";

    explicit SauceDecorator(std::unique_ptr<Meal> meal);

    std::string getDescription() const override;
    double getPrice() const override;
    std::vector<PriceLine> getPriceBreakdown() const override;
};

#endif  // SAUCE_DECORATOR_H
