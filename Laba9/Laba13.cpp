
#include <array>
#include <iostream>
#include <algorithm>
#include <cstddef>


struct Leg
{
    int length;
    
};

int *a {&Leg.length};

struct Arm
{
    int power;
};

struct Person
{
    std::array<Leg, 2> legs;
    std::array<Arm, 2> arms;
};

int main()
{
    Person person;
}