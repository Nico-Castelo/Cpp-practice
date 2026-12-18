#include "FBladePosture.h"

#include <algorithm>

FBladePosture::FBladePosture()
{
}

bool FBladePosture::ApplyDamage(float Amount)
{
    if (IsBroken())
    {
        return false;
    }
    
    Posture = std::min(Posture + Amount, PostureMax);
    
    TimeSinceLastHit = 0.0f;
    
    if (Posture >= PostureMax)
    {
        bIsBroken = true;
        return true;
    }
    
    return false;
}

void FBladePosture::Tick(float DeltaTime)
{
    if (IsBroken())
    {
        return;
    }
    
    TimeSinceLastHit += DeltaTime;
    
    if (TimeSinceLastHit >= RecoveryDelay)
    {
        Posture = std::max(Posture - (RecoveryRate * DeltaTime), 0.0f);
    }
}

void FBladePosture::ResetBreak()
{
    bIsBroken = false;
    
    TimeSinceLastHit = 0.0f;
    
    Posture = 0.0f;
}

bool FBladePosture::IsBroken() const
{
    return bIsBroken;
}
