#include "route.h"
#include <utility>
#include <cmath>
#include <stdexcept>

std::size_t route::cnt_ = 0;

route:: route(const std:: string& name, double len, double time)
    : name_(name), len_(len), time_(time)
{
    if (len<0 || time<0 || !std::isfinite(len_) || !std::isfinite(time_))
        throw std::invalid_argument("Invalid route data");
    cnt_++;
}
 route::route(double len) :route("",len,0)
 {

 }

 route:: route(const route& other)
    : name_(other.name_), len_(other.len_), time_(other.time_)
{
    cnt_++;
}

route:: route(route&& other) noexcept 
    : name_(std::move(other.name_)), len_(other.len_), time_(other.time_)
{
    cnt_++;
}
route:: ~route()
{
    cnt_--;
}

const std::string& route:: getName() const
{
    return name_;
}
double route:: getLength() const
{
    return len_;
}
double route:: getTime() const
{
    return time_;
}
std:: size_t route:: cnt()
{
    return cnt_;
}
bool route::operator<(const route& other) const
{
    return len_<other.len_;
}
bool route::operator==(const route& other) const
{
    return !(*this < other) && !(other < *this);
}
std::ostream& operator<<(std::ostream& os, const route& r)
{
    os<<"("<<r.name_<<", "<<r.len_<<", "<<r.time_<<")";

    return os;
}