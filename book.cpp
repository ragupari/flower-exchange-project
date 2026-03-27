#include "book.h"

namespace {
bool comesBefore(const OrderBookEntry& left,
                 const OrderBookEntry& right,
                 bool higherPriceFirst) {
    if (left.getPrice() != right.getPrice()) {
        if (higherPriceFirst) {
            return left.getPrice() > right.getPrice();
        }
        return left.getPrice() < right.getPrice();
    }

    return left.getSeq() < right.getSeq();
}
}

std::size_t OrderBookSide::bestIndex() const {
    std::size_t best = 0;

    for (std::size_t i = 1; i < entries_.size(); ++i) {
        if (comesBefore(entries_[i], entries_[best], higherPriceFirst_)) {
            best = i;
        }
    }

    return best;
}

void OrderBookSide::addEntry(OrderBookEntry entry) {
    int nextSeq = 1;

    for (const auto& existing : entries_) {
        if (existing.getPrice() == entry.getPrice() && existing.getSeq() >= nextSeq) {
            nextSeq = existing.getSeq() + 1;
        }
    }

    entry.setSeq(nextSeq);
    entry.getOrder().queueNumber = static_cast<std::uint64_t>(nextSeq);
    entries_.push_back(std::move(entry));
}

OrderBookEntry* OrderBookSide::bestEntry() {
    if (entries_.empty()) {
        return nullptr;
    }

    return &entries_[bestIndex()];
}

const OrderBookEntry* OrderBookSide::bestEntry() const {
    if (entries_.empty()) {
        return nullptr;
    }

    return &entries_[bestIndex()];
}

void OrderBookSide::removeBestEntry() {
    if (entries_.empty()) {
        return;
    }

    entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(bestIndex()));
}

void OrderBook::addBuyOrder(const std::shared_ptr<Order>& order) {
    buySide_.addEntry(OrderBookEntry(order));
}

void OrderBook::addSellOrder(const std::shared_ptr<Order>& order) {
    sellSide_.addEntry(OrderBookEntry(order));
}

BookMap makeBooks() {
    return {
        {"Rose", OrderBook{}},
        {"Lavender", OrderBook{}},
        {"Lotus", OrderBook{}},
        {"Tulip", OrderBook{}},
        {"Orchid", OrderBook{}}};
}
