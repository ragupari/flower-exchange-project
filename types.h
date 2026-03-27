#pragma once

#include <cstdint>
#include <string>

enum class Side {
    Buy = 1,
    Sell = 2
};

enum class ExecStatus {
    New = 0,
    Rejected = 1,
    Fill = 2,
    PartialFill = 3
};

struct FieldState {
    bool clientIdPresent{false};
    bool instrumentPresent{false};
    bool sidePresent{false};
    bool quantityPresent{false};
    bool pricePresent{false};
    bool sideParsed{false};
    bool quantityParsed{false};
    bool priceParsed{false};
};

struct Order {
    std::string clientId;
    std::string instrument;
    int side{0};
    int quantity{0};
    double price{0.0};
    int remaining{0};
    std::uint64_t queueNumber{0};
    FieldState fields;

    bool isBuy() const { return side == static_cast<int>(Side::Buy); }
    bool isSell() const { return side == static_cast<int>(Side::Sell); }

    bool hasAllFields() const {
        return fields.clientIdPresent &&
               fields.instrumentPresent &&
               fields.sidePresent &&
               fields.quantityPresent &&
               fields.pricePresent;
    }

    int reportQuantity() const {
        return fields.quantityParsed ? quantity : 0;
    }

    double reportPrice() const {
        return fields.priceParsed ? price : 0.0;
    }
};

struct ExecutionReport {
    std::string orderId;
    std::string clientId;
    std::string instrument;
    int side{0};
    ExecStatus status{ExecStatus::New};
    int quantity{0};
    double price{0.0};
    std::string reason;
    std::string time;
};
