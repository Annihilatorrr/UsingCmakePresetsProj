#pragma once
#include <stdexcept>

#if defined(_WIN32)
    #if defined(CALCULATOR_BUILD)
        #define CALC_API __declspec(dllexport)
    #else
        #define CALC_API __declspec(dllimport)
    #endif
#else
    #define CALC_API
#endif

namespace calc
{

class CALC_API Calculator
{
  public:
    double add(double a, double b) const noexcept;
    double sub(double a, double b) const noexcept;
    double mul(double a, double b) const noexcept;
    double div(double a, double b) const; // throws on division by zero
};

} // namespace calc
