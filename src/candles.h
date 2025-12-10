#pragma once
#include <vector>
#include <chrono>

struct Candle {
    double open;
    double high;
    double low;
    double close;
    int volume;
    std::chrono::system_clock::time_point timestamp;
};

class CandleAggregator {
public:
    CandleAggregator(int interval_ms); // candle interval in milliseconds

    void addTrade(double price, int qty);
    const std::vector<Candle>& getCandles() const;

private:
    int interval;
    std::vector<Candle> candles;
    Candle currentCandle;
    std::chrono::system_clock::time_point candleStart;
};

