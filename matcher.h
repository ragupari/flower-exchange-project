#pragma once

#include <memory>
#include <vector>

#include "book.h"

void matchOrder(const std::shared_ptr<Order>& incoming,
                OrderBook& book,
                std::vector<ExecutionReport>& reports);
