#include "SprintComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

USprintComponent::USprintComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void USprintComponent::BeginPlay()
{
	Super::BeginPlay();

	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		InitialSpeed = OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed;
	}
}

void USprintComponent::StartSprint()
{
	bIsSprinting = true;
	CurrentSprintTime = 0.0f;

	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		InitialSpeed = OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed;
	}
}

void USprintComponent::StopSprint()
{
	bIsSprinting = false;

	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed = InitialSpeed;
	}
}

void USprintComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsSprinting)
	{
		UpdateSprint(DeltaTime);
	}
}

void USprintComponent::UpdateSprint(float DeltaTime)
{
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		float Ratio = FMath::Clamp(CurrentSprintTime / AccelerationDuration, 0.f, 1.f);
		float TargetSpeed = FMath::Lerp(InitialSpeed, MaxSprintSpeed, Ratio);

		OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed = TargetSpeed;

		CurrentSprintTime += DeltaTime;


		if (Ratio >= 1.0f)
		{
		}
	}
}

void USprintComponent::AddSprintBoost(float BoostAmount, float Duration)
{
	if (!GetOwner()) return;

	MaxSprintSpeed += BoostAmount;

	FSprintBoost NewBoost;
	NewBoost.Amount = BoostAmount;

	FTimerHandle TimerHandle;
	NewBoost.TimerHandle = TimerHandle;

	ActiveBoosts.Add(NewBoost);

	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle,
		FTimerDelegate::CreateLambda([this, TimerHandle]()
		{
			for (int32 i = 0; i < ActiveBoosts.Num(); ++i)
			{
				if (ActiveBoosts[i].TimerHandle == TimerHandle)
				{
					MaxSprintSpeed -= ActiveBoosts[i].Amount;
					ActiveBoosts.RemoveAt(i);
					break;
				}
			}
		}),
		Duration,
		false
	);
}