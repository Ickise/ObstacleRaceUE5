// Fill out your copyright notice in the Description page of Project Settings.


#include "DashComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

UDashComponent::UDashComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UDashComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<ACharacter>(GetOwner());
}

bool UDashComponent::CanDash() const
{
	return CurrentCharges > 0 && !bIsDashing;
}

int32 UDashComponent::GetCurrentCharges() const
{
	return CurrentCharges;
}

void UDashComponent::TryDash(const FVector& Direction)
{
	if (!CanDash() || Direction.IsNearlyZero() || Direction.Y < 0) return;

	PerformDash(Direction);
}

void UDashComponent::PerformDash(const FVector& Direction)
{
	if (!OwnerCharacter) return;

	bIsDashing = true;
	CurrentCharges--;

	FVector DashVector = Direction.GetSafeNormal() * DashStrength;
	OwnerCharacter->LaunchCharacter(DashVector, true, true);

	GetWorld()->GetTimerManager().SetTimer(DashCooldownHandle, this, &UDashComponent::RechargeDash, DashCooldown, false);

	FTimerHandle EndDashHandle;
	GetWorld()->GetTimerManager().SetTimer(EndDashHandle, [this]()
	{
		bIsDashing = false;
	}, DashDuration, false);
}

void UDashComponent::RechargeDash()
{
	if (CurrentCharges < MaxCharges)
	{
		CurrentCharges++;
		if (CurrentCharges < MaxCharges)
		{
			GetWorld()->GetTimerManager().SetTimer(DashCooldownHandle, this, &UDashComponent::RechargeDash, DashCooldown, false);
		}
	}
}

void UDashComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

