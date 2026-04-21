// Copyright ForestShooter. Licensed under MIT.

#include "FSCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "FSHealthComponent.h"
#include "FSPistol.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "UObject/ConstructorHelpers.h"

AFSCharacter::AFSCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 88.f);

	// Character has no arms or legs: hide the skeletal mesh entirely.
	if (USkeletalMeshComponent* MeshComp = GetMesh())
	{
		MeshComp->SetVisibility(false, true);
		MeshComp->SetHiddenInGame(true);
		MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->JumpZVelocity = 520.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	// Visible right hand attached to the camera so it moves with view.
	RightHandMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightHandMesh"));
	RightHandMesh->SetupAttachment(FirstPersonCamera);
	RightHandMesh->SetRelativeLocation(FVector(30.f, 18.f, -14.f));
	RightHandMesh->SetRelativeScale3D(FVector(0.10f, 0.08f, 0.08f));
	RightHandMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RightHandMesh->SetCastShadow(false);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> HandMeshFinder(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (HandMeshFinder.Succeeded())
	{
		RightHandMesh->SetStaticMesh(HandMeshFinder.Object);
	}

	PistolAttachPoint = CreateDefaultSubobject<USceneComponent>(TEXT("PistolAttachPoint"));
	PistolAttachPoint->SetupAttachment(RightHandMesh);
	PistolAttachPoint->SetRelativeLocation(FVector(6.f, 0.f, 4.f));

	HealthComponent = CreateDefaultSubobject<UFSHealthComponent>(TEXT("HealthComponent"));

	PistolClass = AFSPistol::StaticClass();
}

void AFSCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	if (PistolClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		EquippedPistol = GetWorld()->SpawnActor<AFSPistol>(PistolClass, FTransform::Identity, SpawnParams);
		if (EquippedPistol && PistolAttachPoint)
		{
			EquippedPistol->AttachToComponent(
				PistolAttachPoint,
				FAttachmentTransformRules::SnapToTargetNotIncludingScale);
		}
	}

	if (HealthComponent)
	{
		HealthComponent->OnDied.AddDynamic(this, &AFSCharacter::HandleDied);
	}
}

void AFSCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFSCharacter::HandleMove);
		}
		if (LookAction)
		{
			EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFSCharacter::HandleLook);
		}
		if (JumpAction)
		{
			EIC->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
			EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		}
		if (ShootAction)
		{
			EIC->BindAction(ShootAction, ETriggerEvent::Started, this, &AFSCharacter::HandleShoot);
		}
		if (ReloadAction)
		{
			EIC->BindAction(ReloadAction, ETriggerEvent::Started, this, &AFSCharacter::HandleReload);
		}
	}
}

void AFSCharacter::HandleMove(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (!Controller)
	{
		return;
	}

	const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, Axis.Y);
	AddMovementInput(Right, Axis.X);
}

void AFSCharacter::HandleLook(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(-Axis.Y);
}

void AFSCharacter::HandleShoot(const FInputActionValue& /*Value*/)
{
	if (EquippedPistol)
	{
		EquippedPistol->Shoot();
	}
}

void AFSCharacter::HandleReload(const FInputActionValue& /*Value*/)
{
	if (EquippedPistol)
	{
		EquippedPistol->Reload();
	}
}

void AFSCharacter::HandleDied()
{
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		DisableInput(PC);
	}
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->DisableMovement();
	}
}
