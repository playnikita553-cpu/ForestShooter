// Copyright ForestShooter. Licensed under MIT.

#include "FSGameMode.h"

#include "FSCharacter.h"
#include "FSHUD.h"
#include "FSPlayerController.h"

AFSGameMode::AFSGameMode()
{
	DefaultPawnClass = AFSCharacter::StaticClass();
	PlayerControllerClass = AFSPlayerController::StaticClass();
	HUDClass = AFSHUD::StaticClass();
}
