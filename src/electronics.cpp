#include <iostream>
#include <cmath>
#include <numbers>
#include <stdexcept>
#include "electronics.h"

Electronics::Electronics(double f) { setFreq(f); }

void Electronics::setFreq(double f)
{
    if (!std::isfinite(f) || f <= 0)
        throw std::invalid_argument("Frequency must be a finite positive number");
    f_ = f;
}

void Electronics::print(std::ostream &out) const { out << "f=" << f_ << "Hz "; }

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

Electronics::operator double() const { return metric(); }

Resistor::Resistor(double tol) : tol_(tol)
{
    if (!std::isfinite(tol) || tol < 0.0)
        throw std::invalid_argument("Tolerance must be a finite non-negative number");
}

double Resistor::metric() const { return R_; }

double Resistor::tolerance() const { return tol_; }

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

void Resistor::print(std::ostream &out) const { out << "Resistor: R=" << R_ << " tol=" << tol_ << "%;\n"; }

bool isEqual(double a, double b)
{
    double EPS = 1e-9;
    return std::abs(a - b) < EPS;
}

bool Resistor::operator==(const Resistor &other) const { return isEqual(R_, other.R_) && isEqual(tol_, other.tol_); }

bool Resistor::operator<(const Resistor &other) const
{
    if (!isEqual(R_, other.R_))
        return R_ < other.R_;
    return tol_ < other.tol_ && !isEqual(tol_, other.tol_);
}

bool Resistor::operator!=(const Resistor &other) const { return !(*this == other); }
bool Resistor::operator>(const Resistor &other) const { return other < *this; }
bool Resistor::operator<=(const Resistor &other) const { return !(other < *this); }
bool Resistor::operator>=(const Resistor &other) const { return !(*this < other); }

Capacitor::Capacitor(double f, bool polar) : Electronics(f), polar_(polar)
{
}

double Capacitor::metric() const
{
    double omega = 2 * std::numbers::pi * f_;
    return (double)1 / (omega * C_);
}

bool Capacitor::isElectrolytic() const { return polar_; }

void Capacitor::read(std::istream &in)
{
    bool polar;
    if (in >> polar)
        *this = Capacitor(f_, polar);
}

void Capacitor::print(std::ostream &out) const { out << "Capacitor: C=" << C_ << "F polar=" << polar_ << ";\n"; }

bool Capacitor::operator==(const Capacitor &other) const { return isEqual(C_, other.C_) && (polar_ == other.polar_); }

bool Capacitor::operator<(const Capacitor &other) const
{
    if (!isEqual(C_, other.C_))
        return C_ < other.C_;
    return polar_ < other.polar_;
}

bool Capacitor::operator!=(const Capacitor &other) const { return !(*this == other); }
bool Capacitor::operator>(const Capacitor &other) const { return other < *this; }
bool Capacitor::operator<=(const Capacitor &other) const { return !(other < *this); }
bool Capacitor::operator>=(const Capacitor &other) const { return !(*this < other); }

Inductor::Inductor(double f, bool air_core) : Electronics(f), air_core_(air_core) {}

double Inductor::metric() const
{
    double omega = 2 * std::numbers::pi * f_;
    return omega * L_;
}

bool Inductor::isAirCore() const { return air_core_; }

void Inductor::read(std::istream &in)
{
    bool air_core;
    if (in >> air_core)
        *this = Inductor(f_, air_core);
}

void Inductor::print(std::ostream &out) const { out << "Inductor: L=" << L_ << "H air_core=" << air_core_ << ";\n"; }
bool Inductor::operator==(const Inductor &other) const { return isEqual(L_, other.L_) && (air_core_ == other.air_core_); }

bool Inductor::operator<(const Inductor &other) const
{
    if (!isEqual(L_, other.L_))
        return L_ < other.L_;
    return air_core_ < other.air_core_;
}

bool Inductor::operator!=(const Inductor &other) const { return !(*this == other); }
bool Inductor::operator>(const Inductor &other) const { return other < *this; }
bool Inductor::operator<=(const Inductor &other) const { return !(other < *this); }
bool Inductor::operator>=(const Inductor &other) const { return !(*this < other); }