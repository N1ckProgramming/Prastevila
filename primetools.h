#pragma once
namespace PrimeTools {
    unsigned int generateNaivePrime(unsigned int bits);
    unsigned int generateHbPrime(unsigned int bits, int s);
    bool naivePrime(unsigned int n);
    unsigned int modPow(unsigned int a, unsigned int d, unsigned int n);
    bool millerRabin(unsigned int n, int s);
    void runTimingBenchmarksQt();
}