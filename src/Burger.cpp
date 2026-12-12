#include "Burger.h"

std::string Burger::getDescription() const {
    return "Burger";
}

double Burger::getPrice() const {
    return kBasePrice;
}

std::vector<PriceLine> Burger::getPriceBreakdown() const {
    return {PriceLine{"Burger", kBasePrice}};
}
