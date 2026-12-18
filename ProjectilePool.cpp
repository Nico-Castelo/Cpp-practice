#include "ProjectilePool.h"

#include <algorithm>

ProjectilePool::ProjectilePool(int Size)
{
	Projectiles.resize(Size);
}

FProjectile* ProjectilePool::Acquire()
{
	for (FProjectile& Projectile : Projectiles)
	{
		if (!Projectile.bIsActive)
		{
			Projectile.bIsActive = true;
			return &Projectile;
		}
	}
	
	return nullptr;
}

void ProjectilePool::Release(FProjectile* Projectile)
{
	if (Projectile == nullptr)
	{
		return;
	}
	
	Projectile->bIsActive = false;
}

int ProjectilePool::GetActiveCount() const
{
	return static_cast<int>(std::count_if(Projectiles.begin(), Projectiles.end(),
	[](const FProjectile& P)
	{
		return P.bIsActive;
	}));
}
