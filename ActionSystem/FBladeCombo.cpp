#include "FBladeCombo.h"

#include <algorithm>

void FBladeCombo::Tick(float DeltaTime)
{
    TimeSinceLastAttack += DeltaTime;
    
    CooldownRemaining = std::max(CooldownRemaining - DeltaTime, 0.0f);
    
    if (ComboStep >= MaxCombo && CooldownRemaining <= 0.0f)
    {
        ComboStep = 0;
    }
    
    if (TimeSinceLastAttack >= ComboResetDelay)
    {
        ComboStep = 0;
    }
}

bool FBladeCombo::TryAttack()
{
    if (IsOnCooldown())
    {
        return false;
    }
    
    TimeSinceLastAttack = 0.0f;
    
    ++ComboStep;
    
    if (GetComboStep() >= MaxCombo)
    {
        CooldownRemaining = ComboCooldown;
    }
    
    return true;
}

bool FBladeCombo::IsOnCooldown() const
{
    return CooldownRemaining > 0.0f;
}
