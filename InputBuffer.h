#pragma once

enum class EBladeAction
{
	None,
	Attack,
	Dodge
};

// Guarda un input unos instantes para ejecutarlo en cuanto se pueda.
struct FInputBuffer
{
	float BufferWindow = 0.2f; // Segundos que dura guardado un input.

	// Guarda el input. Si ya habia uno, lo sustituye.
	void Buffer(EBladeAction Action);

	void Tick(float DeltaTime);

	// Devuelve el input guardado y lo borra. None si no hay o ha caducado.
	EBladeAction Consume();

private:
	// Estado (2 datos, con su valor inicial):

	float TimeSinceLastInput = 0.0f;
	
	EBladeAction BufferedAction = EBladeAction::None;
};
