#include "primetools.h"

#include <cmath>
#include <fstream>
#include <chrono>
#include <thread>
#include <QMessageBox>

#include "lcg.h"
#include <ctime>

#include "rng_constants.h"

unsigned int PrimeTools::generateNaivePrime(unsigned int bits) {
    unsigned int minVal = 1u << (bits - 1);
    unsigned int maxVal = (1u << bits) - 1;
    LCG lcg(rng::A, rng::C, rng::M, (unsigned)time(nullptr));
    unsigned int candidate = minVal + (lcg.next() % (maxVal - minVal + 1));
    if (candidate % 2 == 0) candidate++;
    while (true) {
        int j = 3;
        while (j <= sqrt(candidate)) {
            if (candidate % j == 0) break;
            j += 2;
        }
        if (j > sqrt(candidate)) return candidate;
        candidate += 2;
    }
}
unsigned int PrimeTools::generateHbPrime(unsigned int bits, int s) {
    unsigned int minVal = 1u << (bits - 1);
    unsigned int maxVal = (1u << bits) - 1;
    LCG lcg(rng::A, rng::C, rng::M, (unsigned)time(nullptr));
    unsigned int candidate = minVal + (lcg.next() % (maxVal - minVal + 1));
    while (true) {
        if (millerRabin(candidate, s)) break;
        if (candidate > maxVal) candidate = minVal;
        candidate++;
    }
    return candidate;
}
bool PrimeTools::naivePrime(unsigned int n) {
    if (n < 2) return false;
    for (unsigned int i = 2; i * i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
}
unsigned int PrimeTools::modPow(unsigned int a, unsigned int d, unsigned int n) {
    unsigned long long res = 1, base = a;
    while (d) {
        if (d & 1) res = (res * base) % n;
        base = (base * base) % n;
        d >>= 1;
    }
    return (unsigned int)res;
}
bool PrimeTools::millerRabin(unsigned int n, int s) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;
    unsigned int d = n - 1;
    int r = 0;
    while (d % 2 == 0) {
        d /= 2;
        r++;
    }
    LCG lcg(1664525, 1013904223, 4294967296, (unsigned)time(nullptr));
    for (int i = 0; i < s; ++i) {
        unsigned int a = 2 + (lcg.next() % (n - 3));
        unsigned int x = modPow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool continueOuter = false;
        for (int j = 0; j < r - 1; ++j) {
            x = modPow(x, 2, n);
            if (x == n - 1) {
                continueOuter = true;
                break;
            }
        }
        if (continueOuter) continue;
        return false;
    }
    return true;
}
void PrimeTools::runTimingBenchmarksQt() {
    std::string filename = "timing_results.txt";
    std::ofstream out(filename);
    out << "n naive_time_ns miller_rabin_time_ns\n";
    for (unsigned int n = 4; n <= 32; ++n) {
        auto start_naive = std::chrono::high_resolution_clock::now();
        if (n == 4) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        unsigned int naive_prime = generateNaivePrime(n);
        auto end_naive = std::chrono::high_resolution_clock::now();
        auto naive_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_naive - start_naive).count();

        auto start_mr = std::chrono::high_resolution_clock::now();
        unsigned int mr_prime = generateHbPrime(n, 2);
        auto end_mr = std::chrono::high_resolution_clock::now();
        auto mr_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_mr - start_mr).count();

        out << n << " " << naive_time << " " << mr_time << "\n";
        out.flush();
    }
    out << "\ns miller_rabin_time_ns_for_32bit\n";
    for (int s = 1; s <= 20; ++s) {
        auto start_mr = std::chrono::high_resolution_clock::now();
        unsigned int mr_prime = generateHbPrime(32, s);
        auto end_mr = std::chrono::high_resolution_clock::now();
        auto mr_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_mr - start_mr).count();
        out << s << " " << mr_time << "\n";
        out.flush();
    }
    out.close();
}