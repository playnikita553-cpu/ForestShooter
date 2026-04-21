// Copyright ForestShooter. Licensed under MIT.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FSPlayerController.generated.h"

UCLASS()
class FORESTSHOOTER_API AFSPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AFSPlayerController();

protected:
	virtual void BeginPlay() override;
};
