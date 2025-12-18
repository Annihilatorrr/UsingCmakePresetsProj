#include "Calculator.h"

namespace calc
{

double Calculator::add(double a, double b) const noexcept
{
    return a + b;
}
double Calculator::sub(double a, double b) const noexcept
{
    return a - b;
}
double Calculator::mul(double a, double b) const noexcept
{
    return a * b;
}

double Calculator::div(double a, double b) const
{
    if(b == 0.0)
        throw std::runtime_error("division by zero");
    return a / b;
}

} // namespace calc
