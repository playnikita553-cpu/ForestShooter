// Copyright ForestShooter. Licensed under MIT.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FSZombie.generated.h"

class UFSHealthComponent;
class USphereComponent;

/**
 * Zombie enemy that walks toward the player and punches them in melee range.
 * Movement/perception is driven by AFSZombieAIController.
 */
UCLASS()
class FORESTSHOOTER_API AFSZombie : public ACharacter
{
	GENERATED_BODY()

public:
	AFSZombie();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Zombie")
	TObjectPtr<UFSHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Zombie")
	TObjectPtr<USphereComponent> MeleeRangeSphere;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Zombie|Combat")
	float MeleeDamage = 15.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Zombie|Combat")
	float MeleeInterval = 1.2f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Zombie|Combat")
	float WalkSpeed = 220.f;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION()
	void HandleDied();

	float LastAttackTime = -1000.f;
	bool bPlayerInRange = false;

	UFUNCTION()
	void OnMeleeBegin(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void OnMeleeEnd(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);
};
