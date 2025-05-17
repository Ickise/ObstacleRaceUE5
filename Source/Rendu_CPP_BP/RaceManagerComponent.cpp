#include "RaceManagerComponent.h"
#include "Blueprint/UserWidget.h"
#include "RaceHUDWidget.h"
#include "GameFramework/Character.h"

// Constructeur : j’active le tick ici car j’ai besoin de mettre à jour le timer et l'HUD en continu
URaceManagerComponent::URaceManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

// Initialisation du component
void URaceManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	// Si une classe de widget a bien été assignée, je crée le widget à l'écran
	if (HUDWidgetClass)
	{
		RaceHUD = CreateWidget<URaceHUDWidget>(GetWorld(), HUDWidgetClass);
		if (RaceHUD)
		{
			// Je l’ajoute directement à l’écran pour qu’il soit visible dès le début
			RaceHUD->AddToViewport();
		}
	}
}

// Tick appelé à chaque frame
void URaceManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType,
										  FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Si la course est en cours, j'incrémente le temps et je mets à jour les infos dans l'HUD
	if (bIsRunning)
	{
		TimeElapsed += DeltaTime;

		if (RaceHUD)
		{
			// Je récupère le personnage propriétaire pour afficher sa vitesse
			ACharacter* Char = Cast<ACharacter>(GetOwner());
			if (Char)
			{
				const float Speed = Char->GetVelocity().Size();
				RaceHUD->UpdateSpeedDisplay(Speed);
			}

			// Je mets à jour le timer et l’état des médailles en fonction du temps écoulé
			RaceHUD->UpdateTimerDisplay(TimeElapsed);
			RaceHUD->UpdateMedalsDisplay(TimeElapsed, GoldTime, SilverTime, BronzeTime);
		}
	}
}

// Fonction appelée pour démarrer le timer
void URaceManagerComponent::StartTimer()
{
	bIsRunning = true;
}

// Fonction appelée pour mettre en pause le timer, je ne l'utilise pas pour l'instant mais c'était en prévision pour le reste des consignes
void URaceManagerComponent::PauseTimer()
{
	bIsRunning = false;
}

// Fonction appelée pour remettre le timer à zéro, je ne l'utilise pas pour l'instant mais c'était en prévision pour le reste des consignes
void URaceManagerComponent::ResetTimer()
{
	TimeElapsed = 0.f;
}
