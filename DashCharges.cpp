#include "DashCharges.h"

#include <algorithm>

DashCharges::DashCharges(int InMaxCharges, float InSecondsPerCharge)
    : MaxCharges(InMaxCharges)
    , Charges(InMaxCharges)
    , SecondsPerCharge(InSecondsPerCharge)
{
}

bool DashCharges::TryUse(float CurrentTime)
{
    UpdateCharges(CurrentTime);
    
    if (Charges <= 0) return false;
    
    if (Charges >= MaxCharges)
    {
        RechargeStartTime = CurrentTime;
    }
    
    --Charges;
    
    return true;
}

int DashCharges::GetCharges(float CurrentTime) const
{
    const float TimeRecharging = CurrentTime - RechargeStartTime;               // 3.5 - 1 = 2.5
    const int ChargesBack = static_cast<int>(TimeRecharging / SecondsPerCharge); // 2.5 / 2 = 1.25 → 1
    return std::min(Charges + ChargesBack, MaxCharges);                          // min(0 + 1, 2) = 1
}

bool DashCharges::IsNextChargeReady(float CurrentTime) const
{
    return CurrentTime >= RechargeStartTime + SecondsPerCharge;
}

void DashCharges::Refill()
{
    Charges = MaxCharges;
}

void DashCharges::UpdateCharges(float CurrentTime)
{
    while (IsNextChargeReady(CurrentTime) && Charges < MaxCharges)
    {
        Charges += 1;
        RechargeStartTime += SecondsPerCharge;
    }
}

