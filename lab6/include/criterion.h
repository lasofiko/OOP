#pragma once

#include <string>
#include "order.h"

struct product
{
    std::string name;
    std::string category;
    int price;
};

class criterion
{
public:
    virtual ~criterion() = default;
    virtual bool matches(const order& o, const product& p) const = 0;
};

class price_criterion final : public criterion
{
    long long max_price_;

public:
    explicit price_criterion(long long max_price);
    bool matches(const order& o, const product& p) const override;
};

class category_criterion final : public criterion
{
    std::string category_;

public:
    explicit category_criterion(const std::string& category);
    bool matches(const order& o, const product& p) const override;
};

class all_criterion final : public criterion
{
public:
    bool matches(const order& o, const product& p) const override;
};
