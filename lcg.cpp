#include "lcg.h"
LCG::LCG(unsigned long a, unsigned long c, unsigned long m, unsigned long seed)
    : a(a), c(c), m(m), x(seed) {}
unsigned long LCG::next() {
    x = (a * x + c) % m;
    return x;
}

