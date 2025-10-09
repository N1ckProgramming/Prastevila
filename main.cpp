#include <QApplication>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QHBoxLayout>
#include <QPainter>
#include <vector>
#include <algorithm>

// LCG generator
class LCG {
public:
    LCG(unsigned long a, unsigned long c, unsigned long m, unsigned long seed)
        : a(a), c(c), m(m), x(seed) {}
    unsigned long next() {
        x = (a * x + c) % m;
        return x;
    }
private:
    unsigned long a, c, m, x;
};

class HistogramWidget : public QWidget {
public:
    HistogramWidget(QWidget *parent = nullptr) : QWidget(parent) {}
    void setData(const std::vector<int>& data) {
        histogram = data;
        update();
    }
protected:
    void paintEvent(QPaintEvent *) override {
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
        // Draw axes
        painter.drawLine(marginLeft, h - marginBottom, w - marginRight, h - marginBottom); // X axis
        painter.drawLine(marginLeft, h - marginBottom, marginLeft, marginTop); // Y axis
        // Draw histogram bars
        for (int i = 0; i < n; ++i) {
            int barHeight = (int)((double)histogram[i] / maxVal * plotH);
            painter.fillRect(marginLeft + i * barWidth, h - marginBottom - barHeight, barWidth, barHeight, Qt::blue);
        }
        // X axis labels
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
        // Y axis labels
        int numYTicks = 5;
        for (int i = 0; i < numYTicks; ++i) {
            int y = h - marginBottom - i * plotH / (numYTicks - 1);
            int value = (int)(i * maxVal / (numYTicks - 1));
            painter.drawLine(marginLeft - 5, y, marginLeft, y);
            painter.drawText(5, y + 5, QString::number(value));
        }
        // Axis titles
        painter.drawText(w / 2 - 50, h - 5, "Naključno število (interval)");
        painter.save();
        painter.translate(15, h / 2);
        painter.rotate(-90);
        painter.drawText(0, 0, "Pojavitve");
        painter.restore();
        // Title
        painter.setFont(QFont(font.family(), 12, QFont::Bold));
        painter.drawText(w / 2 - 120, marginTop - 10, "Histogram naključnih števil (LCG)");
    }
private:
    std::vector<int> histogram;
};

class MainWindow : public QWidget {
public:
    MainWindow(QWidget *parent = nullptr) : QWidget(parent) {
        auto *layout = new QVBoxLayout(this);
        auto *intervalLayout = new QHBoxLayout();
        minEdit = new QLineEdit("1");
        maxEdit = new QLineEdit("1000");
        intervalLayout->addWidget(new QLabel("Min:"));
        intervalLayout->addWidget(minEdit);
        intervalLayout->addWidget(new QLabel("Max:"));
        intervalLayout->addWidget(maxEdit);
        layout->addLayout(intervalLayout);

        generateButton = new QPushButton("Generiraj naključna števila");
        layout->addWidget(generateButton);
        histogramWidget = new HistogramWidget;
        histogramWidget->setMinimumHeight(300);
        layout->addWidget(histogramWidget);

        connect(generateButton, &QPushButton::clicked, this, [this]() {
            int min = minEdit->text().toInt();
            int max = maxEdit->text().toInt();
            int N = 1000000;
            std::vector<int> histogram(max - min + 1, 0);
            LCG lcg(1664525, 1013904223, 4294967296, 42);
            for (int i = 0; i < N; ++i) {
                unsigned long rnd = lcg.next();
                int val = min + (rnd % (max - min + 1));
                histogram[val - min]++;
            }
            histogramWidget->setData(histogram);
        });
    }
private:
    QLineEdit *minEdit, *maxEdit;
    QPushButton *generateButton;
    HistogramWidget *histogramWidget;
};

#include <QMetaObject>
#include <QTimer>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    MainWindow w;
    w.resize(1200, 800);
    w.show();
    return QApplication::exec();
}
