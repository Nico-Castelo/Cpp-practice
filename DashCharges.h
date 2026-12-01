#pragma once

class DashCharges
{
public:
    
    // Constructor with Max Number of charges we can have
    // MaxCharges is set when it is created and charges are set based on max charges
    explicit DashCharges(int InMaxCharges, float InSecondsPerCharge);
    
    // If there are enough charges we use one and return true if not do anything and return false
    bool TryUse(float CurrentTime);
    
    // GetCharges return Charges
    int GetCharges(float CurrentTime) const;
    
    bool IsNextChargeReady(float CurrentTime) const;
    
    // Refill sets charges to maxCharges
    void Refill();

private:
    
    void UpdateCharges(float CurrentTime);
    
    // Max Charges
    int MaxCharges;
    
    // Number of charges we have 
    int Charges;
    
    float RechargeStartTime = 0.0f;
    
    float SecondsPerCharge;
};
