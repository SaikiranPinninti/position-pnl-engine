#include "PositionEngine.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

static bool almostEqual(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

static void test_simple_buy_and_price() {
    PositionEngine engine;
    engine.processFill("AAPL", Side::BUY, 10, 100.0);
    engine.processPrice("AAPL", 110.0);

    PositionState s = engine.getState("AAPL");
    assert(s.netQty == 10);
    assert(almostEqual(s.avgPrice, 100.0));
    assert(almostEqual(s.realizedPnL, 0.0));
    assert(almostEqual(engine.getUnrealizedPnL("AAPL"), 100.0));
}

static void test_weighted_avg_long() {
    PositionEngine engine;
    engine.processFill("AAPL", Side::BUY, 10, 100.0);
    engine.processFill("AAPL", Side::BUY, 10, 110.0);

    PositionState s = engine.getState("AAPL");
    assert(s.netQty == 20);
    assert(almostEqual(s.avgPrice, 105.0));
    assert(almostEqual(s.realizedPnL, 0.0));
}

static void test_partial_sell_from_long() {
    PositionEngine engine;
    engine.processFill("AAPL", Side::BUY, 10, 100.0);
    engine.processFill("AAPL", Side::SELL, 4, 120.0);

    PositionState s = engine.getState("AAPL");
    assert(s.netQty == 6);
    assert(almostEqual(s.avgPrice, 100.0));
    assert(almostEqual(s.realizedPnL, 80.0));
}

static void test_close_long_fully() {
    PositionEngine engine;
    engine.processFill("AAPL", Side::BUY, 10, 100.0);
    engine.processFill("AAPL", Side::SELL, 10, 125.0);

    PositionState s = engine.getState("AAPL");
    assert(s.netQty == 0);
    assert(almostEqual(s.avgPrice, 0.0));
    assert(almostEqual(s.realizedPnL, 250.0));
    assert(almostEqual(engine.getUnrealizedPnL("AAPL"), 0.0));
}

static void test_flip_long_to_short() {
    PositionEngine engine;
    engine.processFill("AAPL", Side::BUY, 10, 100.0);
    engine.processFill("AAPL", Side::SELL, 15, 120.0);

    PositionState s = engine.getState("AAPL");
    assert(s.netQty == -5);
    assert(almostEqual(s.avgPrice, 120.0));
    assert(almostEqual(s.realizedPnL, 200.0));
}

static void test_open_short_and_cover_partial() {
    PositionEngine engine;
    engine.processFill("TSLA", Side::SELL, 10, 200.0);
    engine.processFill("TSLA", Side::BUY, 4, 180.0);

    PositionState s = engine.getState("TSLA");
    assert(s.netQty == -6);
    assert(almostEqual(s.avgPrice, 200.0));
    assert(almostEqual(s.realizedPnL, 80.0));
}

static void test_cover_short_fully() {
    PositionEngine engine;
    engine.processFill("TSLA", Side::SELL, 10, 200.0);
    engine.processFill("TSLA", Side::BUY, 10, 150.0);

    PositionState s = engine.getState("TSLA");
    assert(s.netQty == 0);
    assert(almostEqual(s.avgPrice, 0.0));
    assert(almostEqual(s.realizedPnL, 500.0));
}

static void test_flip_short_to_long() {
    PositionEngine engine;
    engine.processFill("TSLA", Side::SELL, 10, 200.0);
    engine.processFill("TSLA", Side::BUY, 15, 150.0);

    PositionState s = engine.getState("TSLA");
    assert(s.netQty == 5);
    assert(almostEqual(s.avgPrice, 150.0));
    assert(almostEqual(s.realizedPnL, 500.0));
}

static void test_unrealized_for_short() {
    PositionEngine engine;
    engine.processFill("NFLX", Side::SELL, 10, 200.0);
    engine.processPrice("NFLX", 180.0);

    assert(almostEqual(engine.getUnrealizedPnL("NFLX"), 200.0));
}

static void test_unknown_symbol_print_defaults() {
    PositionEngine engine;
    PositionState s = engine.getState("UNKNOWN");
    assert(s.netQty == 0);
    assert(almostEqual(s.avgPrice, 0.0));
    assert(almostEqual(s.realizedPnL, 0.0));
    assert(almostEqual(engine.getUnrealizedPnL("UNKNOWN"), 0.0));
}

static void test_invalid_qty() {
    PositionEngine engine;
    bool thrown = false;

    try {
        engine.processFill("AAPL", Side::BUY, 0, 100.0);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);
}

static void test_invalid_price() {
    PositionEngine engine;
    bool thrown = false;

    try {
        engine.processPrice("AAPL", -1.0);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);
}

int main() {
    test_simple_buy_and_price();
    test_weighted_avg_long();
    test_partial_sell_from_long();
    test_close_long_fully();
    test_flip_long_to_short();
    test_open_short_and_cover_partial();
    test_cover_short_fully();
    test_flip_short_to_long();
    test_unrealized_for_short();
    test_unknown_symbol_print_defaults();
    test_invalid_qty();
    test_invalid_price();

    std::cout << "All tests passed.\n";
    return 0;
}