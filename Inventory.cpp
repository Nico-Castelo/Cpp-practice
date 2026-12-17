#include "Inventory.h"

#include "Weapon.h"

Inventory::Inventory(std::string InSwordName)
    : Sword(std::make_unique<Weapon>(std::move(InSwordName)))
{
}

Inventory::~Inventory()
{
}

Inventory::Inventory(const Inventory& Other)
    : Sword(std::make_unique<Weapon>(*Other.Sword))
{
}

Inventory& Inventory::operator=(const Inventory& Other)
{
    if (this == &Other) return *this;
    
    Sword = std::make_unique<Weapon>(*Other.Sword);
    
    return *this;
}
