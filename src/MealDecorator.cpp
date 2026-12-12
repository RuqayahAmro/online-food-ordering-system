#include "MealDecorator.h"

#include <stdexcept>
#include <utility>

MealDecorator::MealDecorator(std::unique_ptr<Meal> meal)
    : wrappedMeal_(std::move(meal)) {
    if (!wrappedMeal_) {
        throw std::invalid_argument("A meal decorator must wrap an existing meal (got null).");
    }
}

// By default a decorator just forwards to the meal it wraps.
std::string MealDecorator::getDescription() const {
    return wrappedMeal_->getDescription();
}

double MealDecorator::getPrice() const {
    return wrappedMeal_->getPrice();
}

std::vector<PriceLine> MealDecorator::getPriceBreakdown() const {
    return wrappedMeal_->getPriceBreakdown();
}
