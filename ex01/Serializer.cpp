#include "Serializer.hpp"

uintptr_t Serializer::serialize(Data* ptr)
{
    // reinterpret_cast allows this low-level conversion from a pointer to an
    // integer capable of holding it; it does not copy the Data object.
    return reinterpret_cast<uintptr_t>(ptr);
}

Data* Serializer::deserialize(uintptr_t raw)
{
    // Converting the unchanged integer back to the original pointer type
    // recovers the pointer; the object must still be alive before it is used.
    return reinterpret_cast<Data*>(raw);
}

Serializer::Serializer()
{}

Serializer::Serializer(const Serializer&)
{}

Serializer& Serializer::operator=(const Serializer&)
{
    return *this;
}

Serializer::~Serializer()
{}
