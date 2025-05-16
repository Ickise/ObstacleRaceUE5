#include "SprintComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

// Constructeur : active le ticking pour pouvoir mettre à jour le sprint chaque frame
USprintComponent::USprintComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

// Called when the game starts - initialisation
void USprintComponent::BeginPlay()
{
	Super::BeginPlay();

	// On récupère la vitesse de marche initiale du personnage propriétaire pour pouvoir la restaurer plus tard
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		InitialSpeed = OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed;
	}
}

// Démarre le sprint : reset le timer d’accélération et active le sprint
void USprintComponent::StartSprint()
{
	bIsSprinting = true;
	CurrentSprintTime = 0.0f;

	// Met à jour la vitesse initiale si elle a changé (par exemple après un boost)
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		InitialSpeed = OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed;
	}
}

// Arrête le sprint et remet la vitesse max à sa valeur initiale (avant sprint)
void USprintComponent::StopSprint()
{
	bIsSprinting = false;

	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed = InitialSpeed;
	}
}

// Tick appelé à chaque frame uniquement si le sprint est actif, pour gérer la progression de la vitesse
void USprintComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsSprinting)
	{
		UpdateSprint(DeltaTime);
	}
}

// Met à jour la vitesse max en fonction du temps écoulé pendant le sprint
void USprintComponent::UpdateSprint(float DeltaTime)
{
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		// Calcule un ratio d’avancement entre 0 (début) et 1 (fin) de l’accélération
		float Ratio = FMath::Clamp(CurrentSprintTime / AccelerationDuration, 0.f, 1.f);

		// Interpolation linéaire entre la vitesse initiale et la vitesse max boostée
		float TargetSpeed = FMath::Lerp(InitialSpeed, MaxSprintSpeed, Ratio);

		// Applique la vitesse calculée sur le CharacterMovement
		OwnerCharacter->GetCharacterMovement()->MaxWalkSpeed = TargetSpeed;

		// Incrémente le temps de sprint pour la prochaine frame
		CurrentSprintTime += DeltaTime;

		// (Optionnel) Ici tu peux ajouter du code pour gérer des effets une fois la vitesse max atteinte
		if (Ratio >= 1.0f)
		{
			// Vitesse max atteinte, rien à faire pour l’instant
		}
	}
}

// Ajoute un boost temporaire à la vitesse max du sprint, cumulable avec les autres boosts
void USprintComponent::AddSprintBoost(float BoostAmount, float Duration)
{
	if (!GetOwner()) return;

	// Ajoute immédiatement le boost à la vitesse max globale
	MaxSprintSpeed += BoostAmount;

	// Crée une structure FSprintBoost pour stocker le montant et le timer du boost
	FSprintBoost NewBoost;
	NewBoost.Amount = BoostAmount;

	// TimerHandle local qui sera utilisé pour gérer la durée du boost
	FTimerHandle TimerHandle;
	NewBoost.TimerHandle = TimerHandle;

	// Ajoute ce boost à la liste des boosts actifs
	ActiveBoosts.Add(NewBoost);

	// Programme un timer qui s'exécutera au bout de la durée, pour retirer le boost
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle,
		FTimerDelegate::CreateLambda([this, TimerHandle]()
		{
			// Recherche dans la liste le boost associé à ce timer
			for (int32 i = 0; i < ActiveBoosts.Num(); ++i)
			{
				if (ActiveBoosts[i].TimerHandle == TimerHandle)
				{
					// Retire la valeur du boost à la vitesse max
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
