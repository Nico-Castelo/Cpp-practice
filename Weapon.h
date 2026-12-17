#pragma once
#include <string>

class Weapon
{
public:
    
    explicit Weapon(std::string InName);
    ~Weapon();
    
private:
    
    std::string Name;
};
