#include "criterion.h"
#include <stdexcept>

price_criterion::price_criterion(long long max_price) : max_price_(max_price)
{
    if (max_price < 0)
        throw std::invalid_argument("Maximum price cannot be negative");
}

bool price_criterion::matches(const order& o, const product& p) const
{
    return o.totalPrice(p.price) <= max_price_;
}

category_criterion::category_criterion(const std::string& category)
    : category_(category)
{
    if (category.empty())
        throw std::invalid_argument("Category cannot be empty");
}

bool category_criterion::matches(const order&, const product& p) const
{
    return p.category == category_;
}

bool all_criterion::matches(const order&, const product&) const
{
    return true;
}
