#include "histogramwidget.h"
#include <QPainter>
#include <algorithm>
#include <QFont>
HistogramWidget::HistogramWidget(QWidget *parent) : QWidget(parent) {}
void HistogramWidget::setData(const std::vector<int>& data) {
    histogram = data;
    update();
}
void HistogramWidget::paintEvent(QPaintEvent *) {
    if (histogram.empty()) return;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int w = width();
    int h = height();
    int marginLeft = 60;
    int marginBottom = 40;
    int marginTop = 30;
    int marginRight = 20;
    int plotW = w - marginLeft - marginRight;
    int plotH = h - marginTop - marginBottom;
    int n = histogram.size();
    int barWidth = std::max(1, plotW / n);
    int maxVal = *std::max_element(histogram.begin(), histogram.end());
    painter.fillRect(rect(), Qt::white);
    painter.setPen(Qt::black);
    painter.drawLine(marginLeft, h - marginBottom, w - marginRight, h - marginBottom);
    painter.drawLine(marginLeft, h - marginBottom, marginLeft, marginTop);
    for (int i = 0; i < n; ++i) {
        int barHeight = (int)((double)histogram[i] / maxVal * plotH);
        painter.fillRect(marginLeft + i * barWidth, h - marginBottom - barHeight, barWidth, barHeight, Qt::blue);
    }
    int minX = 1;
    int maxX = n;
    QFont font = painter.font();
    font.setPointSize(9);
    painter.setFont(font);
    int numXTicks = 5;
    for (int i = 0; i < numXTicks; ++i) {
        int idx = i * (n - 1) / (numXTicks - 1);
        int x = marginLeft + idx * barWidth;
        int value = minX + idx;
        painter.drawLine(x, h - marginBottom, x, h - marginBottom + 5);
        painter.drawText(x - 10, h - marginBottom + 20, QString::number(value));
    }
    int numYTicks = 5;
    for (int i = 0; i < numYTicks; ++i) {
        int y = h - marginBottom - i * plotH / (numYTicks - 1);
        int value = (int)(i * maxVal / (numYTicks - 1));
        painter.drawLine(marginLeft - 5, y, marginLeft, y);
        painter.drawText(5, y + 5, QString::number(value));
    }
    painter.drawText(w / 2 - 50, h - 5, "Naključno število (interval)");
    painter.save();
    painter.translate(15, h / 2);
    painter.rotate(-90);
    painter.drawText(0, 0, "Pojavitve");
    painter.restore();
    painter.setFont(QFont(font.family(), 12, QFont::Bold));
    painter.drawText(w / 2 - 120, marginTop - 10, "Histogram naključnih števil (LCG)");
}

