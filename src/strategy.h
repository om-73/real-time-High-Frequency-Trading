#pragma once
#include "candles.h"
#include <string>

enum class Signal { BUY, SELL, HOLD };

class Strategy {
public:
  Signal checkSignal(const std::vector<Candle> &candles);

private:
  bool isBullishEngulfing(const Candle &prev, const Candle &curr);
  bool isBearishEngulfing(const Candle &prev, const Candle &curr);
  bool isThreeWhiteSoldiers(const std::vector<Candle> &candles);
  bool isThreeBlackCrows(const std::vector<Candle> &candles);
};
