#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "types.h"

class OrderBookEntry {
private:
    std::shared_ptr<Order> order_;
    int seq_;

public:
    explicit OrderBookEntry(std::shared_ptr<Order> order, int seq = 0)
        : order_(std::move(order)), seq_(seq) {}

    Order& getOrder() { return *order_; }
    const Order& getOrder() const { return *order_; }
    int getSeq() const { return seq_; }
    void setSeq(int seq) { seq_ = seq; }
    int getQuantity() const { return order_->remaining; }
    void reduceQuantity(int amount) { order_->remaining -= amount; }
    double getPrice() const { return order_->price; }
};

class OrderBookSide {
private:
    std::vector<OrderBookEntry> entries_;
    bool higherPriceFirst_;

    std::size_t bestIndex() const;

public:
    explicit OrderBookSide(bool higherPriceFirst = false) : higherPriceFirst_(higherPriceFirst) {}

    void addEntry(OrderBookEntry entry);
    bool empty() const { return entries_.empty(); }
    OrderBookEntry* bestEntry();
    const OrderBookEntry* bestEntry() const;
    void removeBestEntry();

    const std::vector<OrderBookEntry>& getEntries() const { return entries_; }
};

class OrderBook {
public:
    OrderBook() : buySide_(true), sellSide_(false) {}

    void addBuyOrder(const std::shared_ptr<Order>& order);
    void addSellOrder(const std::shared_ptr<Order>& order);

    OrderBookSide& getBuySide() { return buySide_; }
    OrderBookSide& getSellSide() { return sellSide_; }
    const OrderBookSide& getBuySide() const { return buySide_; }
    const OrderBookSide& getSellSide() const { return sellSide_; }

private:
    OrderBookSide buySide_;
    OrderBookSide sellSide_;
};

using BookMap = std::unordered_map<std::string, OrderBook>;

BookMap makeBooks();
