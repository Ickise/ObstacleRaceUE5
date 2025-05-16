#include "SprintComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

// Constructeur : active le ticking pour mettre à jour le sprint chaque frame
USprintComponent::USprintComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

// Called when the game starts
void USprintComponent::BeginPlay()
{
	Super::BeginPlay();

	// Récupère la vitesse de marche initiale du propriétaire pour la remettre après sprint
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		InitialSpeed = OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed;
	}
}

// Démarre le sprint : initialise le timer d'accélération et marque le sprint actif
void USprintComponent::StartSprint()
{
	bIsSprinting = true;
	CurrentSprintTime = 0.0f;

	// Met à jour la vitesse initiale au cas où elle aurait changé
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		InitialSpeed = OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed;
	}
}

// Arrête le sprint : remet la vitesse max à la valeur initiale
void USprintComponent::StopSprint()
{
	bIsSprinting = false;

	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed = InitialSpeed;
	}
}

// Tick appelé chaque frame si le sprint est actif, met à jour la vitesse
void USprintComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsSprinting)
	{
		UpdateSprint(DeltaTime);
	}
}

// Met à jour la vitesse max du personnage en fonction du temps d’accélération écoulé
void USprintComponent::UpdateSprint(float DeltaTime)
{
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		// Calcule la progression de l’accélération [0..1]
		float Ratio = FMath::Clamp(CurrentSprintTime / AccelerationDuration, 0.f, 1.f);

		// Interpole entre la vitesse initiale et la vitesse max boostée
		float TargetSpeed = FMath::Lerp(InitialSpeed, MaxSprintSpeed, Ratio);

		// Applique la nouvelle vitesse max au CharacterMovement
		OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed = TargetSpeed;

		// Incrémente le temps de sprint écoulé
		CurrentSprintTime += DeltaTime;

		// Ici, tu peux ajouter du code si tu veux faire quelque chose une fois la vitesse max atteinte
		if (Ratio >= 1.0f)
		{
			// Vitesse max atteinte
		}
	}
}

// Ajoute un boost temporaire à la vitesse max du sprint
void USprintComponent::AddSprintBoost(float BoostAmount, float Duration)
{
	if (!GetOwner()) return;

	// Ajoute immédiatement le montant du boost à la vitesse max
	MaxSprintSpeed += BoostAmount;

	// Crée une structure pour stocker ce boost et son timer
	FSprintBoost NewBoost;
	NewBoost.Amount = BoostAmount;

	// Crée un timer handle local qui sera assigné dans le TimerManager
	FTimerHandle TimerHandle;
	NewBoost.TimerHandle = TimerHandle;

	// Ajoute ce boost à la liste des boosts actifs
	ActiveBoosts.Add(NewBoost);

	// Programme la fin du boost après la durée donnée avec un lambda
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle,
		FTimerDelegate::CreateLambda([this, TimerHandle]()
		{
			// Recherche le boost correspondant à ce timer
			for (int32 i = 0; i < ActiveBoosts.Num(); ++i)
			{
				if (ActiveBoosts[i].TimerHandle == TimerHandle)
				{
					// Retire le montant du boost à la vitesse max
					MaxSprintSpeed -= ActiveBoosts[i].Amount;

					// Supprime le boost de la liste
					ActiveBoosts.RemoveAt(i);
					break;
				}
			}
		}),
		Duration,
		false
	);
}
