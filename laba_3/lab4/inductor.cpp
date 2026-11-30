#include "inductor.h"
#include "constants.h"
#include <cmath>
#include <stdexcept>
#include <istream>
#include <ostream>
#include <string>
#include <iomanip>
#include <limits>

inductor::inductor(double inductance, bool air_core)
    : inductance_(inductance), air_core_(air_core)
{
    if (!std::isfinite(inductance) || inductance < 0)
    {
        throw std::invalid_argument("Invalid inductance");
    }

    if (!std::isfinite(metric()))
    {
        throw std::invalid_argument("Invalid impedance");
    }
}

inductor::inductor() : inductor(0.0, false)
{
}

double inductor::metric() const
{
    return electronics::omega * inductance_;
}

bool inductor::isAirCore() const
{
    return air_core_;
}
void inductor::read(std::istream& is)
{
    double inductance;
    int air_core;
    std::string type;
    double printM;

    if (!(is >> type >> inductance >> air_core >> printM))
        return;

    if (type != "inductor"|| (air_core!=0 && air_core!=1))
    {
        is.setstate(std::ios::failbit);
        return;
    }    
    
    try
    {
        inductor temporary(inductance, air_core!=0);
        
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

void inductor::print(std::ostream& os) const
{
    const auto oldPrecision = os.precision();
    const auto oldFlags = os.flags();

    os << std::defaultfloat << std::setprecision(std::numeric_limits<double>::max_digits10) << "inductor " << inductance_ << ' '<< static_cast<int>(air_core_) << ' ' << metric();

    os.precision(oldPrecision);
    os.flags(oldFlags);
}
Electric* inductor::clone() const
{
    return new inductor(*this);
}
