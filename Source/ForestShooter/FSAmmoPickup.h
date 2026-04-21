// Copyright ForestShooter. Licensed under MIT.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FSAmmoPickup.generated.h"

class UStaticMeshComponent;
class USphereComponent;
class USoundBase;

/**
 * Auto-pickup: as soon as the player overlaps this actor (i.e. steps on it),
 * it adds ammo to the player's pistol reserve and destroys itself.
 */
UCLASS()
class FORESTSHOOTER_API AFSAmmoPickup : public AActor
{
	GENERATED_BODY()

public:
	AFSAmmoPickup();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup|Components")
	TObjectPtr<USphereComponent> OverlapSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup|Components")
	TObjectPtr<UStaticMeshComponent> VisualMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	int32 AmmoAmount = 12;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup|FX")
	TObjectPtr<USoundBase> PickupSound;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	float SpinDegreesPerSecond = 90.f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);
};
