#include "strategy.h"
#include <iostream>

Signal Strategy::checkSignal(const std::vector<Candle> &candles) {
  if (candles.size() < 3)
    return Signal::HOLD;

  const Candle &prev = candles[candles.size() - 2];
  const Candle &curr = candles[candles.size() - 1];

  // Debug print
  // std::cout << "Candle[-2]: O=" << prev.open << " C=" << prev.close
  //           << " | Candle[-1]: O=" << curr.open << " C=" << curr.close <<
  //           std::endl;

  // Check Engulfing (Stronger signal)
  if (isBullishEngulfing(prev, curr))
    return Signal::BUY;
  if (isBearishEngulfing(prev, curr))
    return Signal::SELL;

  // Check Trends (Secondary signal)
  if (isThreeWhiteSoldiers(candles))
    return Signal::BUY;
  if (isThreeBlackCrows(candles))
    return Signal::SELL;

  return Signal::HOLD;
}

bool Strategy::isThreeWhiteSoldiers(const std::vector<Candle> &candles) {
  if (candles.size() < 3)
    return false;
  const Candle &c1 = candles[candles.size() - 3];
  const Candle &c2 = candles[candles.size() - 2];
  const Candle &c3 = candles[candles.size() - 1];

  // All green and making higher highs
  return (c1.close > c1.open) && (c2.close > c2.open) && (c3.close > c3.open) &&
         (c2.close > c1.close) && (c3.close > c2.close);
}

bool Strategy::isThreeBlackCrows(const std::vector<Candle> &candles) {
  if (candles.size() < 3)
    return false;
  const Candle &c1 = candles[candles.size() - 3];
  const Candle &c2 = candles[candles.size() - 2];
  const Candle &c3 = candles[candles.size() - 1];

  // All red and making lower lows
  return (c1.close < c1.open) && (c2.close < c2.open) && (c3.close < c3.open) &&
         (c2.close < c1.close) && (c3.close < c2.close);
}

bool Strategy::isBullishEngulfing(const Candle &prev, const Candle &curr) {
  // Bullish Engulfing:
  // 1. Previous candle is Red (Open > Close)
  // 2. Current candle is Green (Close > Open)
  // 3. Current Body engulfs Previous Body

  return (prev.open > prev.close) && // Prev is Red
         (curr.close > curr.open) && // Curr is Green
         (curr.open <=
          prev.close) && // Curr Open below/equal Prev Close (Gap down or equal)
         (curr.close >= prev.open); // Curr Close above/equal Prev Open
}

bool Strategy::isBearishEngulfing(const Candle &prev, const Candle &curr) {
  // Bearish Engulfing:
  // 1. Prev is Green
  // 2. Curr is Red
  // 3. Curr Body engulfs Prev Body

  return (prev.close > prev.open) && // Prev is Green
         (curr.open > curr.close) && // Curr is Red
         (curr.open >=
          prev.close) && // Curr Open above/equal Prev Close (Gap up or equal)
         (curr.close <= prev.open); // Curr Close below/equal Prev Open
}
