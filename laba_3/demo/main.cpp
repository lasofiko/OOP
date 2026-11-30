#include <iostream>

class A
{
public:
    virtual ~A() noexcept = default;
};

class B: public A
{
private:
    int *_x;
public:
    B()
    {
        _x = new int[10];
        std::cout << "B::B() called" << std::endl;
    }

    ~B() noexcept
    {
        delete [] _x;
        _x = nullptr;

        std::cout << "B::~B() called" << std::endl;
    }
};

int main()
{
    A *obj = new B;
    delete obj;

    return 0;
}