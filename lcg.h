#pragma once

class LCG {
public:
    LCG(unsigned long a, unsigned long c, unsigned long m, unsigned long seed);
    unsigned long next();
private:
    unsigned long a, c, m, x;
};
