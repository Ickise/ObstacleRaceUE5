#include "RaceManagerComponent.h"
#include "Blueprint/UserWidget.h"
#include "RaceHUDWidget.h"
#include "GameFramework/Character.h"

URaceManagerComponent::URaceManagerComponent()
{
	// Active le Tick du composant pour qu’il se mette à jour chaque frame
	PrimaryComponentTick.bCanEverTick = true;
}

void URaceManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	// Création et affichage du widget HUD à l'écran, grâce à cela je n'ai pas besoin de le faire dans le BP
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
		// Mise à jour du temps
		TimeElapsed += DeltaTime;

		// Si l'HUD est actif, on met à jour l'affichage
		if (RaceHUD)
		{
			// Affiche la vitesse du joueur
			ACharacter* Char = Cast<ACharacter>(GetOwner());
			if (Char)
			{
				const float Speed = Char->GetVelocity().Size();
				RaceHUD->UpdateSpeedDisplay(Speed);
			}

			// Affiche le timer
			RaceHUD->UpdateTimerDisplay(TimeElapsed);

			// Met à jour l’état des médailles (visibles ou non)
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
