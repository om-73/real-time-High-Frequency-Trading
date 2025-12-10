#ifndef GUI_MAIN_H
#define GUI_MAIN_H

#include "orderbook.h"
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTimer>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QCandlestickSeries>
#include <QtCharts/QCandlestickSet>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtWidgets/QWidget>

QT_CHARTS_USE_NAMESPACE

#include "generators.h"
#include "matcher.h"
#include "strategy.h"

class GUIWindow : public QWidget {
  Q_OBJECT
public:
  GUIWindow(OrderBook &book, Generator &gen, Matcher &matcher,
            QWidget *parent = nullptr);
  ~GUIWindow();

private slots:
  void refreshChart();
  void onBuyClicked();
  void onStopClicked();
  void onTargetClicked();

private:
  OrderBook &book;
  Generator &gen;
  Matcher &matcher;

  QChart *chart;
  QChartView *chartView;
  QCandlestickSeries *candleSeries;
  QBarCategoryAxis *axisX;
  QValueAxis *axisY;

  QTableWidget *tradeTable;

  QDoubleSpinBox *priceInput;
  QSpinBox *qtyInput;
  QPushButton *buyButton;
  QPushButton *stopButton;

  // Portfolio UI
  QLabel *portfolioLabel;
  QDoubleSpinBox *targetInput;
  QPushButton *targetButton;

  QTimer *timer;

  QLabel *patternLabel;
  Strategy strategy;
};

#endif // GUI_MAIN_H
