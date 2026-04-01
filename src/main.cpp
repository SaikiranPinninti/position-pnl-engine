#include "PositionEngine.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>

static Side parseSide(const std::string& sideStr) {
    if (sideStr == "BUY") return Side::BUY;
    if (sideStr == "SELL") return Side::SELL;
    throw std::invalid_argument("Invalid side. Expected BUY or SELL.");
}

int main() {
    PositionEngine engine;
    std::string line;

    std::cout << "Enter commands (FILL / PRICE / PRINT). Ctrl+D to exit.\n";

    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            continue;
        }

        try {
            std::istringstream iss(line);
            std::string command;
            iss >> command;

            if (command == "FILL") {
                std::string symbol, sideStr;
                int qty;
                double price;

                if (!(iss >> symbol >> sideStr >> qty >> price)) {
                    throw std::invalid_argument("Usage: FILL <symbol> <BUY|SELL> <qty> <price>");
                }

                engine.processFill(symbol, parseSide(sideStr), qty, price);
            } else if (command == "PRICE") {
                std::string symbol;
                double marketPrice;

                if (!(iss >> symbol >> marketPrice)) {
                    throw std::invalid_argument("Usage: PRICE <symbol> <marketPrice>");
                }

                engine.processPrice(symbol, marketPrice);
            } else if (command == "PRINT") {
                std::string symbol;

                if (!(iss >> symbol)) {
                    throw std::invalid_argument("Usage: PRINT <symbol>");
                }

                std::cout << engine.print(symbol) << '\n';
            } else {
                throw std::invalid_argument("Unknown command. Supported commands: FILL, PRICE, PRINT");
            }
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << '\n';
        }
    }

    return 0;
}