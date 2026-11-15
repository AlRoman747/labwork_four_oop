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

void Resistor::print(std::ostream &out) const
{
    out << "Resistor: R=" << R_ << " tol=" << tol_ << "%;\n";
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

void Capacitor::print(std::ostream &out) const
{
    out << "Capacitor: C=" << C_ << "F polar=" << polar_ << ";\n";
}

Inductor::Inductor(double f, bool air_core) : Electronics(f), air_core_(air_core) {}

double Inductor::metric() const
{
    double omega = 2 * std::numbers::pi * f_;
    return omega * L_;
}

bool Inductor::isAirCore() const
{
    return air_core_;
}

void Inductor::print(std::ostream &out) const
{
    out << "Inductor: L=" << L_ << "H air_core=" << air_core_ << ";\n";
}
