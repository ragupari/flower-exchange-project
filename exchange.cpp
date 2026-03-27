#include "exchange.h"

#include <memory>
#include <vector>

#include "book.h"
#include "checks.h"
#include "helpers.h"
#include "matcher.h"
#include "parser.h"
#include "report.h"

namespace {
ExecutionReport rejectedReport(const Order& order, const std::string& reason) {
    return ExecutionReport{
        nextOrderId(),
        order.clientId,
        order.instrument,
        order.side,
        ExecStatus::Rejected,
        order.reportQuantity(),
        order.reportPrice(),
        reason,
        nowText()};
}
}

void runExchange(const std::string& inputFilePath, const std::string& outputFilePath) {
    const auto orders = readOrders(inputFilePath);
    auto books = makeBooks();
    std::vector<ExecutionReport> reports;

    for (const auto& order : orders) {
        std::string reason;
        if (!isValidOrder(order, reason)) {
            reports.push_back(rejectedReport(order, reason));
            continue;
        }

        auto active = std::make_shared<Order>(order);
        active->remaining = active->quantity;
        matchOrder(active, books[active->instrument], reports);
    }

    writeReports(reports, outputFilePath);
}
