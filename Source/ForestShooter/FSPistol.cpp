// Copyright ForestShooter. Licensed under MIT.

#include "FSPistol.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/DamageEvents.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

AFSPistol::AFSPistol()
{
	PrimaryActorTick.bCanEverTick = false;

	PistolMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PistolMesh"));
	SetRootComponent(PistolMesh);
	PistolMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PistolMesh->SetCastShadow(false);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMeshFinder.Succeeded())
	{
		PistolMesh->SetStaticMesh(CubeMeshFinder.Object);
		PistolMesh->SetRelativeScale3D(FVector(0.2f, 0.08f, 0.12f));
	}

	Muzzle = CreateDefaultSubobject<USceneComponent>(TEXT("Muzzle"));
	Muzzle->SetupAttachment(PistolMesh);
	Muzzle->SetRelativeLocation(FVector(30.f, 0.f, 0.f));
}

void AFSPistol::BeginPlay()
{
	Super::BeginPlay();
	AmmoInMag = FMath::Min(AmmoInMag, MagazineSize);
	BroadcastAmmo();
}

bool AFSPistol::Shoot()
{
	const UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	const float Now = World->GetTimeSeconds();
	if (Now - LastFireTime < FireInterval)
	{
		return false;
	}

	if (AmmoInMag <= 0)
	{
		return false;
	}

	LastFireTime = Now;
	--AmmoInMag;

	FVector TraceStart = Muzzle ? Muzzle->GetComponentLocation() : GetActorLocation();
	FVector TraceDir = Muzzle ? Muzzle->GetForwardVector() : GetActorForwardVector();

	if (AActor* OwnerActor = GetOwner())
	{
		FVector ViewLoc;
		FRotator ViewRot;
		OwnerActor->GetActorEyesViewPoint(ViewLoc, ViewRot);
		TraceStart = ViewLoc;
		TraceDir = ViewRot.Vector();
	}

	const FVector TraceEnd = TraceStart + TraceDir * TraceRange;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(PistolTrace), true, this);
	if (AActor* OwnerActor = GetOwner())
	{
		Params.AddIgnoredActor(OwnerActor);
	}

	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, Params);

#if !UE_BUILD_SHIPPING
	DrawDebugLine(GetWorld(), TraceStart, bHit ? Hit.ImpactPoint : TraceEnd, FColor::Yellow, false, 0.2f, 0, 1.f);
#endif

	if (bHit && Hit.GetActor())
	{
		FPointDamageEvent DmgEvent(Damage, Hit, TraceDir, nullptr);
		Hit.GetActor()->TakeDamage(Damage, DmgEvent, GetInstigatorController(), this);

		if (ImpactEffect)
		{
			UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ImpactEffect, Hit.ImpactPoint, Hit.ImpactNormal.Rotation());
		}
	}

	if (MuzzleFlash && Muzzle)
	{
		UGameplayStatics::SpawnEmitterAttached(MuzzleFlash, Muzzle, NAME_None);
	}
	if (FireSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
	}

	BroadcastAmmo();
	return true;
}

void AFSPistol::Reload()
{
	if (AmmoInMag >= MagazineSize || ReserveAmmo <= 0)
	{
		return;
	}

	const int32 Needed = MagazineSize - AmmoInMag;
	const int32 ToMove = FMath::Min(Needed, ReserveAmmo);
	AmmoInMag += ToMove;
	ReserveAmmo -= ToMove;
	BroadcastAmmo();
}

int32 AFSPistol::AddReserveAmmo(int32 Amount)
{
	if (Amount <= 0)
	{
		return 0;
	}
	const int32 Before = ReserveAmmo;
	ReserveAmmo = FMath::Min(MaxReserveAmmo, ReserveAmmo + Amount);
	const int32 Added = ReserveAmmo - Before;
	if (Added > 0)
	{
		BroadcastAmmo();
	}
	return Added;
}

void AFSPistol::BroadcastAmmo()
{
	OnAmmoChanged.Broadcast(AmmoInMag, ReserveAmmo);
}
