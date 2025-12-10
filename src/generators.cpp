// generators.cpp
#include "generators.h"
#include <chrono>
#include <random>

Generator::Generator(OrderBook &book_) : book(book_) {}

Generator::~Generator() { stop(); }

void Generator::start() {
  running = true;
  th = std::thread(&Generator::run, this);
}

void Generator::stop() {
  running = false;
  if (th.joinable())
    th.join();
}

void Generator::run() {
  std::mt19937 rng(std::random_device{}());
  std::normal_distribution<double> priceStep(
      0.0, 1.5); // Mean 0, StdDev 1.5 (High Volatility)
  std::uniform_int_distribution<int> qty(1, 5);
  std::bernoulli_distribution side(0.5);

  double currentPrice = 100.0;

  while (running) {
    currentPrice += priceStep(rng);
    // Keep price positive
    if (currentPrice < 1.0)
      currentPrice = 1.0;

    Order o{currentPrice, qty(rng), static_cast<bool>(side(rng)), false};
    book.addOrder(o);
    // Faster updates for smoother candles
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
}
