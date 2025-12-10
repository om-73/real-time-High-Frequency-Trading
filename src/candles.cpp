#include "candles.h"
#include <algorithm>
#include <chrono>

CandleAggregator::CandleAggregator(int interval_ms) : interval(interval_ms) {
  currentCandle = {0, 0, 0, 0, 0, std::chrono::system_clock::now()};
  candleStart = std::chrono::system_clock::now();
}

void CandleAggregator::addTrade(double price, int qty) {
  auto now = std::chrono::system_clock::now();

  // If this is the very first trade ever, initialize candleStart
  if (currentCandle.open == 0 && candles.empty()) {
    candleStart = now;
  }

  if (now - candleStart >= std::chrono::milliseconds(interval)) {
    // interval passed, push current candle if it has data
    if (currentCandle.volume > 0 || currentCandle.open > 0) {
      candles.push_back(currentCandle);
    }
    // Start new candle
    currentCandle = {price, price, price, price, qty, now};
    candleStart = now;
  } else {
    // Update current candle
    if (currentCandle.open == 0) {
      // First trade of this candle
      currentCandle = {price, price, price, price, qty, now};
    } else {
      currentCandle.high = std::max(currentCandle.high, price);
      currentCandle.low = std::min(currentCandle.low, price);
      currentCandle.close = price;
      currentCandle.volume += qty;
    }
  }
}

const std::vector<Candle> &CandleAggregator::getCandles() const {
  return candles;
}
