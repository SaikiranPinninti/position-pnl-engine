# Position & PnL Engine (C++17)

## Objective
This project implements an in-memory Position & PnL Engine in C++17.

It supports the following commands:
- FILL
- PRICE
- PRINT

For each symbol, it tracks:
- netQty
- avgPrice
- realizedPnL
- unrealizedPnL

---

## Assumptions
1. The engine is fully in-memory.
2. PRINT expects a symbol: PRINT <symbol>.
3. If no market price has been received for a symbol, unrealizedPnL = 0.00.
4. avgPrice refers to the average price of the currently open position only.
5. When a fill closes an existing position and flips to the opposite side, the remaining quantity opens a new position at the current fill price.
6. Prices and PnL are rounded to 2 decimal places.

---

## Build Instructions

### Using CMake
```bash
mkdir build
cd build
cmake ..
cmake --build .