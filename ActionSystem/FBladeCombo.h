#pragma once

struct FBladeCombo
{
    int MaxCombo = 3;
    
    float ComboResetDelay = 5.0f;
    
    float ComboCooldown = 3.0f;
    
    void Tick(float DeltaTime);
    
    bool TryAttack();
    
    int GetComboStep() const { return ComboStep; }
    
    bool IsOnCooldown() const;

    
private:
    
    float TimeSinceLastAttack = 0.0f;
    
    float CooldownRemaining = 0.0f;
    
    int ComboStep = 0;
};
