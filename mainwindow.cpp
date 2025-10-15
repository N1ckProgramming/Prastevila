#include "mainwindow.h"
#include "lcg.h"
#include "primetools.h"
#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <ctime>
#include <QMessageBox>

#include "rng_constants.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setWindowTitle("Praštevilni in histogram");
    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(centralWidget);
    auto *tabs = new QTabWidget;
    // Histogram tab
    auto *histTab = new QWidget;
    auto *histLayout = new QVBoxLayout(histTab);
    auto *intervalLayout = new QHBoxLayout();
    minEdit = new QLineEdit("1");
    maxEdit = new QLineEdit("1000");
    intervalLayout->addWidget(new QLabel("Min:"));
    intervalLayout->addWidget(minEdit);
    intervalLayout->addWidget(new QLabel("Max:"));
    intervalLayout->addWidget(maxEdit);
    histLayout->addLayout(intervalLayout);
    generateButton = new QPushButton("Generiraj naključna števila");
    histLayout->addWidget(generateButton);
    histogramWidget = new HistogramWidget;
    histogramWidget->setMinimumHeight(300);
    histLayout->addWidget(histogramWidget);
    tabs->addTab(histTab, "Histogram");
    // Prime tab
    auto *primeTab = new QWidget;
    auto *primeLayout = new QVBoxLayout(primeTab);
    auto *bitsLayout = new QHBoxLayout();
    bitsEdit = new QLineEdit("5");
    bitsLayout->addWidget(new QLabel("Število bitov (max 32):"));
    bitsLayout->addWidget(bitsEdit);
    primeLayout->addLayout(bitsLayout);
    genNaivePrimeButton = new QPushButton("Generiraj naključno praštevilo z naivno metodo");
    primeLayout->addWidget(genNaivePrimeButton);
    genHbPrimeButton = new QPushButton("Generiraj naključno praštevilo z Miller-Rabinovo metodo");
    primeLayout->addWidget(genHbPrimeButton);
    primeLabel = new QLabel("Generirano število: -");
    primeLayout->addWidget(primeLabel);
    auto *testLayout = new QHBoxLayout();
    testEdit = new QLineEdit;
    testLayout->addWidget(new QLabel("Testiraj število:"));
    testLayout->addWidget(testEdit);
    sEdit = new QLineEdit("5");
    testLayout->addWidget(new QLabel("s (Miller-Rabin):"));
    testLayout->addWidget(sEdit);
    primeLayout->addLayout(testLayout);
    naiveTestButton = new QPushButton("Testiraj naivno");
    mrTestButton = new QPushButton("Testiraj Miller-Rabin");
    primeLayout->addWidget(naiveTestButton);
    primeLayout->addWidget(mrTestButton);
    resultLabel = new QLabel;
    primeLayout->addWidget(resultLabel);
    mainLayout->addWidget(tabs);
    setCentralWidget(centralWidget);
    tabs->addTab(primeTab, "Praštevilni testi");
    // Timing tab
    auto *timingTab = new QWidget;
    auto *timingLayout = new QVBoxLayout(timingTab);
    QPushButton* runTimingButton = new QPushButton("Izmeri časovne zahtevnosti");
    timingLayout->addWidget(runTimingButton);
    tabs->addTab(timingTab, "Timing");
    mainLayout->addWidget(tabs);
    setCentralWidget(centralWidget);

    // Connections
    connect(generateButton, &QPushButton::clicked, this, [this]() {
        int min = minEdit->text().toInt();
        int max = maxEdit->text().toInt();
        int N = 1000000;
        std::vector<int> histogram(max - min + 1, 0);
        LCG lcg(rng::A, rng::C, rng::M, 42);
        for (int i = 0; i < N; ++i) {
            unsigned long rnd = lcg.next();
            int val = min + (rnd % (max - min + 1));
            histogram[val - min]++;
        }
        histogramWidget->setData(histogram);
    });

    connect(genNaivePrimeButton, &QPushButton::clicked, this, [this]() {
        int bits = bitsEdit->text().toInt();
        if (bits < 2 || bits > 32) {
            primeLabel->setText("Napaka: dovoljeno 2-32 bitov.");
            return;
        }
        unsigned int candidate = PrimeTools::generateNaivePrime(bits);
        primeLabel->setText(QString("Generirano število: %1").arg(candidate));
        testEdit->setText(QString::number(candidate));
    });
    connect(genHbPrimeButton, &QPushButton::clicked, this, [this]() {
        int bits = bitsEdit->text().toInt();
        if (bits < 2 || bits > 32) {
            primeLabel->setText("Napaka: dovoljeno 2-32 bitov.");
            return;
        }
        unsigned int candidate = PrimeTools::generateHbPrime(bits, 2);
        primeLabel->setText(QString("Generirano število: %1").arg(candidate));
        testEdit->setText(QString::number(candidate));
    });

    connect(naiveTestButton, &QPushButton::clicked, this, [this]() {
        bool ok;
        unsigned int n = testEdit->text().toUInt(&ok);
        if (!ok || n < 2) {
            resultLabel->setText("Napaka: vnesi veljavno število > 1.");
            return;
        }
        bool isPrime = PrimeTools::naivePrime(n);
        resultLabel->setText(QString("Naivni test: %1 %2praštevilo.").arg(n).arg(isPrime ? "je " : "ni "));
    });
    connect(mrTestButton, &QPushButton::clicked, this, [this]() {
        bool ok;
        unsigned int n = testEdit->text().toUInt(&ok);
        int s = sEdit->text().toInt();
        if (!ok || n < 2 || s < 1) {
            resultLabel->setText("Napaka: vnesi veljavno število in s > 0.");
            return;
        }
        bool isPrime = PrimeTools::millerRabin(n, s);
        resultLabel->setText(QString("Miller-Rabin test: %1 %2praštevilo.").arg(n).arg(isPrime ? "verjetno je " : "ni "));
    });
    connect(runTimingButton, &QPushButton::clicked, this, [this]() {
        PrimeTools::runTimingBenchmarksQt();
        QMessageBox::information(this, "Benchmark", "Časovne zahtevnosti so izmerjene in zapisane v timing_results.txt.");
    });
}
