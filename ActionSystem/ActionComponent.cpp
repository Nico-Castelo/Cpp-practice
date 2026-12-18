#include "ActionComponent.h"
#include "Action.h"

void ActionComponent::AddAction(const std::string& Name)
{
    Actions.emplace(Name, Action(Name));
}

bool ActionComponent::StartActionByName(const std::string& Name)
{
    auto It = Actions.find(Name);
    
    if (It == Actions.end())
    {
        return false;
    }
    
    return It->second.TryStart();
}

void ActionComponent::StopActionByName(const std::string& Name)
{
    auto It = Actions.find(Name);
    
    if (It == Actions.end())
    {
        return;
    }
    
    It->second.Stop();
}

const Action* ActionComponent::GetAction(const std::string& Name) const
{
    auto It = Actions.find(Name);
    return It != Actions.end() ? &It->second : nullptr;
}
