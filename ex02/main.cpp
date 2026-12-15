#include "Base.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main()
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    for (int i = 0; i < 5; ++i)
    {
        Base *object = generate();

        std::cout << "Pointer:      ";
        identify(object);
        std::cout << "Reference:    ";
        identify(*object);
        std::cout << std::endl;

        delete object;
    }

    Base test;
    std::cout << "Pointer:      ";
    identify(&test);
    std::cout << "Reference:    ";
    identify(test);
    std::cout << std::endl;

    return 0;
}
