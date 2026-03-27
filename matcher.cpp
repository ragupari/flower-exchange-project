#include "matcher.h"

#include <algorithm>

#include "helpers.h"

namespace {
bool pricesCross(const Order& incoming, const Order& resting) {
    if (incoming.isBuy()) {
        return resting.price <= incoming.price;
    }
    return resting.price >= incoming.price;
}

void addReport(std::vector<ExecutionReport>& reports,
               const Order& order,
               ExecStatus status,
               int quantity,
               double price,
               const std::string& reason = "") {
    reports.push_back(ExecutionReport{
        nextOrderId(),
        order.clientId,
        order.instrument,
        order.side,
        status,
        quantity,
        price,
        reason,
        nowText()});
}
}

void matchOrder(const std::shared_ptr<Order>& incoming,
                OrderBook& book,
                std::vector<ExecutionReport>& reports) {
    incoming->remaining = incoming->quantity;
    bool traded = false;

    while (incoming->remaining > 0) {
        OrderBookEntry* restingEntry =
            incoming->isBuy() ? book.getSellSide().bestEntry() : book.getBuySide().bestEntry();

        if (restingEntry == nullptr || !pricesCross(*incoming, restingEntry->getOrder())) {
            if (incoming->isBuy()) {
                book.addBuyOrder(incoming);
            } else {
                book.addSellOrder(incoming);
            }

            if (!traded) {
                addReport(reports, *incoming, ExecStatus::New, incoming->remaining, incoming->price);
            }
            return;
        }

        Order& resting = restingEntry->getOrder();
        const int tradedQuantity = std::min(incoming->remaining, resting.remaining);
        const double tradedPrice = resting.price;

        incoming->remaining -= tradedQuantity;
        restingEntry->reduceQuantity(tradedQuantity);
        traded = true;

        const ExecStatus incomingStatus =
            incoming->remaining == 0 ? ExecStatus::Fill : ExecStatus::PartialFill;
        const ExecStatus restingStatus =
            resting.remaining == 0 ? ExecStatus::Fill : ExecStatus::PartialFill;

        addReport(reports, *incoming, incomingStatus, tradedQuantity, tradedPrice);
        addReport(reports, resting, restingStatus, tradedQuantity, tradedPrice);

        if (resting.remaining == 0) {
            if (incoming->isBuy()) {
                book.getSellSide().removeBestEntry();
            } else {
                book.getBuySide().removeBestEntry();
            }
        }

        if (incoming->remaining == 0) {
            return;
        }
    }
}
