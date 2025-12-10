// matcher.cpp
#include "matcher.h"
#include <algorithm>
#include <chrono>
#include <iostream> // Keep this include as it was in the original and not explicitly removed.
#include <thread> // Added for std::thread and std::this_thread::sleep_for

Matcher::Matcher(OrderBook &book) : book(book) {}

Matcher::~Matcher() { stop(); }

void Matcher::start() {
  if (running)
    return;
  running = true;
  th = std::thread(&Matcher::run, this);
}

void Matcher::stop() {
  if (!running)
    return;
  running = false;
  if (th.joinable())
    th.join();
}

void Matcher::run() {
  while (running) {
    match();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
}

void Matcher::match() {
  std::lock_guard<std::mutex> lock(book.mtx);

  auto &orders = book.orders;
  if (orders.empty())
    return;

  std::vector<Order *> buys;
  std::vector<Order *> sells;

  for (auto &o : orders) {
    if (o.isBuy)
      buys.push_back(&o);
    else
      sells.push_back(&o);
  }

  // Sort: Buys descending (highest first), Sells ascending (lowest first)
  std::sort(buys.begin(), buys.end(),
            [](Order *a, Order *b) { return a->price > b->price; });
  std::sort(sells.begin(), sells.end(),
            [](Order *a, Order *b) { return a->price < b->price; });

  while (!buys.empty() && !sells.empty()) {
    Order *buy = buys.front();
    Order *sell = sells.front();

    if (buy->price >= sell->price) {
      // Match
      int matchQty = std::min(buy->qty, sell->qty);
      double price = sell->price; // match at sell price (or mid, but sell price
                                  // is standard for aggressor)

      // Create trade
      Trade t{sell->price, matchQty,
              std::chrono::duration_cast<std::chrono::milliseconds>(
                  std::chrono::system_clock::now().time_since_epoch())
                  .count()};

      // Need to unlock before calling public method that locks?
      // No, we are inside match() which holds the lock?
      // Wait, Matcher::match() does `std::lock_guard<std::mutex>
      // lock(book.mtx);` at start. OrderBook::addTrade() ALSO locks `book.mtx`.
      // Ensure we don't double lock!
      // Refactoring approach:
      // Matcher is a friend. It can access private members.
      // But addTrade logic (aggregator update) is complex to replicate here.
      // Option 1: Make addTrade internal or unlock momentarily.
      // Option 2: Aggregator access is private. Matcher is friend. Matcher can
      // call aggregator directly.

      book.trades.push_back(t);
      if (book.trades.size() > 50)
        book.trades.erase(book.trades.begin());
      book.aggregator.addTrade(t.price, t.qty);

      // Update User Position
      if (buy->isUser) {
        book.updateUserPos(matchQty, price);
      }
      if (sell->isUser) {
        book.updateUserPos(-matchQty, price);
      }

      sell->qty -= matchQty;
      buy->qty -= matchQty;

      if (buy->qty == 0) {
        buys.erase(buys.begin());
        // Mark for removal from main list?
        // We'll just remove zero-qty orders from the list later
      }
      if (sell->qty == 0) {
        sells.erase(sells.begin());
      }
    } else {
      break; // No more matches possible
    }
  }

  // Remove filled orders
  orders.erase(std::remove_if(orders.begin(), orders.end(),
                              [](const Order &o) { return o.qty <= 0; }),
               orders.end());
}
