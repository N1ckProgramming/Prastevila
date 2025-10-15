#pragma once
#include <QWidget>
#include <vector>
class HistogramWidget : public QWidget {
public:
    HistogramWidget(QWidget *parent = nullptr);
    void setData(const std::vector<int>& data);
protected:
    void paintEvent(QPaintEvent *) override;
private:
    std::vector<int> histogram;
};

