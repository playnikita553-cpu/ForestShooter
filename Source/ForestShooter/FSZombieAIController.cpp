// Copyright ForestShooter. Licensed under MIT.

#include "FSZombieAIController.h"

#include "FSCharacter.h"
#include "Kismet/GameplayStatics.h"

AFSZombieAIController::AFSZombieAIController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFSZombieAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	TimeSinceRepath = RepathInterval;
}

void AFSZombieAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TimeSinceRepath += DeltaTime;
	if (TimeSinceRepath < RepathInterval)
	{
		return;
	}
	TimeSinceRepath = 0.f;

	APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Player)
	{
		return;
	}

	MoveToActor(Player, /*AcceptanceRadius=*/ 70.f, /*bStopOnOverlap=*/ true,
		/*bUsePathfinding=*/ true, /*bProjectDestinationToNavigation=*/ true);
}
