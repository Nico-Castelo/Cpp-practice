#include "Weapon.h"

#include <iostream>

Weapon::Weapon(std::string InName)
    : Name(std::move(InName))
{
}

Weapon::~Weapon()
{
    std::cout << "Weapon: " << Name << " destroyed" << "\n";
}
