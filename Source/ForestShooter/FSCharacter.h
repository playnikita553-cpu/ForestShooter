// Copyright ForestShooter. Licensed under MIT.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FSCharacter.generated.h"

class UCameraComponent;
class UStaticMeshComponent;
class USceneComponent;
class UFSHealthComponent;
class UInputAction;
class UInputMappingContext;
class AFSPistol;
struct FInputActionValue;

/**
 * First-person character without arms or legs - the player is effectively a
 * floating camera with a single disembodied right hand holding a pistol.
 *
 * The character's skeletal mesh is hidden; a small "hand" static mesh is
 * attached to the camera so the pistol visually rests on one hand.
 */
UCLASS()
class FORESTSHOOTER_API AFSCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AFSCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FPS")
	TObjectPtr<UStaticMeshComponent> RightHandMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FPS")
	TObjectPtr<USceneComponent> PistolAttachPoint;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	TObjectPtr<UFSHealthComponent> HealthComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TSubclassOf<AFSPistol> PistolClass;

	UPROPERTY(BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<AFSPistol> EquippedPistol;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ShootAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ReloadAction;

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
	virtual void BeginPlay() override;

	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleShoot(const FInputActionValue& Value);
	void HandleReload(const FInputActionValue& Value);

	UFUNCTION()
	void HandleDied();
};
