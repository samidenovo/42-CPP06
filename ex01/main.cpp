#include "Serializer.hpp"
#include "Data.hpp"
#include <iostream>

int main()
{
    Data        data = {42};
    uintptr_t   raw = Serializer::serialize(&data);
    Data        *recovered = Serializer::deserialize(raw);

    std::cout << "Original address:         " << &data << std::endl;
    std::cout << "Recovered address:        " << recovered << std::endl;
    std::cout << "Serialized value:         " << raw << std::endl;
    std::cout << std::showbase << std::hex;
    std::cout << "Serialized value (hex):   " << raw << std::endl;
    std::cout << std::dec;

    if (recovered != &data)
    {
        std::cout << "Pointers do not match" << std::endl;
        return 1;
    }

    std::cout << "Pointers match!" << std::endl;
    std::cout << "Recovered value:          " << recovered->value << std::endl;
    std::cout << "Original value:           " << data.value << std::endl;

    return 0;
}
