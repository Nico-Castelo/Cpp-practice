#include "InputBuffer.h"

void FInputBuffer::Buffer(EBladeAction Action)
{
	TimeSinceLastInput = 0.0f;
	BufferedAction = Action;
}

void FInputBuffer::Tick(float DeltaTime)
{
	TimeSinceLastInput += DeltaTime;
	
	if (TimeSinceLastInput >= BufferWindow)
	{
		BufferedAction = EBladeAction::None;
	}
}

EBladeAction FInputBuffer::Consume()
{
	const EBladeAction Action = BufferedAction;
	BufferedAction = EBladeAction::None;
	
	return Action;
}
