#include <iostream>
#include <string>

#include "exchange.h"

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        std::cerr << "Usage: ./flower_exchange orders.csv [output.csv]\n";
        return 1;
    }

    const std::string outputFile = argc == 3 ? argv[2] : "exeReports.csv";

    try {
        runExchange(argv[1], outputFile);
    } catch (const std::exception& exception) {
        std::cerr << exception.what() << '\n';
        return 1;
    }

    return 0;
}
