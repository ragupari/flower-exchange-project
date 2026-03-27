#include "parser.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {
std::string trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }

    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

bool tryReadInt(const std::string& value, int& parsedValue) {
    try {
        std::size_t processed = 0;
        parsedValue = std::stoi(value, &processed);
        return processed == value.size();
    } catch (...) {
        return false;
    }
}

bool tryReadDouble(const std::string& value, double& parsedValue) {
    try {
        std::size_t processed = 0;
        parsedValue = std::stod(value, &processed);
        return processed == value.size();
    } catch (...) {
        return false;
    }
}

std::vector<std::string> splitRow(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;

    while (std::getline(stream, field, ',')) {
        fields.push_back(field);
    }

    if (!line.empty() && line.back() == ',') {
        fields.emplace_back();
    }

    while (fields.size() < 5) {
        fields.emplace_back();
    }

    if (fields.size() > 5) {
        fields.resize(5);
    }

    return fields;
}

Order readOrder(const std::string& line) {
    Order order;
    const auto fields = splitRow(line);
    const auto sideText = trim(fields[2]);
    const auto quantityText = trim(fields[3]);
    const auto priceText = trim(fields[4]);

    order.clientId = trim(fields[0]);
    order.instrument = trim(fields[1]);

    order.fields.clientIdPresent = !order.clientId.empty();
    order.fields.instrumentPresent = !order.instrument.empty();
    order.fields.sidePresent = !sideText.empty();
    order.fields.quantityPresent = !quantityText.empty();
    order.fields.pricePresent = !priceText.empty();

    if (order.fields.sidePresent && tryReadInt(sideText, order.side)) {
        order.fields.sideParsed = true;
    }

    if (order.fields.quantityPresent && tryReadInt(quantityText, order.quantity)) {
        order.remaining = order.quantity;
        order.fields.quantityParsed = true;
    }

    if (order.fields.pricePresent && tryReadDouble(priceText, order.price)) {
        order.fields.priceParsed = true;
    }

    return order;
}
}

std::vector<Order> readOrders(const std::string& filePath) {
    std::ifstream input(filePath);
    if (!input.is_open()) {
        throw std::runtime_error("Failed to open input file: " + filePath);
    }

    std::vector<Order> orders;
    std::string line;

    if (!std::getline(input, line)) {
        return orders;
    }

    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }
        orders.push_back(readOrder(line));
    }

    return orders;
}
