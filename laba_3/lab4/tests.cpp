#include <gtest/gtest.h>
#include "collection.h"
#include "resistor.h"
#include "capacitor.h"
#include "inductor.h"
#include <sstream>
#include <iomanip>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

TEST(Metric, Resistor)
{
    resistor obj(100, 5);
    EXPECT_DOUBLE_EQ(obj.metric(), 100);
    EXPECT_DOUBLE_EQ(obj.tolerance(), 5);
}

TEST(Metric, Capacitor)
{
    capacitor obj(0.0001, true);
    EXPECT_NEAR(obj.metric(), 31.830988618379067, 1e-10);
    EXPECT_TRUE(obj.isElectrolytic());
    EXPECT_FALSE(capacitor().isElectrolytic());
}

TEST(Metric, Inductor)
{
    inductor obj(0.1, true);
    EXPECT_NEAR(obj.metric(), 31.41592653589793, 1e-10);
    EXPECT_TRUE(obj.isAirCore());
    EXPECT_FALSE(inductor().isAirCore());
}

TEST(Metric, DefaultsAndZero)
{
    EXPECT_DOUBLE_EQ(resistor().metric(), 0);
    EXPECT_DOUBLE_EQ(inductor().metric(), 0);
    EXPECT_NEAR(capacitor().metric(), 3183.098861837907, 1e-9);
}

TEST(Validation, Resistor)
{
    EXPECT_THROW(resistor(-1, 5), std::invalid_argument);
    EXPECT_THROW(resistor(1, -1), std::invalid_argument);
    EXPECT_THROW(resistor(1, 101), std::invalid_argument);
    EXPECT_THROW(resistor(std::numeric_limits<double>::infinity(), 1), std::invalid_argument);
    EXPECT_THROW(resistor(1, std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
}

TEST(Validation, Capacitor)
{
    EXPECT_THROW(capacitor(0, false), std::invalid_argument);
    EXPECT_THROW(capacitor(-1, false), std::invalid_argument);
    EXPECT_THROW(capacitor(std::numeric_limits<double>::quiet_NaN(), false), std::invalid_argument);
    EXPECT_THROW(capacitor(std::numeric_limits<double>::denorm_min(), false), std::invalid_argument);
}

TEST(Validation, Inductor)
{
    EXPECT_THROW(inductor(-1, false), std::invalid_argument);
    EXPECT_THROW(inductor(std::numeric_limits<double>::infinity(), false), std::invalid_argument);
    EXPECT_THROW(inductor(std::numeric_limits<double>::max(), false), std::invalid_argument);
}

TEST(Operators, EqualityAndDouble)
{
    resistor a(10, 1), b(10 + 1e-7, 2), c(11, 1);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
    EXPECT_DOUBLE_EQ(static_cast<double>(a), 10);
    inductor zero;
    EXPECT_TRUE(resistor() == zero);
}

TEST(Polymorphism, Casts)
{
    capacitor obj;
    Electric* base = &obj;
    EXPECT_NE(dynamic_cast<capacitor*>(base), nullptr);
    EXPECT_EQ(dynamic_cast<resistor*>(base), nullptr);
    EXPECT_EQ(dynamic_cast<inductor*>(base), nullptr);
}

template<class T>
void checkRoundTrip(const T& original, const std::string& name)
{
    std::stringstream stream;
    stream << std::fixed << std::setprecision(2);
    const auto flags = stream.flags();
    stream << original;
    EXPECT_EQ(stream.flags(), flags);
    EXPECT_EQ(stream.precision(), 2);
    EXPECT_EQ(stream.str().find(name + " "), 0u);
    T copy;
    stream >> copy;
    ASSERT_FALSE(stream.fail());
    std::ostringstream output;
    output << copy;
    EXPECT_EQ(output.str(), stream.str());
}

TEST(Streams, ResistorRoundTrip)
{
    checkRoundTrip(resistor(1.2345678912345, 0.000000123), "resistor");
}

TEST(Streams, CapacitorRoundTrip)
{
    checkRoundTrip(capacitor(1.23456789123e-6, true), "capacitor");
}

TEST(Streams, InductorRoundTrip)
{
    checkRoundTrip(inductor(0.123456789123, true), "inductor");
}

TEST(Streams, InvalidInputPreservesResistor)
{
    resistor obj(50, 5);
    for (const char* text : {"resistor -1 5 -1", "wrong 10 5 10",
                                   "resistor 10 5 99", "resistor abc"})
    {
        std::istringstream input(text);
        input >> obj;
        EXPECT_TRUE(input.fail());
        EXPECT_DOUBLE_EQ(obj.metric(), 50);
        EXPECT_DOUBLE_EQ(obj.tolerance(), 5);
    }
}

TEST(Streams, InvalidFlagsAndMetrics)
{
    capacitor c(0.0001, true);
    std::istringstream badFlag("capacitor 0.0001 2 31.830988618379067");
    badFlag >> c;
    EXPECT_TRUE(badFlag.fail());
    EXPECT_TRUE(c.isElectrolytic());
    std::istringstream badValue("capacitor 0 0 0");
    badValue >> c;
    EXPECT_TRUE(badValue.fail());
    EXPECT_NEAR(c.metric(), 31.830988618379067, 1e-10);
    inductor l(0.1, true);
    std::istringstream badMetric("inductor 0.2 0 0");
    badMetric >> l;
    EXPECT_TRUE(badMetric.fail());
    EXPECT_TRUE(l.isAirCore());
    EXPECT_NEAR(l.metric(), 31.41592653589793, 1e-10);
}

TEST(Collection, Empty)
{
    collect obj;
    EXPECT_EQ(obj.size(), 0u);
    EXPECT_DOUBLE_EQ(obj.totalMetric(), 0);
    EXPECT_EQ(obj.countTypes().resistors, 0u);
    EXPECT_THROW(obj.at(0), std::out_of_range);
    EXPECT_THROW(obj.remove(0), std::out_of_range);
    EXPECT_THROW(obj.add(nullptr), std::invalid_argument);
}

TEST(Collection, GrowthAndDuplicate)
{
    collect obj;
    auto first = new resistor(1, 1);
    obj.add(first);
    EXPECT_THROW(obj.add(first), std::invalid_argument);
    for (int i = 2; i <= 20; ++i)
        obj.add(new resistor(i, 1));
    EXPECT_EQ(obj.size(), 20u);
    EXPECT_DOUBLE_EQ(obj.totalMetric(), 210);
    EXPECT_EQ(&obj.at(0), first);
}

TEST(Collection, CountTypesAndSum)
{
    collect obj;
    obj.add(new resistor(100, 5));
    obj.add(new resistor(50, 1));
    obj.add(new capacitor(0.0001, false));
    obj.add(new inductor(0.1, true));
    TypeCount counts = obj.countTypes();
    EXPECT_EQ(counts.resistors, 2u);
    EXPECT_EQ(counts.capacitors, 1u);
    EXPECT_EQ(counts.inductors, 1u);
    EXPECT_NEAR(obj.totalMetric(), 213.246915154277, 1e-9);
    const collect& ref = obj;
    EXPECT_DOUBLE_EQ(ref.at(0).metric(), 100);
    EXPECT_THROW(ref.at(4), std::out_of_range);
}

TEST(Collection, RemoveAndReuse)
{
    collect obj;
    obj.add(new resistor(1, 1));
    obj.add(new capacitor());
    obj.add(new inductor(0.1, false));
    obj.remove(1);
    EXPECT_EQ(obj.size(), 2u);
    EXPECT_NE(dynamic_cast<inductor*>(&obj.at(1)), nullptr);
    obj.remove(1);
    obj.remove(0);
    EXPECT_EQ(obj.size(), 0u);
    obj.add(new resistor(10, 1));
    EXPECT_DOUBLE_EQ(obj.totalMetric(), 10);
}

TEST(Collection, DeepCopy)
{
    collect original;
    original.add(new resistor(10, 1));
    original.add(new capacitor());
    original.add(new inductor());
    collect copy(original);
    EXPECT_NE(&copy.at(0), &original.at(0));
    EXPECT_NE(dynamic_cast<capacitor*>(&copy.at(1)), nullptr);
    EXPECT_NE(dynamic_cast<inductor*>(&copy.at(2)), nullptr);
    std::istringstream input("resistor 20 2 20");
    input >> copy.at(0);
    EXPECT_DOUBLE_EQ(original.at(0).metric(), 10);
    EXPECT_DOUBLE_EQ(copy.at(0).metric(), 20);
    copy.remove(1);
    EXPECT_EQ(original.size(), 3u);
}

TEST(Collection, CopyAssignmentAndSelf)
{
    collect a, b;
    a.add(new resistor(10, 1));
    b.add(new capacitor());
    b = a;
    EXPECT_EQ(b.size(), 1u);
    EXPECT_NE(&a.at(0), &b.at(0));
    a = a;
    EXPECT_DOUBLE_EQ(a.totalMetric(), 10);
    collect empty;
    b = empty;
    EXPECT_EQ(b.size(), 0u);
}

TEST(Collection, MoveAndSelf)
{
    collect a;
    a.add(new resistor(10, 1));
    Electric* address = &a.at(0);
    collect b(std::move(a));
    EXPECT_EQ(a.size(), 0u);
    EXPECT_EQ(&b.at(0), address);
    a.add(new capacitor());
    a = std::move(b);
    EXPECT_EQ(b.size(), 0u);
    EXPECT_EQ(&a.at(0), address);
    collect& alias = a;
    a = std::move(alias);
    EXPECT_EQ(&a.at(0), address);
}

class Tracked : public Electric
{
public:
    inline static int alive = 0;
    inline static int copiesBeforeThrow = -1;
    Tracked() { ++alive; }
    ~Tracked() override { --alive; }
    double metric() const override { return 1; }
    void print(std::ostream&) const override {}
    void read(std::istream&) override {}
    Electric* clone() const override
    {
        if (copiesBeforeThrow == 0)
            throw std::runtime_error("Copy failure");
        if (copiesBeforeThrow > 0)
            --copiesBeforeThrow;
        return new Tracked();
    }
};

TEST(Memory, VirtualDestructionAndRemove)
{
    {
        std::unique_ptr<Electric> obj = std::make_unique<Tracked>();
        EXPECT_EQ(Tracked::alive, 1);
    }
    EXPECT_EQ(Tracked::alive, 0);
    {
        collect obj;
        obj.add(new Tracked());
        obj.add(new Tracked());
        obj.remove(0);
        EXPECT_EQ(Tracked::alive, 1);
    }
    EXPECT_EQ(Tracked::alive, 0);
}

TEST(Memory, FailedCopyCleansUpAndPreservesDestination)
{
    {
        collect original, destination;
        original.add(new Tracked());
        original.add(new Tracked());
        destination.add(new resistor(7, 1));
        Tracked::copiesBeforeThrow = 1;
        EXPECT_THROW({ collect copy(original); }, std::runtime_error);
        EXPECT_EQ(Tracked::alive, 2);
        Tracked::copiesBeforeThrow = 1;
        EXPECT_THROW(destination = original, std::runtime_error);
        EXPECT_DOUBLE_EQ(destination.totalMetric(), 7);
        EXPECT_EQ(Tracked::alive, 2);
        Tracked::copiesBeforeThrow = -1;
    }
    EXPECT_EQ(Tracked::alive, 0);
}
