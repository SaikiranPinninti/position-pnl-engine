#ifndef POSITION_ENGINE_H
#define POSITION_ENGINE_H

#include <cmath>
#include <iomanip>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>

enum class Side {
    BUY,
    SELL
};

struct PositionState {
    int netQty = 0;
    double avgPrice = 0.0;
    double realizedPnL = 0.0;
    std::optional<double> lastPrice;
};

class PositionEngine {
public:
    void processFill(const std::string& symbol, Side side, int qty, double price);
    void processPrice(const std::string& symbol, double marketPrice);

    PositionState getState(const std::string& symbol) const;
    double getUnrealizedPnL(const std::string& symbol) const;
    std::string print(const std::string& symbol) const;

private:
    std::unordered_map<std::string, PositionState> books_;

    static void validateSymbol(const std::string& symbol);
    static void validateQty(int qty);
    static void validatePrice(double price);
    static double round2(double value);
};

#endif