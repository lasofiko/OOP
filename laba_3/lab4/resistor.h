#pragma once
#include "Electric.h"

class resistor: public Electric
{
    private:
        double tolerance_;
        double resistance_;
    public:
        resistor();
        resistor(double resistance, double tolerance );
        Electric* clone() const override;
        double metric() const override;
        void print(std::ostream& os) const override;
        void read( std:: istream& is) override;
        double tolerance() const;
};
