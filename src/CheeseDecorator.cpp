#include "CheeseDecorator.h"

#include <utility>

CheeseDecorator::CheeseDecorator(std::unique_ptr<Meal> meal)
    : MealDecorator(std::move(meal)) {}

// Each method first asks the wrapped meal (via MealDecorator) and then
// adds the cheese part on top.
std::string CheeseDecorator::getDescription() const {
    return MealDecorator::getDescription() + " + " + kName;
}

double CheeseDecorator::getPrice() const {
    return MealDecorator::getPrice() + kPrice;
}

std::vector<PriceLine> CheeseDecorator::getPriceBreakdown() const {
    std::vector<PriceLine> lines = MealDecorator::getPriceBreakdown();
    lines.push_back(PriceLine{kName, kPrice});
    return lines;
}
