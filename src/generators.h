#pragma once
#include "orderbook.h"
#include <atomic>
#include <thread>

class Generator {
public:
  Generator(OrderBook &book);
  ~Generator();

  void start();
  void stop();

private:
  void run();

  OrderBook &book;
  std::thread th;
  std::atomic<bool> running{false};
};
