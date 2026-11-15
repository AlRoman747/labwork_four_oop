#include <iostream>
#include <cmath>
#include <numbers>
#include <stdexcept>
#include "electronics.h"

Electronics::Electronics(double f)
{
    setFreq(f);
}

void Electronics::setFreq(double f)
{
    if (!std::isfinite(f) || f <= 0)
        throw std::invalid_argument("Frequency must be a finite positive number");
    f_ = f;
}

void Electronics::print(std::ostream &out) const
{
    out << "f=" << f_ << "Hz ";
}

std::istream &operator>>(std::istream &in, Electronics &item)
{
    item.read(in);
    return in;
}

std::ostream &operator<<(std::ostream &out, const Electronics &item)
{
    item.print(out);
    return out;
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

void Resistor::read(std::istream &in)
{
    double tol;
    if (in >> tol)
    {
        double saved_f = f_;
        *this = Resistor(tol);
        f_ = saved_f;
    }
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

void Capacitor::read(std::istream &in)
{
    bool polar;
    if (in >> polar)
        *this = Capacitor(f_, polar);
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

void Inductor::read(std::istream &in)
{
    bool air_core;
    if (in >> air_core)
        *this = Inductor(f_, air_core);
}

void Inductor::print(std::ostream &out) const
{
    out << "Inductor: L=" << L_ << "H air_core=" << air_core_ << ";\n";
}
