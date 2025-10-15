#include <QApplication>
#include "mainwindow.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include "primetools.h"
#include <filesystem>
#include <thread>

void runTimingBenchmarks() {
    std::string filename = "timing_results.txt";
    std::ofstream out(filename);
    out << "TEST_WRITE\n";
    out << "n naive_time_ns miller_rabin_time_ns\n";
    for (unsigned int n = 4; n <= 32; ++n) {
        std::cout << "Generating naive prime for n=" << n << std::endl;
        auto start_naive = std::chrono::high_resolution_clock::now();
        if (n == 4) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        unsigned int naive_prime = PrimeTools::generateNaivePrime(n);
        auto end_naive = std::chrono::high_resolution_clock::now();
        auto naive_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_naive - start_naive).count();
        std::cout << "n=" << n << " naive_time=" << naive_time << "ns, prime=" << naive_prime << std::endl;

        std::cout << "Generating Miller-Rabin prime for n=" << n << std::endl;
        auto start_mr = std::chrono::high_resolution_clock::now();
        unsigned int mr_prime = PrimeTools::generateHbPrime(n, 2);
        auto end_mr = std::chrono::high_resolution_clock::now();
        auto mr_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_mr - start_mr).count();
        std::cout << "n=" << n << " miller_rabin_time=" << mr_time << "ns, prime=" << mr_prime << std::endl;

        std::cout << "Writing to file: " << n << " " << naive_time << " " << mr_time << std::endl;
        out << n << " " << naive_time << " " << mr_time << "\n";
        out.flush();
    }
    out << "\ns miller_rabin_time_ns_for_32bit\n";
    for (int s = 1; s <= 20; ++s) {
        std::cout << "Generating Miller-Rabin prime for n=32, s=" << s << std::endl;
        auto start_mr = std::chrono::high_resolution_clock::now();
        unsigned int mr_prime = PrimeTools::generateHbPrime(32, s);
        auto end_mr = std::chrono::high_resolution_clock::now();
        auto mr_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_mr - start_mr).count();
        std::cout << "s=" << s << " miller_rabin_time_32bit=" << mr_time << "ns, prime=" << mr_prime << std::endl;
        std::cout << "Writing to file: " << s << " " << mr_time << std::endl;
        out << s << " " << mr_time << "\n";
        out.flush();
    }
    out.close();
    std::cout << "Timing benchmarks written to: " << std::filesystem::absolute(filename) << std::endl;
    // Copy to project root for convenience
    std::string project_root = std::filesystem::current_path().parent_path().string();
    std::string dest = project_root + "/timing_results.txt";
    try {
        std::filesystem::copy_file(filename, dest, std::filesystem::copy_options::overwrite_existing);
        std::cout << "Timing results also copied to: " << dest << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Could not copy timing_results.txt to project root: " << e.what() << std::endl;
    }
}

int main(int argc, char *argv[]) {
    if (argc > 1 && std::string(argv[1]) == "benchmark") {
        runTimingBenchmarks();
        return 0;
    }
    QApplication a(argc, argv);
    MainWindow w;
    w.resize(1200, 800);
    w.show();
    return QApplication::exec();
}