#pragma once 
#include "Electric.h"
class capacitor : public Electric
{
    private:
        double capacitance_;
        bool polar_;

    public:
        capacitor();
        capacitor(double capacitance, bool polar);

        Electric* clone() const override;
        double metric() const override;
        void print(std::ostream& os) const override;
        void read(std::istream& is) override;

        bool isElectrolytic() const;
};