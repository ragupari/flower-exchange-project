#include "report.h"

#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace {
std::string statusText(ExecStatus status) {
    switch (status) {
        case ExecStatus::New:
            return "NEW";
        case ExecStatus::Rejected:
            return "REJECTED";
        case ExecStatus::Fill:
            return "FILL";
        case ExecStatus::PartialFill:
            return "PFILL";
    }

    return "";
}
}

void writeReports(const std::vector<ExecutionReport>& reports, const std::string& filePath) {
    std::ofstream output(filePath);
    if (!output.is_open()) {
        throw std::runtime_error("Failed to open output file: " + filePath);
    }

    output << "OrderID,ClientOrderID,Instrument,Side,ExecStatus,Quantity,Price,Reason\n";
    output << std::fixed << std::setprecision(2);

    for (const auto& report : reports) {
        output << report.orderId << ','
               << report.clientId << ','
               << report.instrument << ','
               << report.side << ','
               << statusText(report.status) << ','
               << report.quantity << ','
               << report.price << ','
               << report.reason << '\n';
    }
}
