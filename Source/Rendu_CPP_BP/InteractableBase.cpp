#include "InteractableBase.h"
#include "TimerManager.h"
#include "Components/BoxComponent.h"

// Constructeur : Initialise les composants et configure les paramètres par défaut
AInteractableBase::AInteractableBase()
{
	PrimaryActorTick.bCanEverTick = false;  // Pas besoin de Tick pour cet acteur

	// Création et configuration de la BoxCollision utilisée pour détecter les interactions
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;

	// Définit le profil de collision pour détecter les chevauchements dynamiques (comme le joueur)
	CollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	// Lie l'événement de début de chevauchement à la fonction OnOverlapBegin
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AInteractableBase::OnOverlapBegin);

	// Initialise les variables de cooldown
	bIsOnCooldown = false;
	CooldownDuration = 5.f; // Durée standard du cooldown en secondes
}

// Implémentation de l'interaction, appelée via l'interface
// Ne fait l'action que si l'objet n'est pas en cooldown
void AInteractableBase::Interact_Implementation(AActor* InteractingActor)
{
	if (!bIsOnCooldown)
	{
		// Appelle la fonction surchargée par les enfants pour définir le comportement concret
		OnInteract(InteractingActor);

		// Lance le cooldown pour éviter les interactions trop rapides répétées
		StartCooldown_Implementation();
	}
}

// Fonction à surcharger dans les classes filles pour définir l'effet de l'interaction
void AInteractableBase::OnInteract_Implementation(AActor* InteractingActor)
{
	// Par défaut : rien, à redéfinir dans les classes spécifiques
}

// Débute le cooldown : bloque les interactions pour la durée définie
void AInteractableBase::StartCooldown_Implementation()
{
	bIsOnCooldown = true;

	// Planifie l'appel à EndCooldown après la durée du cooldown
	GetWorldTimerManager().SetTimer(CooldownTimerHandle, this, &AInteractableBase::EndCooldown, CooldownDuration,
	                                false);
}

// Fonction appelée à la fin du cooldown pour réactiver l'objet
void AInteractableBase::EndCooldown()
{
	bIsOnCooldown = false;
}

// Événement déclenché quand un autre acteur entre dans la zone de collision (CollisionBox)
// Lance l'interaction en appelant la fonction définie dans l'interface
void AInteractableBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                       const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this) // Ignore soi-même
	{
		// Utilise la fonction Execute_Interact de l'interface pour appeler Interact sur cet acteur,
		// en passant OtherActor (généralement le joueur) comme acteur interagissant
		Execute_Interact(this, OtherActor);
	}
}

// Retourne si l'objet est en cooldown (bloquant l'interaction)
bool AInteractableBase::IsOnCooldown_Implementation() const
{
	return bIsOnCooldown;
}
