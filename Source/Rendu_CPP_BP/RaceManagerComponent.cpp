#include "RaceManagerComponent.h"
#include "Blueprint/UserWidget.h"
#include "RaceHUDWidget.h"
#include "GameFramework/Character.h"

URaceManagerComponent::URaceManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void URaceManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (HUDWidgetClass)
	{
		RaceHUD = CreateWidget<URaceHUDWidget>(GetWorld(), HUDWidgetClass);
		if (RaceHUD)
		{
			RaceHUD->AddToViewport();
		}
	}
}

void URaceManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsRunning)
	{
		TimeElapsed += DeltaTime;

		if (RaceHUD)
		{
			ACharacter* Char = Cast<ACharacter>(GetOwner());
			if (Char)
			{
				const float Speed = Char->GetVelocity().Size();
				RaceHUD->UpdateSpeedDisplay(Speed);
			}
			
			RaceHUD->UpdateTimerDisplay(TimeElapsed);

			RaceHUD->UpdateMedalsDisplay(TimeElapsed, GoldTime, SilverTime, BronzeTime);
		}
	}
}

void URaceManagerComponent::StartTimer()
{
	bIsRunning = true;
}

void URaceManagerComponent::PauseTimer()
{
	bIsRunning = false;
}

void URaceManagerComponent::ResetTimer()
{
	TimeElapsed = 0.f;
}
