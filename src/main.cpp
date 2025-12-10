#include "generators.h"
#include "gui_main.h"
#include "matcher.h"
#include "orderbook.h"
#include <QApplication>
#include <atomic>
#include <chrono>
#include <thread>

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  OrderBook book;
  Generator generator(book);
  Matcher matcher(book);

  // Auto-start
  generator.start();
  matcher.start();

  GUIWindow window(book, generator, matcher);
  window.showMaximized();

  int ret = app.exec();

  generator.stop();
  matcher.stop();

  return ret;
}
