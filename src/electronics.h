#include <iostream>

class Electronics
{
private:
    /**/
public:
    /**/
    virtual double metric() const = 0;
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
}