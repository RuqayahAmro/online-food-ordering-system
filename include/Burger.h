#ifndef BURGER_H
#define BURGER_H

#include "Meal.h"

// DECORATOR PATTERN - Concrete Component (a plain meal with no extras).
class Burger : public Meal {
public:
    static constexpr double kBasePrice = 8.50;

    std::string getDescription() const override;
    double getPrice() const override;
    std::vector<PriceLine> getPriceBreakdown() const override;
};

#endif  // BURGER_H
