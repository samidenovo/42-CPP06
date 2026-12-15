#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>

Base::~Base()
{}

Base* generate(void)
{
    int choice = std::rand() % 3;

    if (choice == 0)
    {
        //std::cout << "Generated:    A" << std::endl;
        return new A;
    }
    if (choice == 1)
    {
        //std::cout << "Generated:    B" << std::endl;
        return new B;
    }
    //std::cout << "Generated:    C" << std::endl;
    return new C;
}

void identify(Base *p)
{
    // dynamic_cast checks the actual object type at runtime. Base is
    // polymorphic because it has a virtual destructor. A failed pointer cast
    // returns NULL, so each condition checks whether the object is that type.
    if (dynamic_cast<A*>(p))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknown type" << std::endl;
}

void identify(Base &p)
{
    bool matched = false;

    try
    {
        // Unlike a pointer cast, a failed reference cast throws an exception.
        // The void cast discards the result; only the success of the check matters.
        (void)dynamic_cast<A&>(p);
        matched = true;
    }
    catch (const std::exception&)
    {}
    if (matched)
    {
        std::cout << "A" << std::endl;
        return;
    }

    try
    {
        (void)dynamic_cast<B&>(p);
        matched = true;
    }
    catch (const std::exception&)
    {}
    if (matched)
    {
        std::cout << "B" << std::endl;
        return;
    }

    try
    {
        (void)dynamic_cast<C&>(p);
        matched = true;
    }
    catch (const std::exception&)
    {}
    if (matched)
    {
        std::cout << "C" << std::endl;
        return;
    }

    std::cout << "Unknown type" << std::endl;
}
