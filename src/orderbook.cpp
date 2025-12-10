// orderbook.cpp
#include "orderbook.h"
#include <algorithm>
#include <chrono>

OrderBook::OrderBook() : aggregator(1000) {} // 1 second candles

void OrderBook::addOrder(const Order &order) {
  std::lock_guard<std::mutex> lock(mtx);
  orders.push_back(order);
  addPrice(order.price);
}

void OrderBook::addTrade(const Trade &trade) {
  std::lock_guard<std::mutex> lock(mtx);
  trades.push_back(trade);
  if (trades.size() > 50)
    trades.erase(trades.begin());

  aggregator.addTrade(trade.price, trade.qty);
}

void OrderBook::addPrice(double price) {
  // Internal helper, locking handled by caller usually, but addOrder calls it
  // with lock. Wait, addPrice uses lock in original code? Let's check. Original
  // addPrice had lock. addOrder calls addPrice. If addOrder has lock, calling
  // addPrice which implementation has lock -> deadlock if recursive mutex not
  // used. IMPORTANT: std::mutex is NOT recursive.
  prices.push_back(price);
  if (prices.size() > 1000)
    prices.erase(prices.begin());
}

QVector<double> OrderBook::getRecentPrices() {
  std::lock_guard<std::mutex> lock(mtx);
  return QVector<double>(prices.begin(), prices.end());
}

QVector<Trade> OrderBook::getRecentTrades() {
  std::lock_guard<std::mutex> lock(mtx);
  return QVector<Trade>(trades.begin(), trades.end());
}

std::vector<Candle> OrderBook::getCandles() {
  std::lock_guard<std::mutex> lock(mtx);
  return aggregator.getCandles();
}

void OrderBook::updateUserPos(int qtyChange, double price) {
    userPosition += qtyChange;
    
    if (qtyChange > 0) {
        // Buying: Add to cost
        userSumCost += (qtyChange * price);
    } else {
        // Selling: Reduce cost proportionally based on average price
        double currentAvg = (userPosition - qtyChange) == 0 ? 0 : userSumCost / (userPosition - qtyChange);
        userSumCost += (qtyChange * currentAvg); 
    }
}
