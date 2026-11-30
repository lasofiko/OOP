#include "capacitor.h"
#include "constants.h"
#include <cmath>
#include <stdexcept>
#include <istream>
#include <ostream>
#include <string>
#include <iomanip>
#include <limits>

capacitor::capacitor(double capacitance, bool polar)
    : capacitance_(capacitance), polar_(polar)
{
    if(!std:: isfinite(capacitance) || capacitance<=0)
        throw std::invalid_argument("Invalid capacitance");
    
    const double impedance = metric();

    if(!std::isfinite(impedance) ||impedance<=0 )
        throw std::invalid_argument("Invalid impedance");
}
capacitor::capacitor() : capacitor(1e-6, false)
{
}

double capacitor::metric() const
{
    return 1.0 / (electronics::omega * capacitance_);
}

bool capacitor::isElectrolytic() const
{
    return polar_;
}

void capacitor:: read(std:: istream& is)
{
    std::string type;
    double capacitance, printM;
    int polar;
    if(!(is>>type>>capacitance>>polar>>printM))
        return;
    if(type!="capacitor"||(polar!=0 && polar!=1))
        {
            is.setstate(std::ios::failbit);
            return;
        }
    try
    {
        capacitor temporary(capacitance, polar!=0);
        if (!std::isfinite(printM) || std::abs(printM-temporary.metric())>= 1e-6)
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
void capacitor::print(std::ostream& os) const
{
    const auto oldPrecision = os.precision();
    const auto oldFlags = os.flags();

    os << std::defaultfloat << std::setprecision(std::numeric_limits<double>::max_digits10)
       << "capacitor " << capacitance_ << ' '
       << static_cast<int>(polar_) << ' ' << metric();

    os.precision(oldPrecision);
    os.flags(oldFlags);
}
Electric* capacitor::clone() const
{
    return new capacitor(*this);
}
