// Copyright ForestShooter. Licensed under MIT.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "FSZombieAIController.generated.h"

/**
 * Simple AI controller: every tick, chase the nearest player pawn using
 * NavMesh pathing. No behavior tree required.
 */
UCLASS()
class FORESTSHOOTER_API AFSZombieAIController : public AAIController
{
	GENERATED_BODY()

public:
	AFSZombieAIController();

	UPROPERTY(EditAnywhere, Category = "AI")
	float RepathInterval = 0.5f;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaTime) override;

	float TimeSinceRepath = 0.f;
};
