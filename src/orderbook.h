#pragma once
// orderbook.h
#include "candles.h" // New include
#include <QMutex>
#include <QVector>
#include <mutex>
#include <vector>

struct Trade {
  double price;
  int qty;
  long long timestamp; // ms since epoch
};

struct Order {
  double price;
  int qty;
  bool isBuy;          // true = Buy, false = Sell
  bool isUser = false; // Track if order belongs to user
};

class OrderBook {
public:
  OrderBook();
  void addOrder(const Order &order);
  void addTrade(const Trade &trade);
  QVector<double> getRecentPrices();
  QVector<Trade> getRecentTrades();
  std::vector<Candle> getCandles();

  // Portfolio accessors
  int getUserPosition() const { return userPosition; }
  double getUserAvgPrice() const {
    return userPosition == 0 ? 0.0 : userSumCost / userPosition;
  }
  void updateUserPos(int qtyChange, double price);

  friend class Matcher;

private:
  void addPrice(double price);

  std::vector<double> prices;
  std::vector<Order> orders;
  std::vector<Trade> trades;

  CandleAggregator aggregator;
  std::mutex mtx;

  // Portfolio state
  int userPosition = 0;
  double userSumCost = 0.0;
};
