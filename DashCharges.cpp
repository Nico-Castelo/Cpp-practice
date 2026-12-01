#include "DashCharges.h"

DashCharges::DashCharges(int InMaxCharges, float InFullRefillDelay)
    : MaxCharges(InMaxCharges)
    , Charges(InMaxCharges)
    , FullRefillDelay(InFullRefillDelay)
{
}

bool DashCharges::TryUse(float CurrentTime)
{
    RefillIfReady(CurrentTime);
    
    if (Charges <= 0) return false;
    
    --Charges;
    LastUseTime = CurrentTime;
    return true;
}

int DashCharges::GetCharges(float CurrentTime) const
{
    if (IsRefillReady(CurrentTime))
    {
        return MaxCharges;
    }
    
    return Charges;
}

bool DashCharges::IsRefillReady(float CurrentTime) const
{
    return CurrentTime >= LastUseTime + FullRefillDelay;
}

void DashCharges::Refill()
{
    Charges = MaxCharges;
}

void DashCharges::RefillIfReady(float CurrentTime)
{
    if (IsRefillReady(CurrentTime))
    {
        Refill();
    }
}

