#ifndef PIZZA_H
#define PIZZA_H

#include "Meal.h"

// DECORATOR PATTERN - Concrete Component (a plain meal with no extras).
class Pizza : public Meal {
public:
    static constexpr double kBasePrice = 10.00;

    std::string getDescription() const override;
    double getPrice() const override;
    std::vector<PriceLine> getPriceBreakdown() const override;
};

#endif  // PIZZA_H
