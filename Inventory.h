#pragma once
#include <memory>
#include <string>

class Weapon;

class Inventory
{
public:
    
    explicit Inventory(std::string InSwordName);

    ~Inventory();
    
    Inventory(const Inventory& Other);
    
    Inventory& operator=(const Inventory& Other);

private:
    
    std::unique_ptr<Weapon> Sword;
};
