// Copyright ForestShooter. Licensed under MIT.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "FSHUD.generated.h"

/**
 * Minimal Canvas HUD: crosshair, ammo / reserve, and player HP.
 */
UCLASS()
class FORESTSHOOTER_API AFSHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};
