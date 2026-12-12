#include "SauceDecorator.h"

#include <utility>

SauceDecorator::SauceDecorator(std::unique_ptr<Meal> meal)
    : MealDecorator(std::move(meal)) {}

std::string SauceDecorator::getDescription() const {
    return MealDecorator::getDescription() + " + " + kName;
}

double SauceDecorator::getPrice() const {
    return MealDecorator::getPrice() + kPrice;
}

std::vector<PriceLine> SauceDecorator::getPriceBreakdown() const {
    std::vector<PriceLine> lines = MealDecorator::getPriceBreakdown();
    lines.push_back(PriceLine{kName, kPrice});
    return lines;
}
