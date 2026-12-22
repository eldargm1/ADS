// Copyright 2026 eldargm1

#define EASY_EXAMPLE
#ifdef EASY_EXAMPLE

#include <iomanip>
#include <iostream>

#include "../lib_easy_example/easy_example.h"

int main() {
    int a = 1;
    int b = 4;
    float result = 0.0f;

    try {
        result = division(a, b);
        std::cout << a << " / " << b << " = "
            << std::setprecision(2) << result << std::endl;
    }
    catch (const std::exception& err) {
        std::cerr << err.what() << std::endl;
    }

    a = 1;
    b = 0;

    try {
        result = division(a, b);
        std::cout << a << " / " << b << " = "
            << std::setprecision(2) << result << std::endl;
    }
    catch (const std::exception& err) {
        std::cerr << err.what() << std::endl;
    }

    return 0;
}

#endif  // EASY_EXAMPLE