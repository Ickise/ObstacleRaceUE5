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

	for (int32 i = 0; i < MaxCharges; ++i)
	{
		Charges.Add(FDashCharge());
	}
}

bool UDashComponent::CanDash() const
{
	if (!OwnerCharacter) return false;

	const float TimeSinceLastDash = GetWorld()->TimeSeconds - LastDashTime;

	bool HasAvailableCharge = false;
	for (const FDashCharge& Charge : Charges)
	{
		if (!Charge.bUsed)
		{
			HasAvailableCharge = true;
			break;
		}
	}

	return HasAvailableCharge && TimeSinceLastDash >= MinTimeBetweenDashes;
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

	for (int32 i = 0; i < Charges.Num(); ++i)
	{
		if (!Charges[i].bUsed)
		{
			PerformDash(Direction);
			Charges[i].bUsed = true;
			LastDashTime = GetWorld()->TimeSeconds;

			GetWorld()->GetTimerManager().SetTimer(
				Charges[i].CooldownTimer,
				FTimerDelegate::CreateUObject(this, &UDashComponent::RechargeCharge, i),
				DashCooldown,
				false
			);

			break;
		}
	}
}

void UDashComponent::PerformDash(const FVector& Direction)
{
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
	int32 ActiveCharges = 0;

	for (const FDashCharge& Charge : Charges)
	{
		if (!Charge.bUsed)
		{
			ActiveCharges++;
		}
	}

	if (ActiveCharges >= MaxCharges)
	{
		UE_LOG(LogTemp, Log, TEXT("Dash is already full"));
		return;
	}

	for (FDashCharge& Charge : Charges)
	{
		if (Charge.bUsed)
		{
			Charge.bUsed = false;
			UE_LOG(LogTemp, Log, TEXT("Dash charge restored"));
			break;
		}
	}
}