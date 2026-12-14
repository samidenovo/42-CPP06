#include "Serializer.hpp"
#include "Data.hpp"
#include <iostream>

int main()
{
    Data        data = {42};
    uintptr_t   raw = Serializer::serialize(&data);
    Data        *recovered = Serializer::deserialize(raw);

    std::cout << "Original address:     " << &data << std::endl;
    std::cout << "Recovered address:    " << recovered << std::endl;

    if (recovered != &data)
    {
        std::cout << "Pointers do not match" << std::endl;
        return 1;
    }

    std::cout << "Pointers match!" << std::endl;
    std::cout << "Value: " << recovered->value << std::endl;
    return 0;
}
