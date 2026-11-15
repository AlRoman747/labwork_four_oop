#include <iostream>

class Electronics
{
protected:
    double f_ = 50;

public:
    Electronics() = default;
    explicit Electronics(double f);
    virtual double metric() const = 0;
    virtual void print(std::ostream &out) const;
    friend std::ostream &operator<<(std::ostream &out, const Electronics &item);
    virtual ~Electronics() = default;
};

class Resistor : public Electronics
{
private:
    double R_ = 10;
    double tol_;

public:
    explicit Resistor(double tol);
    Resistor(const Resistor &other) = default;
    Resistor &operator=(Resistor &&other) noexcept = default;
    bool operator==(const Resistor &other) const = default;
    double metric() const override;
    double tolerance() const;
    void print(std::ostream &out) const override;
};

class Capacitor : public Electronics
{
private:
    double C_ = 10;
    bool polar_;

public:
    explicit Capacitor(double f, bool polar);
    Capacitor(const Capacitor &other) = default;
    Capacitor &operator=(Capacitor &&other) noexcept = default;
    bool operator==(const Capacitor &other) const = default;
    double metric() const override;
    bool isElectrolytic() const;
    void print(std::ostream &out) const override;
};

class Inductor : public Electronics
{
private:
    double L_ = 10;
    bool air_core_;

public:
    explicit Inductor(double f, bool air_core);
    Inductor(const Inductor &other) = default;
    Inductor &operator=(Inductor &&other) noexcept = default;
    bool operator==(const Inductor &other) const = default;
    double metric() const override;
    bool isAirCore() const;
    void print(std::ostream &out) const override;
};