#include "DrinkDecorator.h"

#include <utility>

DrinkDecorator::DrinkDecorator(std::unique_ptr<Meal> meal)
    : MealDecorator(std::move(meal)) {}

std::string DrinkDecorator::getDescription() const {
    return MealDecorator::getDescription() + " + " + kName;
}

double DrinkDecorator::getPrice() const {
    return MealDecorator::getPrice() + kPrice;
}

std::vector<PriceLine> DrinkDecorator::getPriceBreakdown() const {
    std::vector<PriceLine> lines = MealDecorator::getPriceBreakdown();
    lines.push_back(PriceLine{kName, kPrice});
    return lines;
}
