// Copyright ForestShooter. Licensed under MIT.

#include "FSPlayerController.h"

AFSPlayerController::AFSPlayerController()
{
	bShowMouseCursor = false;
	DefaultMouseCursor = EMouseCursor::Default;
}

void AFSPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeGameOnly InputMode;
	InputMode.SetConsumeCaptureMouseDown(true);
	SetInputMode(InputMode);
	SetShowMouseCursor(false);
}
