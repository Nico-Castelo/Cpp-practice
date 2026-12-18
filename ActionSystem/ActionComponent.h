#pragma once
#include <string>
#include <unordered_map>

#include "Action.h"

class ActionComponent
{
public:
    
    void AddAction(const std::string& Name);
    
    bool StartActionByName(const std::string& Name);
    
    void StopActionByName(const std::string& Name);
    
    const Action* GetAction(const std::string& Name) const;
    
private:
    
    std::unordered_map<std::string, Action> Actions;
};
