// Copyright ForestShooter. Licensed under MIT.

#include "FSZombie.h"

#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/DamageEvents.h"
#include "FSCharacter.h"
#include "FSHealthComponent.h"
#include "FSZombieAIController.h"
#include "GameFramework/CharacterMovementComponent.h"

AFSZombie::AFSZombie()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(40.f, 92.f);

	AIControllerClass = AFSZombieAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->bOrientRotationToMovement = true;
		Move->RotationRate = FRotator(0.f, 360.f, 0.f);
		Move->MaxWalkSpeed = WalkSpeed;
	}

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	HealthComponent = CreateDefaultSubobject<UFSHealthComponent>(TEXT("HealthComponent"));
	HealthComponent->MaxHealth = 60.f;

	MeleeRangeSphere = CreateDefaultSubobject<USphereComponent>(TEXT("MeleeRangeSphere"));
	MeleeRangeSphere->SetupAttachment(GetCapsuleComponent());
	MeleeRangeSphere->InitSphereRadius(90.f);
	MeleeRangeSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void AFSZombie::BeginPlay()
{
	Super::BeginPlay();
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->MaxWalkSpeed = WalkSpeed;
	}

	if (MeleeRangeSphere)
	{
		MeleeRangeSphere->OnComponentBeginOverlap.AddDynamic(this, &AFSZombie::OnMeleeBegin);
		MeleeRangeSphere->OnComponentEndOverlap.AddDynamic(this, &AFSZombie::OnMeleeEnd);
	}

	if (HealthComponent)
	{
		HealthComponent->OnDied.AddDynamic(this, &AFSZombie::HandleDied);
	}
}

void AFSZombie::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bPlayerInRange || !HealthComponent || HealthComponent->bIsDead)
	{
		return;
	}

	const UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const float Now = World->GetTimeSeconds();
	if (Now - LastAttackTime < MeleeInterval)
	{
		return;
	}

	TArray<AActor*> Overlapping;
	MeleeRangeSphere->GetOverlappingActors(Overlapping, AFSCharacter::StaticClass());
	for (AActor* Actor : Overlapping)
	{
		if (Actor && Actor != this)
		{
			FDamageEvent DmgEvent;
			Actor->TakeDamage(MeleeDamage, DmgEvent, GetController(), this);
			LastAttackTime = Now;
			break;
		}
	}
}

float AFSZombie::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (HealthComponent && Applied > 0.f)
	{
		HealthComponent->ApplyDamage(Applied, DamageCauser);
	}
	return Applied;
}

void AFSZombie::HandleDied()
{
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->DisableMovement();
	}
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	if (USkeletalMeshComponent* MeshComp = GetMesh())
	{
		MeshComp->SetSimulatePhysics(true);
		MeshComp->SetCollisionProfileName(TEXT("Ragdoll"));
	}
	SetLifeSpan(6.f);
}

void AFSZombie::OnMeleeBegin(UPrimitiveComponent* /*OverlappedComponent*/,
	AActor* OtherActor,
	UPrimitiveComponent* /*OtherComp*/,
	int32 /*OtherBodyIndex*/,
	bool /*bFromSweep*/,
	const FHitResult& /*SweepResult*/)
{
	if (OtherActor && OtherActor->IsA(AFSCharacter::StaticClass()))
	{
		bPlayerInRange = true;
	}
}

void AFSZombie::OnMeleeEnd(UPrimitiveComponent* /*OverlappedComponent*/,
	AActor* OtherActor,
	UPrimitiveComponent* /*OtherComp*/,
	int32 /*OtherBodyIndex*/)
{
	if (OtherActor && OtherActor->IsA(AFSCharacter::StaticClass()))
	{
		bPlayerInRange = false;
	}
}
