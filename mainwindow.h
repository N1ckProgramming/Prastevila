#pragma once

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

#include "histogramwidget.h"

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  MainWindow(QWidget *parent = nullptr);

private:
  QLineEdit *minEdit, *maxEdit;
  QPushButton *generateButton;
  HistogramWidget *histogramWidget;
  QLineEdit *bitsEdit, *testEdit, *sEdit;
  QPushButton *genNaivePrimeButton, *genHbPrimeButton, *naiveTestButton,
      *mrTestButton;
  QLabel *primeLabel, *resultLabel;
  // Timing tab widgets
  QPushButton *timingNButton, *timingSButton;
};