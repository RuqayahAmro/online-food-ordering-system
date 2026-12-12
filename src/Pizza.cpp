#include "Pizza.h"

std::string Pizza::getDescription() const {
    return "Pizza";
}

double Pizza::getPrice() const {
    return kBasePrice;
}

std::vector<PriceLine> Pizza::getPriceBreakdown() const {
    return {PriceLine{"Pizza", kBasePrice}};
}
