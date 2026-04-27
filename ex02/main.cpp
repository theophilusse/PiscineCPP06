#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <ctime>
#include <cstdlib>
#include <ctime>
#include <iostream>

Base *generate(void)
{
    int r;

    std::srand(424242);
    r = std::rand() % 3;
    switch (r)
    {
        case 0:
            return new A();
        case 1:
            return new B();
        case 2:
            return new C();
    }
    return NULL;
}

void identify(Base& p)
{
    try { (void)dynamic_cast<A&>(p); std::cout << "A" << std::endl; return; }
    catch (std::exception&) {}
    try { (void)dynamic_cast<B&>(p); std::cout << "B" << std::endl; return; }
    catch (std::exception&) {}
    try { (void)dynamic_cast<C&>(p); std::cout << "C" << std::endl; return; }
    catch (std::exception&) {}
}

void identify(Base* p)
{
    if (dynamic_cast<A*>(p))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "C" << std::endl;
}

int main(void)
{
    srand(time(NULL));

    std::cout << "--- Test avec pointeur ---" << std::endl;
    for (int i = 0; i < 6; i++)
    {
        Base* p = generate();
        identify(p);
        delete p;
    }

    std::cout << "\n--- Test avec reference ---" << std::endl;
    for (int i = 0; i < 6; i++)
    {
        Base* p = generate();
        identify(*p);
        delete p;
    }

    std::cout << "\n--- Test types fixes ---" << std::endl;
    Base* a = new A();
    Base* b = new B();
    Base* c = new C();

    identify(a);   identify(*a);
    identify(b);   identify(*b);
    identify(c);   identify(*c);

    delete a;
    delete b;
    delete c;

    return (0);
}