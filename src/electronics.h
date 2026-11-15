#pragma once
#include <iostream>
#include <compare>

class Electronics
{
protected:
    double f_ = 50;

public:
    Electronics() = default;
    explicit Electronics(double f);
    void setFreq(double f);
    virtual double metric() const = 0;
    virtual void read(std::istream &in) = 0;
    virtual void print(std::ostream &out) const;
    friend std::istream &operator>>(std::istream &in, Electronics &item);
    friend std::ostream &operator<<(std::ostream &out, const Electronics &item);
    explicit operator double() const;
    virtual ~Electronics() = default;
};

class Resistor : public Electronics
{
private:
    double R_ = 10;
    double tol_ = 0.0;

public:
    Resistor() = default;
    explicit Resistor(double tol);
    Resistor(const Resistor &other) = default;
    Resistor &operator=(Resistor &&other) noexcept = default;
    bool operator==(const Resistor &other) const = default;
    double metric() const override;
    double tolerance() const;
    void read(std::istream &in) override;
    void print(std::ostream &out) const override;
    bool operator==(const Resistor &other) const;
    bool operator!=(const Resistor &other) const;
    bool operator<(const Resistor &other) const;
    bool operator<=(const Resistor &other) const;
    bool operator>(const Resistor &other) const;
    bool operator>=(const Resistor &other) const;
};

class Capacitor : public Electronics
{
private:
    double C_ = 10;
    bool polar_ = 0;

public:
    Capacitor() = default;
    explicit Capacitor(double f, bool polar);
    Capacitor(const Capacitor &other) = default;
    Capacitor &operator=(Capacitor &&other) noexcept = default;
    bool operator==(const Capacitor &other) const = default;
    double metric() const override;
    bool isElectrolytic() const;
    void read(std::istream &in) override;
    void print(std::ostream &out) const override;
    bool operator==(const Capacitor &other) const;
    bool operator!=(const Capacitor &other) const;
    bool operator<(const Capacitor &other) const;
    bool operator<=(const Capacitor &other) const;
    bool operator>(const Capacitor &other) const;
    bool operator>=(const Capacitor &other) const;
};

class Inductor : public Electronics
{
private:
    double L_ = 10;
    bool air_core_ = 0;

public:
    Inductor() = default;
    explicit Inductor(double f, bool air_core);
    Inductor(const Inductor &other) = default;
    Inductor &operator=(Inductor &&other) noexcept = default;
    bool operator==(const Inductor &other) const = default;
    double metric() const override;
    bool isAirCore() const;
    void read(std::istream &in) override;
    void print(std::ostream &out) const override;
    bool operator==(const Inductor &other) const;
    bool operator!=(const Inductor &other) const;
    bool operator<(const Inductor &other) const;
    bool operator<=(const Inductor &other) const;
    bool operator>(const Inductor &other) const;
    bool operator>=(const Inductor &other) const;
};