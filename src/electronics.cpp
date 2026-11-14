#include <iostream>
#include "electronics.h"

Resistor::Resistor(double tol) : tol_(tol)
{
    if (!std::isfinite(tol) || tol < 0.0)
        throw std::invalid_argument("Tolerance must be a finite non-negative number");
}

double Resistor::metric() const
{
    return R_;
}