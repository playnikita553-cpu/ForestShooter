// Copyright ForestShooter. Licensed under MIT.

#include "FSHUD.h"

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "FSCharacter.h"
#include "FSHealthComponent.h"
#include "FSPistol.h"
#include "Kismet/GameplayStatics.h"

void AFSHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas)
	{
		return;
	}

	const float CenterX = Canvas->SizeX * 0.5f;
	const float CenterY = Canvas->SizeY * 0.5f;
	const FLinearColor CrossColor(1.f, 1.f, 1.f, 0.85f);
	const float Size = 8.f;
	DrawLine(CenterX - Size, CenterY, CenterX + Size, CenterY, CrossColor, 1.5f);
	DrawLine(CenterX, CenterY - Size, CenterX, CenterY + Size, CrossColor, 1.5f);

	APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	AFSCharacter* Player = Cast<AFSCharacter>(Pawn);
	if (!Player)
	{
		return;
	}

	FString AmmoText = TEXT("--/--");
	if (AFSPistol* Pistol = Player->EquippedPistol)
	{
		AmmoText = FString::Printf(TEXT("%d / %d"), Pistol->AmmoInMag, Pistol->ReserveAmmo);
	}

	FString HealthText = TEXT("HP: --");
	if (UFSHealthComponent* Health = Player->HealthComponent)
	{
		HealthText = FString::Printf(TEXT("HP: %d / %d"),
			FMath::RoundToInt(Health->CurrentHealth),
			FMath::RoundToInt(Health->MaxHealth));
	}

	UFont* Font = GEngine ? GEngine->GetLargeFont() : nullptr;
	if (!Font)
	{
		return;
	}

	DrawText(HealthText, FLinearColor(1.f, 0.3f, 0.3f), 40.f, Canvas->SizeY - 60.f, Font, 1.4f);
	DrawText(AmmoText, FLinearColor(1.f, 1.f, 0.2f),
		Canvas->SizeX - 180.f, Canvas->SizeY - 60.f, Font, 1.6f);
}
