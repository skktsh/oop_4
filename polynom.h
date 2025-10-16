#ifndef POLYNOM_H
#define POLYNOM_H

#include "number.h"

class Polynom {
    number* roots = nullptr;
    number* coefficients = nullptr;
    int degree = 0;
public:
    Polynom();
    Polynom* fill(number mainCoefficient, number* roots, int rootsCount);
    number point(number point);

    friend ostream& operator << (ostream& os, const Polynom& c);
};


#endif