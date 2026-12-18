#pragma once

#include <vector>

struct FProjectile
{
	float X = 0.0f;
	float Y = 0.0f;
	bool bIsActive = false;
};

// Crea todos los proyectiles al principio y los reutiliza, en vez de crear y destruir uno por disparo.
class ProjectilePool
{
public:
	// Crea Size proyectiles, todos libres.
	explicit ProjectilePool(int Size);

	// Devuelve uno libre y lo marca activo. nullptr si estan todos en uso.
	FProjectile* Acquire();

	// Lo marca libre. Si es nullptr, no hace nada.
	void Release(FProjectile* Projectile);

	// Cuantos hay en uso.
	int GetActiveCount() const;

private:
	// Estado:

	std::vector<FProjectile> Projectiles;
	
};
