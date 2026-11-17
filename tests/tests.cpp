#include <gtest/gtest.h>

#include <limits>
#include <memory>
#include <numbers>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "electronics.h"
#include "electronics_collection.h"

namespace
{
    constexpr double EPS = 1e-9;
    constexpr double PI = std::numbers::pi;

    std::string toString(const Electronics &item)
    {
        std::ostringstream out;
        out << item;
        return out.str();
    }
}

TEST(Metric, Resistor)
{
    EXPECT_NEAR(Resistor(220.0, 5.0).metric(), 220.0, EPS);
}

TEST(Metric, Capacitor)
{
    EXPECT_NEAR(Capacitor(0.001, 100.0, false).metric(), 1.0 / (2 * PI * 100.0 * 0.001), EPS);
}

TEST(Metric, Inductor)
{
    EXPECT_NEAR(Inductor(0.5, 100.0, false).metric(), 2 * PI * 100.0 * 0.5, EPS);
}

TEST(Frequency, ChangesReactiveImpedance)
{
    Capacitor c(0.001, 50.0, false);
    Inductor l(0.5, 50.0, false);
    const double zc = c.metric();
    const double zl = l.metric();
    c.setFreq(100.0);
    l.setFreq(100.0);
    EXPECT_NEAR(c.metric(), zc / 2, EPS);
    EXPECT_NEAR(l.metric(), zl * 2, EPS);
}

TEST(Specific, Tolerance)
{
    EXPECT_NEAR(Resistor(220.0, 5.0).tolerance(), 5.0, EPS);
}

TEST(Specific, IsElectrolytic)
{
    EXPECT_TRUE(Capacitor(0.001, 50.0, true).isElectrolytic());
    EXPECT_FALSE(Capacitor(0.001, 50.0, false).isElectrolytic());
}

TEST(Specific, IsAirCore)
{
    EXPECT_TRUE(Inductor(0.5, 50.0, true).isAirCore());
    EXPECT_FALSE(Inductor(0.5, 50.0, false).isAirCore());
}

TEST(DynamicCast, CorrectTypeIsNotNull)
{
    std::unique_ptr<Electronics> r = std::make_unique<Resistor>();
    std::unique_ptr<Electronics> c = std::make_unique<Capacitor>();
    std::unique_ptr<Electronics> l = std::make_unique<Inductor>();
    EXPECT_NE(dynamic_cast<Resistor *>(r.get()), nullptr);
    EXPECT_NE(dynamic_cast<Capacitor *>(c.get()), nullptr);
    EXPECT_NE(dynamic_cast<Inductor *>(l.get()), nullptr);
}

TEST(DynamicCast, WrongTypeIsNull)
{
    std::unique_ptr<Electronics> r = std::make_unique<Resistor>();
    EXPECT_EQ(dynamic_cast<Capacitor *>(r.get()), nullptr);
    EXPECT_EQ(dynamic_cast<Inductor *>(r.get()), nullptr);
}

TEST(Collection, TotalMetric)
{
    ElectronicsCollection col;
    col.add(new Resistor(220.0, 5.0));
    col.add(new Capacitor(0.001, 100.0, false));
    col.add(new Inductor(0.5, 100.0, true));
    EXPECT_NEAR(col.totalMetric(), 220.0 + 1.0 / (2 * PI * 100.0 * 0.001) + 2 * PI * 100.0 * 0.5, EPS);
}

TEST(Collection, CountByType)
{
    ElectronicsCollection col;
    col.add(new Resistor());
    col.add(new Capacitor());
    col.add(new Capacitor());
    col.add(new Inductor());
    col.add(new Inductor());
    col.add(new Inductor());
    const TypeCount count = col.countByType();
    EXPECT_EQ(count.resistors, 1u);
    EXPECT_EQ(count.capacitors, 2u);
    EXPECT_EQ(count.inductors, 3u);
}

TEST(Collection, AddRejectsNullAndDuplicate)
{
    ElectronicsCollection col;
    EXPECT_THROW(col.add(nullptr), std::invalid_argument);
    auto *r = new Resistor();
    col.add(r);
    EXPECT_THROW(col.add(r), std::invalid_argument);
    EXPECT_EQ(col.size(), 1u);
}

TEST(Collection, RemoveDeletesObject)
{
    ElectronicsCollection col;
    auto *r = new Resistor();
    col.add(r);
    col.remove(r);
    EXPECT_EQ(col.size(), 0u);
}

TEST(Collection, RemoveRequiresSamePointer)
{
    ElectronicsCollection col;
    col.add(new Resistor(220.0, 5.0));
    Resistor equalCopy(220.0, 5.0);
    EXPECT_THROW(col.remove(&equalCopy), std::out_of_range);
    EXPECT_THROW(col.remove(nullptr), std::out_of_range);
    EXPECT_EQ(col.size(), 1u);
}

TEST(Collection, SearchByTypeAndValue)
{
    ElectronicsCollection col;
    col.add(new Capacitor(0.001, 50.0, true));
    Capacitor same(0.001, 50.0, true);
    Capacitor other(0.002, 50.0, true);
    Resistor wrongType;
    EXPECT_TRUE(col.search(&same));
    EXPECT_FALSE(col.search(&other));
    EXPECT_FALSE(col.search(&wrongType));
    EXPECT_FALSE(col.search(nullptr));
}

TEST(Collection, MoveConstructAndAssign)
{
    ElectronicsCollection a;
    a.add(new Resistor(1.0, 0.0));
    ElectronicsCollection b(std::move(a));
    EXPECT_EQ(b.size(), 1u);

    ElectronicsCollection c;
    c.add(new Resistor(2.0, 0.0)); // старый объект должен удалиться без утечки
    c = std::move(b);
    EXPECT_EQ(c.size(), 1u);
    EXPECT_NEAR(c.totalMetric(), 1.0, EPS);
}

TEST(Collection, InspectSpecific)
{
    ElectronicsCollection col;
    col.add(new Resistor(220.0, 5.0));
    col.add(new Capacitor(0.001, 50.0, true));
    col.add(new Inductor(0.5, 50.0, false));
    std::ostringstream out;
    col.inspectSpecific(out);
    EXPECT_EQ(out.str(), "Resistor tolerance: 5%\nCapacitor electrolytic: Yes\nInductor air core: No\n");
}

TEST(StreamOutput, ContainsClassNameAndFields)
{
    EXPECT_EQ(toString(Resistor(220.0, 5.0)), "Resistor: R=220 tol=5%;\n");
    EXPECT_EQ(toString(Capacitor(2.0, 50.0, true)), "Capacitor: C=2F polar=1;\n");
    EXPECT_EQ(toString(Inductor(3.0, 50.0, false)), "Inductor: L=3H air_core=0;\n");
}

TEST(StreamInput, ResistorKeepsFrequency)
{
    Resistor r;
    std::istringstream in("220 5");
    in >> r;
    ASSERT_FALSE(in.fail());
    EXPECT_NEAR(r.metric(), 220.0, EPS);
    EXPECT_NEAR(r.tolerance(), 5.0, EPS);
}

TEST(StreamInput, CapacitorKeepsFrequency)
{
    Capacitor c;
    c.setFreq(100.0);
    std::istringstream in("0.001 1");
    in >> c;
    ASSERT_FALSE(in.fail());
    EXPECT_TRUE(c.isElectrolytic());
    EXPECT_NEAR(c.metric(), 1.0 / (2 * PI * 100.0 * 0.001), EPS);
    EXPECT_EQ(toString(c), "Capacitor: C=0.001F polar=1;\n"); // прочитанное значение попало в поле, а не в частоту
}

TEST(StreamInput, InductorKeepsFrequency)
{
    Inductor l;
    l.setFreq(100.0);
    std::istringstream in("0.5 1");
    in >> l;
    ASSERT_FALSE(in.fail());
    EXPECT_TRUE(l.isAirCore());
    EXPECT_NEAR(l.metric(), 2 * PI * 100.0 * 0.5, EPS);
    EXPECT_EQ(toString(l), "Inductor: L=0.5H air_core=1;\n"); // прочитанное значение попало в поле, а не в частоту
}

TEST(StreamInput, BadFormatSetsFailAndKeepsObject)
{
    Resistor r(220.0, 5.0);
    std::istringstream in("abc");
    in >> r;
    EXPECT_TRUE(in.fail());
    EXPECT_NEAR(r.tolerance(), 5.0, EPS);
}

TEST(StreamInput, InvalidValueThrows)
{
    Capacitor c;
    std::istringstream in("-1 0");
    EXPECT_THROW(in >> c, std::invalid_argument);
}

TEST(Comparison, BaseComparesMetric)
{
    const Resistor r(100.0, 1.0);
    const Inductor l(100.0 / (2 * PI * 50.0), 50.0, false);
    const Resistor different(101.0, 1.0);
    const Electronics &a = r;
    const Electronics &b = l;
    const Electronics &d = different;
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == d);
    EXPECT_TRUE(a != d);
}

TEST(Comparison, DerivedComparesFields)
{
    EXPECT_TRUE(Resistor(100.0, 1.0) == Resistor(100.0, 1.0));
    EXPECT_TRUE(Resistor(100.0, 1.0) != Resistor(101.0, 1.0));
    EXPECT_TRUE(Resistor(100.0, 1.0) < Resistor(101.0, 1.0));
}

TEST(Conversion, DoubleEqualsMetric)
{
    const Inductor l(0.5, 60.0, false);
    const Electronics &base = l;
    EXPECT_DOUBLE_EQ(static_cast<double>(base), l.metric());
}

TEST(Edge, InvalidFrequency)
{
    Resistor r;
    EXPECT_THROW(r.setFreq(0.0), std::invalid_argument);
    EXPECT_THROW(r.setFreq(-1.0), std::invalid_argument);
    EXPECT_THROW(r.setFreq(std::numeric_limits<double>::infinity()), std::invalid_argument);
    EXPECT_THROW(Capacitor(1.0, 0.0, false), std::invalid_argument);
    EXPECT_THROW(Inductor(1.0, -50.0, false), std::invalid_argument);
}

TEST(Edge, InvalidFields)
{
    EXPECT_THROW(Resistor(-1.0, 0.0), std::invalid_argument);
    EXPECT_THROW(Resistor(1.0, -1.0), std::invalid_argument);
    EXPECT_NO_THROW(Resistor(0.0, 0.0));
    EXPECT_THROW(Capacitor(0.0, 50.0, false), std::invalid_argument);
    EXPECT_THROW(Inductor(-1.0, 50.0, false), std::invalid_argument);
}

TEST(Edge, EmptyCollection)
{
    ElectronicsCollection col;
    std::ostringstream out;
    col.printAll(out);
    col.inspectSpecific(out);
    EXPECT_EQ(col.size(), 0u);
    EXPECT_NEAR(col.totalMetric(), 0.0, EPS);
    const TypeCount count = col.countByType();
    EXPECT_EQ(count.resistors + count.capacitors + count.inductors, 0u);
    EXPECT_TRUE(out.str().empty());
    EXPECT_NO_THROW(col.clear());
}

TEST(Memory, DeleteThroughBasePointer)
{
    Electronics *items[] = {new Resistor(), new Capacitor(), new Inductor()};
    for (Electronics *item : items)
        delete item;
}