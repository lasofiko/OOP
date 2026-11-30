#include "resistor.h"
#include <cmath>
#include <stdexcept>
#include <istream>
#include <ostream>
#include <string>
#include <iomanip>
#include <limits>

resistor::resistor(double resistance, double tolerance)
    : tolerance_(tolerance), resistance_(resistance)
{
    if (!std::isfinite(resistance) || resistance < 0)
    {
        throw std::invalid_argument("Invalid resistance");
    }

    if (!std::isfinite(tolerance) || tolerance < 0 || tolerance > 100)
    {
        throw std::invalid_argument("Invalid tolerance");
    }
}

resistor::resistor() : resistor(0.0, 0.0)
{
}

double resistor::metric() const
{
    return resistance_;
}

double resistor::tolerance() const
{
    return tolerance_;
}
void resistor::read(std::istream& is)
{
    double resistance;
    double tolerance;
    std::string type;
    double printM;

    if (!(is >> type >> resistance >> tolerance >> printM))
        return;

    if (type != "resistor")
    {
        is.setstate(std::ios::failbit);
        return;
    }    
    
    try
    {
        resistor temporary(resistance, tolerance);
        
        if (!std::isfinite(printM) || std::abs(printM - temporary.metric()) >= 1e-6)
        {
            is.setstate(std::ios::failbit);
            return;
        }
        *this = temporary;
    }
    catch (const std::invalid_argument&)
    {
        is.setstate(std::ios::failbit);
    }
}

void resistor::print(std::ostream& os) const
{
    const auto oldPrecision = os.precision();
    const auto oldFlags = os.flags();

    os << std::defaultfloat << std::setprecision(std::numeric_limits<double>::max_digits10) << "resistor " << resistance_ << ' '<< tolerance_ << ' ' << metric();

    os.precision(oldPrecision);
    os.flags(oldFlags);
}
Electric* resistor::clone() const
{
    return new resistor(*this);
}
