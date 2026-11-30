#include "Electric.h"
#include <cmath>
#include <istream>
#include <ostream>

Electric::operator double() const
{
    return this->metric();
}

bool Electric::operator==(const Electric& other) const
{
    return std::abs(other.metric()-metric())<1e-6;
}

std::ostream& operator<<(std::ostream& os, const Electric& obj)
{
    obj.print(os);
    return os;
}

std::istream& operator>>(std::istream& is, Electric& obj)
{
    obj.read(is);
    return is;
}