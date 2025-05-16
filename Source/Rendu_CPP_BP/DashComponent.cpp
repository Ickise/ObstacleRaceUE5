#include "DashComponent.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"

UDashComponent::UDashComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UDashComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<ACharacter>(GetOwner());

	// Initialise les charges selon la valeur de départ
	for (int32 i = 0; i < MaxCharges; ++i)
	{
		Charges.Add(FDashCharge());
	}
}

bool UDashComponent::CanDash() const
{
	if (!OwnerCharacter) return false;

	const float TimeSinceLastDash = GetWorld()->TimeSeconds - LastDashTime;

	// Vérifie si au moins une charge est disponible
	for (const FDashCharge& Charge : Charges)
	{
		if (!Charge.bUsed && TimeSinceLastDash >= MinTimeBetweenDashes)
			return true;
	}

	return false;
}

int32 UDashComponent::GetCurrentCharges() const
{
	int32 Count = 0;
	for (const FDashCharge& Charge : Charges)
	{
		if (!Charge.bUsed)
		{
			++Count;
		}
	}
	return Count;
}

void UDashComponent::TryDash(const FVector& Direction)
{
	if (!CanDash() || !OwnerCharacter) return;

	int32 ChargeToRemoveIndex = -1;

	// Trouve la première charge disponible
	for (int32 i = 0; i < Charges.Num(); ++i)
	{
		if (!Charges[i].bUsed)
		{
			PerformDash(Direction);
			Charges[i].bUsed = true;
			LastDashTime = GetWorld()->TimeSeconds;

			// Si c'était la 3e charge temporaire, on désactive la surcharge
			if (bDashOverchargeActive && Charges.Num() == 3 && i == 2)
			{
				bDashOverchargeActive = false;
				MaxCharges = 2;
				ChargeToRemoveIndex = 2;

				UE_LOG(LogTemp, Log, TEXT("Back to 2 charges"));
			}

			// Démarre le timer de recharge de cette charge
			GetWorld()->GetTimerManager().SetTimer(
				Charges[i].CooldownTimer,
				FTimerDelegate::CreateUObject(this, &UDashComponent::RechargeCharge, i),
				DashCooldown,
				false
			);

			break;
		}
	}

	// Nettoie la charge temporaire si elle vient d'être utilisée
	if (ChargeToRemoveIndex != -1)
	{
		GetWorld()->GetTimerManager().ClearTimer(Charges[ChargeToRemoveIndex].CooldownTimer);
		Charges.RemoveAt(ChargeToRemoveIndex);
	}
}

void UDashComponent::PerformDash(const FVector& Direction)
{
	// Applique la vélocité de dash
	FVector DashVector = Direction.GetSafeNormal() * DashStrength;
	OwnerCharacter->LaunchCharacter(DashVector, true, true);
}

void UDashComponent::RechargeCharge(int32 Index)
{
	if (Charges.IsValidIndex(Index))
	{
		Charges[Index].bUsed = false;
		UE_LOG(LogTemp, Log, TEXT("Dash %d recharged."), Index + 1);
	}
}

void UDashComponent::AddDashCharge()
{
	// Recharge une charge si le joueur en a perdu une
	for (FDashCharge& Charge : Charges)
	{
		if (Charge.bUsed)
		{
			Charge.bUsed = false;
			UE_LOG(LogTemp, Log, TEXT("Dash charge restored"));
			return;
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Dash is already full"));
}

void UDashComponent::ActivateDashOvercharge()
{
	// Ne pas empiler les bonus
	if (bDashOverchargeActive) return;

	bDashOverchargeActive = true;
	MaxCharges = 3;

	Charges.Add(FDashCharge());

	UE_LOG(LogTemp, Log, TEXT("Dash overcharge activated"));
}

void UDashComponent::DeactivateDashOvercharge()
{
	bDashOverchargeActive = false;

	if (Charges.Num() > 2)
	{
		// Supprime la surcharge proprement
		GetWorld()->GetTimerManager().ClearTimer(Charges[2].CooldownTimer);
		Charges.RemoveAt(2);
	}

	MaxCharges = 2;

	UE_LOG(LogTemp, Log, TEXT("Back to 2 dash charges"));
}
