#include <iostream>
#include "calculator.h"

int main()
{
    Calculator calc;
    std::cout << "5 + 2 = " << calc.Add(5, 2) << std::endl;
    std::cout << "5 - 2 = " << calc.Sub(5, 2) << std::endl;

    return 0;
}
