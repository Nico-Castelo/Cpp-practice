#pragma once

struct FBladePosture
{
    
    FBladePosture();
    
    float PostureMax = 100.0f;
    
    float RecoveryDelay = 3.0f;
        
    float RecoveryRate = 1.0f;
    
    bool ApplyDamage(float Amount);
    
    void Tick(float DeltaTime);
    
    void ResetBreak();
    
    bool IsBroken() const;
    
    float GetPosture() const { return Posture; }

private:
    
    float Posture = 0.0f;
    
    bool bIsBroken = false;
    
    float TimeSinceLastHit = 0.0f;
    
};
