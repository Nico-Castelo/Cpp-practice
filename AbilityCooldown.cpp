#include "AbilityCooldown.h"

#include <algorithm>

void FAbilityCooldown::Start()
{
	RemainingTime = Duration;
}

void FAbilityCooldown::Tick(float DeltaTime)
{
	RemainingTime = std::max(RemainingTime - DeltaTime, 0.0f);
}

bool FAbilityCooldown::IsReady() const
{
	return RemainingTime <= 0.0f;
}

float FAbilityCooldown::GetRemainingRatio() const
{
	if (Duration <= 0.0f)
	{
		return 0.0f;
	}
	
	return RemainingTime / Duration;
}
