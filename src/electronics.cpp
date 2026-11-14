#include <iostream>
#include <cmath>
#include <numbers>
#include <stdexcept>
#include "electronics.h"

Electronics::Electronics(double f) : f_(f)
{
    if (!std::isfinite(f) || f <= 0)
        throw std::invalid_argument("Frequency must be a finite positive number");
}

Resistor::Resistor(double tol) : tol_(tol)
{
    if (!std::isfinite(tol) || tol < 0.0)
        throw std::invalid_argument("Tolerance must be a finite non-negative number");
}

double Resistor::metric() const
{
    return R_;
}

double Resistor::tolerance() const
{
    return tol_;
}

Capacitor::Capacitor(double f, bool polar) : Electronics(f), polar_(polar) {}

double Capacitor::metric() const
{
    double omega = 2 * std::numbers::pi * f_;
    return (double)1 / (omega * C_);
}

bool Capacitor::isElectrolytic() const
{
    return polar_;
}
