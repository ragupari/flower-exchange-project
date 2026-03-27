#include "checks.h"

#include <unordered_set>

bool isValidOrder(const Order& order, std::string& reason) {
    static const std::unordered_set<std::string> validInstruments{
        "Rose", "Lavender", "Lotus", "Tulip", "Orchid"};

    if (!order.hasAllFields()) {
        reason = "Invalid field";
        return false;
    }

    if (validInstruments.count(order.instrument) != 1) {
        reason = "Invalid instrument";
        return false;
    }

    if (!order.fields.sideParsed ||
        (order.side != static_cast<int>(Side::Buy) &&
         order.side != static_cast<int>(Side::Sell))) {
        reason = "Invalid side";
        return false;
    }

    if (!order.fields.priceParsed || order.price <= 0.0) {
        reason = "Invalid price";
        return false;
    }

    if (!order.fields.quantityParsed ||
        order.quantity < 10 ||
        order.quantity > 1000 ||
        order.quantity % 10 != 0) {
        reason = "Invalid size";
        return false;
    }

    reason.clear();
    return true;
}
