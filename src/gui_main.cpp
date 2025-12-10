#include "gui_main.h"
#include <QDateTime>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

GUIWindow::GUIWindow(OrderBook &bookRef, Generator &genRef, Matcher &matcherRef,
                     QWidget *parent)
    : QWidget(parent), book(bookRef), gen(genRef), matcher(matcherRef) {
  // Create chart and series
  chart = new QChart();
  candleSeries = new QCandlestickSeries();
  candleSeries->setName("Price");
  candleSeries->setIncreasingColor(Qt::green);
  candleSeries->setDecreasingColor(Qt::red);

  chart->addSeries(candleSeries);

  axisX = new QBarCategoryAxis();
  axisY = new QValueAxis();
  chart->addAxis(axisX, Qt::AlignBottom);
  chart->addAxis(axisY, Qt::AlignLeft);

  candleSeries->attachAxis(axisX);
  candleSeries->attachAxis(axisY);

  chart->legend()->hide();

  chartView = new QChartView(chart, this);
  chartView->setRenderHint(QPainter::Antialiasing);

  // Pattern Label
  patternLabel = new QLabel("Pattern: None", this);
  patternLabel->setStyleSheet("font-weight: bold; font-size: 14px;");

  // Trade Table
  tradeTable = new QTableWidget(this);
  tradeTable->setColumnCount(3);
  tradeTable->setHorizontalHeaderLabels({"Price", "Qty", "Time"});
  tradeTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
  tradeTable->setFixedWidth(300);

  // Controls
  auto controlLayout = new QHBoxLayout();
  priceInput = new QDoubleSpinBox(this);
  priceInput->setRange(0.01, 1000.0);
  priceInput->setValue(100.0);
  priceInput->setPrefix("Price: ");

  qtyInput = new QSpinBox(this);
  qtyInput->setRange(1, 100);
  qtyInput->setValue(1);
  qtyInput->setPrefix("Qty: ");

  buyButton = new QPushButton("Buy", this);
  connect(buyButton, &QPushButton::clicked, this, &GUIWindow::onBuyClicked);

  stopButton = new QPushButton("Stop Trading", this);
  connect(stopButton, &QPushButton::clicked, this, &GUIWindow::onStopClicked);

  // Portfolio Controls
  targetInput = new QDoubleSpinBox(this);
  targetInput->setRange(0.01, 1000.0);
  targetInput->setValue(105.0);
  targetInput->setPrefix("Target: ");

  targetButton = new QPushButton("Set Target Sell", this);
  connect(targetButton, &QPushButton::clicked, this,
          &GUIWindow::onTargetClicked);

  controlLayout->addWidget(priceInput);
  controlLayout->addWidget(qtyInput);
  controlLayout->addWidget(buyButton);
  controlLayout->addWidget(stopButton);
  controlLayout->addWidget(targetInput);
  controlLayout->addWidget(targetButton);

  // Portfolio Label
  portfolioLabel = new QLabel("Portfolio: Pos: 0 | Avg: 0.00", this);
  portfolioLabel->setStyleSheet(
      "font-weight: bold; color: blue; font-size: 14px;");

  auto centerLayout = new QVBoxLayout();
  centerLayout->addWidget(patternLabel);   // Add label at top
  centerLayout->addWidget(portfolioLabel); // Add portfolio label
  centerLayout->addWidget(chartView);
  centerLayout->addLayout(controlLayout);

  auto mainLayout = new QHBoxLayout(this);
  mainLayout->addLayout(centerLayout);
  mainLayout->addWidget(tradeTable);
  setLayout(mainLayout);

  setMinimumSize(800, 600);

  // Timer to refresh chart periodically
  timer = new QTimer(this);
  connect(timer, &QTimer::timeout, this, &GUIWindow::refreshChart);
  timer->start(100); // refresh every 100 ms
}

GUIWindow::~GUIWindow() {
  // Qt auto-deletes child widgets
}

void GUIWindow::refreshChart() {
  auto candles = book.getCandles();

  if (candles.empty())
    return;

  // Ideally, we should update existing sets or append new ones.
  // For simplicity, we can clear and redraw if size is small, or just append
  // new ones if matching timestamp. Given Qt Charts performance, clearing and
  // re-adding might flicker if frequent. Let's try to be smart: remove all sets
  // first (simplest valid approach for prototype).

  // Note: deleting sets required? QChart internal memory management is tricky.
  // Taking a simpler approach: clear() removes them from series.
  candleSeries->clear();

  QStringList categories;
  double minPrice = 1e9, maxPrice = -1e9;

  int i = 0;
  // Show last 50 candles
  int start = std::max(0, (int)candles.size() - 50);

  for (int j = start; j < candles.size(); ++j) {
    const auto &c = candles[j];
    auto *set = new QCandlestickSet(c.open, c.high, c.low, c.close);
    candleSeries->append(set);
    categories << QString::number(j); // Simple category index

    minPrice = std::min(minPrice, c.low);
    maxPrice = std::max(maxPrice, c.high);
  }

  if (categories.isEmpty())
    return;

  // Update Axis
  // Removing old categories and adding new ones is how QBarCategoryAxis works
  // But doing it every 100ms might be heavy.
  // Let's just set categories.
  axisX->setCategories(categories);

  // Dynamic range
  axisY->setRange(minPrice * 0.99, maxPrice * 1.01);

  // Check Pattern
  Signal s = strategy.checkSignal(candles);
  if (s == Signal::BUY) {
    patternLabel->setText("Pattern: BULLISH Signal (Engulfing or 3 Soldiers)");
    patternLabel->setStyleSheet(
        "color: green; font-weight: bold; font-size: 14px;");
  } else if (s == Signal::SELL) {
    patternLabel->setText("Pattern: BEARISH Signal (Engulfing or 3 Crows)");
    patternLabel->setStyleSheet(
        "color: red; font-weight: bold; font-size: 14px;");
  } else {
    patternLabel->setText("Pattern: Scanning...");
    patternLabel->setStyleSheet(
        "color: gray; font-weight: bold; font-size: 14px;");
  }

  // Refresh Trades
  auto trades = book.getRecentTrades();
  // ... (rest of function same)
  tradeTable->setRowCount(trades.size());
  // Show most recent at top (reverse iteration)
  int row = 0;
  for (auto it = trades.rbegin(); it != trades.rend(); ++it) {
    tradeTable->setItem(row, 0,
                        new QTableWidgetItem(QString::number(it->price)));
    tradeTable->setItem(row, 1, new QTableWidgetItem(QString::number(it->qty)));

    QDateTime dt = QDateTime::fromMSecsSinceEpoch(it->timestamp);
    tradeTable->setItem(row, 2, new QTableWidgetItem(dt.toString("HH:mm:ss")));
    row++;
  }

  // Update Portfolio Label
  int pos = book.getUserPosition();
  double avg = book.getUserAvgPrice();

  // Calculate PnL if we have a position and latest price
  double currentPrice = 0.0;
  if (!candles.empty()) {
    currentPrice = candles.back().close;
  }

  double pnl = (currentPrice - avg) * pos;
  QString color = pnl >= 0 ? "green" : "red";

  portfolioLabel->setText(QString("Portfolio: Pos: %1 | Avg: %2 | PnL: %3")
                              .arg(pos)
                              .arg(avg, 0, 'f', 2)
                              .arg(pnl, 0, 'f', 2));
  portfolioLabel->setStyleSheet(
      QString("font-weight: bold; color: %1; font-size: 14px;").arg(color));
}

void GUIWindow::onBuyClicked() {
  double price = priceInput->value();
  int qty = qtyInput->value();

  // Create and add order
  Order order{price, qty, true, true}; // true = Buy, true = isUser
  book.addOrder(order);
}

void GUIWindow::onTargetClicked() {
  double targetPrice = targetInput->value();
  int currentPos = book.getUserPosition();

  if (currentPos > 0) {
    // Place Sell Limit Order for entire position
    Order order{targetPrice, currentPos, false,
                true}; // false = Sell, true = isUser
    book.addOrder(order);
  }
}

void GUIWindow::onStopClicked() {
  static bool isRunning = true; // Assumes starts running
  if (isRunning) {
    gen.stop();
    matcher.stop();
    stopButton->setText("Start Trading");
    isRunning = false;
  } else {
    gen.start();
    matcher.start();
    stopButton->setText("Stop Trading");
    isRunning = true;
  }
}
