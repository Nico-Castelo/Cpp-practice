#pragma once
#include <string>

class Action
{
public:
    
    explicit Action(std::string InName);
    
    bool TryStart();
    
    void Stop();
    
    bool IsRunning() const;
    
private:
    
    std::string Name;
    
    bool bIsRunning = false;
};
