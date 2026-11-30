#pragma once
#include <iosfwd>

class Electric
{
    public:
        virtual ~Electric()=default;
        virtual double metric() const=0;
        virtual void print(std :: ostream& os) const =0;
        virtual void read(std :: istream& is)=0;
        explicit operator double() const;
        bool operator == (const Electric& other) const; 
        virtual Electric* clone() const = 0;
};

std :: ostream& operator<<(std :: ostream& os, const Electric& obj);
std :: istream& operator>>(std:: istream& is, Electric& obj);