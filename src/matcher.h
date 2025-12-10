// matcher.h
#ifndef MATCHER_H
#define MATCHER_H

#include "orderbook.h"
#include <atomic>
#include <thread>

class Matcher {
public:
  Matcher(OrderBook &book);
  ~Matcher();

  void start();
  void stop();

private:
  void run();
  void match(); // internal sync match logic

  OrderBook &book;
  std::thread th;
  std::atomic<bool> running{false};
};

#endif // MATCHER_H
