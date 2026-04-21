// Copyright ForestShooter. Licensed under MIT.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FSPistol.generated.h"

class USkeletalMeshComponent;
class UStaticMeshComponent;
class USceneComponent;
class UArrowComponent;
class UParticleSystem;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAmmoChanged, int32, AmmoInMag, int32, ReserveAmmo);

/**
 * Single-handed pistol held in the player's right hand.
 * - Fires a line-trace on Shoot().
 * - Reload is instant (no animation) - triggered by Reload().
 * - Reserve ammo is stored on the weapon and refilled by AmmoPickups.
 */
UCLASS()
class FORESTSHOOTER_API AFSPistol : public AActor
{
	GENERATED_BODY()

public:
	AFSPistol();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pistol|Components")
	TObjectPtr<UStaticMeshComponent> PistolMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pistol|Components")
	TObjectPtr<USceneComponent> Muzzle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pistol|Ammo")
	int32 MagazineSize = 12;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pistol|Ammo")
	int32 MaxReserveAmmo = 120;

	UPROPERTY(BlueprintReadOnly, Category = "Pistol|Ammo")
	int32 AmmoInMag = 12;

	UPROPERTY(BlueprintReadOnly, Category = "Pistol|Ammo")
	int32 ReserveAmmo = 24;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pistol|Combat")
	float Damage = 25.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pistol|Combat")
	float TraceRange = 10000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pistol|Combat")
	float FireInterval = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pistol|FX")
	TObjectPtr<USoundBase> FireSound;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pistol|FX")
	TObjectPtr<UParticleSystem> MuzzleFlash;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pistol|FX")
	TObjectPtr<UParticleSystem> ImpactEffect;

	UPROPERTY(BlueprintAssignable, Category = "Pistol|Ammo")
	FOnAmmoChanged OnAmmoChanged;

	UFUNCTION(BlueprintCallable, Category = "Pistol")
	bool Shoot();

	UFUNCTION(BlueprintCallable, Category = "Pistol")
	void Reload();

	UFUNCTION(BlueprintCallable, Category = "Pistol|Ammo")
	int32 AddReserveAmmo(int32 Amount);

protected:
	virtual void BeginPlay() override;

	float LastFireTime = -1000.f;

	void BroadcastAmmo();
};
