#include "Action.h"

#include <iostream>

Action::Action(std::string InName)
    : Name(std::move(InName))
{
}

bool Action::TryStart()
{
    if (IsRunning())
    {
        return false;
    }
    
    bIsRunning = true;
    std::cout << Name << " started" << "\n";
    
    return true;
}

void Action::Stop()
{
    if (!IsRunning())
    {
        return;
    }
    
    bIsRunning = false;
    std::cout << Name << " stopped" << "\n";
}

bool Action::IsRunning() const
{
    return bIsRunning;
}
