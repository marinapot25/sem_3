#include "my_math.hpp"
#include <iostream>
#include <cmath>

double factorial(int n)
{
    double result = 1;
    for(int i = 2; i <= n; i++)
    {
        result = result * i;
    }
    return result;
}

AnswerHandler my_sin(double x)
{
    double result = 0;
    for(int n = 0; n < 10; n++)
    {
        result += pow(-1, n) * pow(x, 2*n+1) / factorial(2*n+1);
    }
    return {x, result};
}