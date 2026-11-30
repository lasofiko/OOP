#pragma once

#include "route.h"

class criterion
{
    public:
        virtual ~criterion() = default;
        virtual bool matches(const route& r) const = 0;
};

class len_criterion: public criterion
{
    private:
        double max_len_;
    public:

        explicit len_criterion(double max_len);
        bool matches(const route& r) const override;

};

class all_criterion: public criterion
{
    bool matches(const route& r) const override;
};