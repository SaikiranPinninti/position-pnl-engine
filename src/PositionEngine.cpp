#include "PositionEngine.h"

void PositionEngine::validateSymbol(const std::string& symbol) {
    if (symbol.empty()) {
        throw std::invalid_argument("Symbol cannot be empty.");
    }
}

void PositionEngine::validateQty(int qty) {
    if (qty <= 0) {
        throw std::invalid_argument("Quantity must be positive.");
    }
}

void PositionEngine::validatePrice(double price) {
    if (price < 0.0) {
        throw std::invalid_argument("Price cannot be negative.");
    }
}

double PositionEngine::round2(double value) {
    return std::round(value * 100.0) / 100.0;
}

void PositionEngine::processFill(const std::string& symbol, Side side, int qty, double price) {
    validateSymbol(symbol);
    validateQty(qty);
    validatePrice(price);

    PositionState& state = books_[symbol];

    if (side == Side::BUY) {
        if (state.netQty >= 0) {
            // Flat or long -> increase/open long
            int oldQty = state.netQty;
            int newQty = oldQty + qty;

            if (oldQty == 0) {
                state.avgPrice = price;
            } else {
                state.avgPrice = ((state.avgPrice * oldQty) + (price * qty)) / newQty;
            }

            state.netQty = newQty;
        } else {
            // Currently short -> buy closes short first
            int shortQty = -state.netQty;
            int closingQty = std::min(qty, shortQty);

            state.realizedPnL += (state.avgPrice - price) * closingQty;

            if (qty < shortQty) {
                // Still short after partial cover
                state.netQty += qty; // less negative
                // avgPrice remains the same for remaining short
            } else if (qty == shortQty) {
                // Flat
                state.netQty = 0;
                state.avgPrice = 0.0;
            } else {
                // Flip from short to long
                int remainingBuy = qty - shortQty;
                state.netQty = remainingBuy;
                state.avgPrice = price;
            }
        }
    } else { // SELL
        if (state.netQty <= 0) {
            // Flat or short -> increase/open short
            int oldShortQty = -state.netQty;
            int newShortQty = oldShortQty + qty;

            if (oldShortQty == 0) {
                state.avgPrice = price;
            } else {
                state.avgPrice = ((state.avgPrice * oldShortQty) + (price * qty)) / newShortQty;
            }

            state.netQty = -newShortQty;
        } else {
            // Currently long -> sell closes long first
            int longQty = state.netQty;
            int closingQty = std::min(qty, longQty);

            state.realizedPnL += (price - state.avgPrice) * closingQty;

            if (qty < longQty) {
                // Still long after partial sell
                state.netQty -= qty;
                // avgPrice remains the same for remaining long
            } else if (qty == longQty) {
                // Flat
                state.netQty = 0;
                state.avgPrice = 0.0;
            } else {
                // Flip from long to short
                int remainingSell = qty - longQty;
                state.netQty = -remainingSell;
                state.avgPrice = price;
            }
        }
    }

    state.realizedPnL = round2(state.realizedPnL);
    state.avgPrice = round2(state.avgPrice);
}

void PositionEngine::processPrice(const std::string& symbol, double marketPrice) {
    validateSymbol(symbol);
    validatePrice(marketPrice);

    PositionState& state = books_[symbol];
    state.lastPrice = marketPrice;
}

PositionState PositionEngine::getState(const std::string& symbol) const {
    validateSymbol(symbol);

    auto it = books_.find(symbol);
    if (it == books_.end()) {
        return PositionState{};
    }
    return it->second;
}

double PositionEngine::getUnrealizedPnL(const std::string& symbol) const {
    validateSymbol(symbol);

    auto it = books_.find(symbol);
    if (it == books_.end()) {
        return 0.0;
    }

    const PositionState& state = it->second;
    if (!state.lastPrice.has_value() || state.netQty == 0) {
        return 0.0;
    }

    double pnl = 0.0;
    if (state.netQty > 0) {
        pnl = (*state.lastPrice - state.avgPrice) * state.netQty;
    } else {
        pnl = (state.avgPrice - *state.lastPrice) * (-state.netQty);
    }

    return round2(pnl);
}

std::string PositionEngine::print(const std::string& symbol) const {
    validateSymbol(symbol);

    PositionState state = getState(symbol);
    double unrealizedPnL = getUnrealizedPnL(symbol);

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << symbol
        << " | netQty=" << state.netQty
        << " | avgPrice=" << state.avgPrice
        << " | realizedPnL=" << state.realizedPnL
        << " | unrealizedPnL=" << unrealizedPnL;

    return oss.str();
}