// Copyright ForestShooter. Licensed under MIT.

#include "FSAmmoPickup.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "FSCharacter.h"
#include "FSPistol.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

AFSAmmoPickup::AFSAmmoPickup()
{
	PrimaryActorTick.bCanEverTick = true;

	OverlapSphere = CreateDefaultSubobject<USphereComponent>(TEXT("OverlapSphere"));
	SetRootComponent(OverlapSphere);
	OverlapSphere->InitSphereRadius(60.f);
	OverlapSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	OverlapSphere->SetGenerateOverlapEvents(true);

	VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
	VisualMesh->SetupAttachment(OverlapSphere);
	VisualMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	VisualMesh->SetRelativeScale3D(FVector(0.25f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> BoxMeshFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (BoxMeshFinder.Succeeded())
	{
		VisualMesh->SetStaticMesh(BoxMeshFinder.Object);
	}
}

void AFSAmmoPickup::BeginPlay()
{
	Super::BeginPlay();
	OverlapSphere->OnComponentBeginOverlap.AddDynamic(this, &AFSAmmoPickup::OnOverlap);
}

void AFSAmmoPickup::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (VisualMesh)
	{
		VisualMesh->AddLocalRotation(FRotator(0.f, SpinDegreesPerSecond * DeltaSeconds, 0.f));
	}
}

void AFSAmmoPickup::OnOverlap(UPrimitiveComponent* /*OverlappedComponent*/,
	AActor* OtherActor,
	UPrimitiveComponent* /*OtherComp*/,
	int32 /*OtherBodyIndex*/,
	bool /*bFromSweep*/,
	const FHitResult& /*SweepResult*/)
{
	AFSCharacter* Player = Cast<AFSCharacter>(OtherActor);
	if (!Player || !Player->EquippedPistol)
	{
		return;
	}

	const int32 Added = Player->EquippedPistol->AddReserveAmmo(AmmoAmount);
	if (Added <= 0)
	{
		return;
	}

	if (PickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
	}

	Destroy();
}
