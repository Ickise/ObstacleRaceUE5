#include "SprintComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

// Constructeur : active le tick pour que le sprint puisse être mis à jour en continu
USprintComponent::USprintComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

// À l'initialisation, on récupère la vitesse de marche de base du personnage
void USprintComponent::BeginPlay()
{
	Super::BeginPlay();

	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		InitialSpeed = OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed;
	}
}

// Active le sprint et réinitialise le temps d'accélération
void USprintComponent::StartSprint()
{
	bIsSprinting = true;
	CurrentSprintTime = 0.0f;

	// On sécurise de nouveau la vitesse initiale au cas où elle aurait été modifiée entre temps
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		InitialSpeed = OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed;
	}
}

// Désactive le sprint et restaure la vitesse initiale du personnage
void USprintComponent::StopSprint()
{
	bIsSprinting = false;

	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed = InitialSpeed;
	}
}

// Appelé à chaque frame : si le sprint est actif, on met à jour la vitesse
void USprintComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsSprinting)
	{
		UpdateSprint(DeltaTime);
	}
}

// Met à jour progressivement la vitesse du personnage en interpolant la vitesse de base vers la vitesse maximale
void USprintComponent::UpdateSprint(float DeltaTime)
{
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		// Calcul du ratio d’avancement de l’accélération
		float Ratio = FMath::Clamp(CurrentSprintTime / AccelerationDuration, 0.f, 1.f);

		// Interpolation linéaire entre la vitesse initiale et la vitesse maximale
		float TargetSpeed = FMath::Lerp(InitialSpeed, MaxSprintSpeed, Ratio);

		OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed = TargetSpeed;

		// Incrémentation du temps d’accélération
		CurrentSprintTime += DeltaTime;

		// Si le Ratio atteint 1, on est à pleine vitesse. Par ailleurs, on pourrait ajouter un Event ici si besoin.
	}
}

// Ajoute un boost temporaire à la vitesse maximale de sprint
void USprintComponent::AddSprintBoost(float BoostAmount, float Duration)
{
	if (!GetOwner()) return;

	// On applique immédiatement le boost
	MaxSprintSpeed += BoostAmount;

	// On prépare la struct pour pouvoir l'annuler plus tard
	FSprintBoost NewBoost;
	NewBoost.Amount = BoostAmount;

	FTimerHandle TimerHandle;
	NewBoost.TimerHandle = TimerHandle;

	ActiveBoosts.Add(NewBoost);

	// On planifie la suppression du boost après sa durée
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle,
		FTimerDelegate::CreateLambda([this, TimerHandle]()
		{
			for (int32 i = 0; i < ActiveBoosts.Num(); ++i)
			{
				if (ActiveBoosts[i].TimerHandle == TimerHandle)
				{
					// Retire le boost correspondant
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
