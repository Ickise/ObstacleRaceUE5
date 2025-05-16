#include "InteractableBase.h"
#include "TimerManager.h"
#include "Components/BoxComponent.h"

// Constructeur : Initialise les composants et configure les paramètres par défaut
AInteractableBase::AInteractableBase()
{
	PrimaryActorTick.bCanEverTick = false;  // Pas besoin de Tick ici, optimisation

	// Création et assignation de la BoxComponent qui sert à détecter les overlaps
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;

	// Définit le CollisionProfile pour détecter les overlaps dynamiques (comme le joueur)
	CollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	// Lie l'événement OnComponentBeginOverlap à la fonction OnOverlapBegin
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AInteractableBase::OnOverlapBegin);

	// Initialise les variables de gestion de cooldown
	bIsOnCooldown = false;
	CooldownDuration = 5.f; // Durée par défaut en secondes
}

// Implémentation de la fonction Interact issue de l'interface IInteractableInterface
// Ne lance l'interaction que si l'objet n'est pas en cooldown (évite le spam)
void AInteractableBase::Interact_Implementation(AActor* InteractingActor)
{
	if (!bIsOnCooldown)
	{
		// Appelle la fonction OnInteract (virtuelle, à surcharger) pour définir le comportement spécifique
		OnInteract(InteractingActor);

		// Démarre le cooldown empêchant les interactions répétées immédiates
		StartCooldown_Implementation();
	}
}

// Fonction virtuelle par défaut à surcharger dans les classes dérivées / Blueprints
// Correspond au comportement spécifique lors de l'interaction
void AInteractableBase::OnInteract_Implementation(AActor* InteractingActor)
{
	// Par défaut : rien, à redéfinir selon les besoins
}

// Démarre le cooldown en bloquant l'interaction pendant CooldownDuration secondes
void AInteractableBase::StartCooldown_Implementation()
{
	bIsOnCooldown = true;

	// Schedule la fonction EndCooldown après la durée du cooldown
	GetWorldTimerManager().SetTimer(CooldownTimerHandle, this, &AInteractableBase::EndCooldown, CooldownDuration,
	                                false);
}

// Fonction appelée à la fin du cooldown, qui réactive l'objet
void AInteractableBase::EndCooldown()
{
	bIsOnCooldown = false;
}

// Callback déclenché lorsqu'un acteur commence à chevaucher la CollisionBox
// Permet d’appeler la fonction Interact via l’interface sur cet acteur
void AInteractableBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                       const FHitResult& SweepResult)
{
	// Vérifie que l’autre acteur est valide et n’est pas soi-même
	if (OtherActor && OtherActor != this)
	{
		// Utilise Execute_Interact pour appeler Interact via l’interface sur cet objet,
		// en passant OtherActor comme acteur qui interagit (généralement le joueur)
		Execute_Interact(this, OtherActor);
	}
}

// Retourne true si l’objet est actuellement en cooldown (interaction bloquée)
bool AInteractableBase::IsOnCooldown_Implementation() const
{
	return bIsOnCooldown;
}
