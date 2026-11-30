#pragma once
#include "Electric.h"
class inductor: public Electric
{
    private:
        double inductance_;
        bool air_core_;

    public:
        inductor();
        inductor(double inductance, bool air_core);
        double metric() const override;
        void print(std::ostream& os) const override;
        void read(std::istream& is) override;
        bool isAirCore() const;
};