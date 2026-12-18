#pragma once

// Estado (que recuerdo entre llamadas, y su valor inicial):
//  
//
// Reglas (una linea por funcion):
//
//

struct FAbilityCooldown
{
	float Duration = 2.0f;

	void Start();
	void Tick(float DeltaTime);
	bool IsReady() const;

	// Para la barra de la UI: 1 recien empezado, 0 listo.
	float GetRemainingRatio() const;
	
private:
	
	float RemainingTime = 0.0f;
};
