#include "InteractableBase.h"
#include "TimerManager.h"
#include "Components/BoxComponent.h"

// Je désactive le Tick ici, puisque ce type d’acteur n’a pas besoin de se mettre à jour à chaque frame
AInteractableBase::AInteractableBase()
{
	PrimaryActorTick.bCanEverTick = false;

	// J’instancie le BoxComponent qui va me servir de collision pour détecter les interactions
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;

	// Je définis mes collisions comme étant overlaps dynamiques
	CollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	// Je lie mon événement OnComponentBeginOverlap à la fonction dédiée
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AInteractableBase::OnOverlapBegin);

	// Je définis les valeurs par défaut du cooldown
	bIsOnCooldown = false;
	CooldownDuration = 5.f;
}

// C’est ici que je définis ce qu’il se passe quand on interagit avec cet objet
// Je vérifie d’abord que l’objet n’est pas en cooldown avant d’appeler le comportement spécifique
void AInteractableBase::Interact_Implementation(AActor* InteractingActor)
{
	if (!bIsOnCooldown)
	{
		// J’appelle OnInteract, que je peux override en Blueprint ou en C++
		OnInteract(InteractingActor);

		// Ensuite je lance le cooldown pour empêcher une interaction immédiate
		StartCooldown_Implementation();
	}
}

// Je laisse cette fonction vide ici, elle sera redéfinie dans les classes enfants ou en Blueprint
void AInteractableBase::OnInteract_Implementation(AActor* InteractingActor)
{
}

// Cette fonction lance le cooldown, c’est-à-dire qu’elle bloque temporairement les interactions
void AInteractableBase::StartCooldown_Implementation()
{
	bIsOnCooldown = true;

	// J’utilise un timer pour relancer l’interaction après un certain délai
	GetWorldTimerManager().SetTimer(CooldownTimerHandle, this, &AInteractableBase::EndCooldown, CooldownDuration, false);
}

// À la fin du cooldown, je débloque à nouveau l’interaction
void AInteractableBase::EndCooldown()
{
	bIsOnCooldown = false;
}

// Cette fonction est appelée automatiquement quand un acteur entre dans la zone de collision
// Je m’en sers pour lancer une interaction directement
void AInteractableBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                       const FHitResult& SweepResult)
{
	// Je vérifie que l’acteur détecté est bien valide et que ce n’est pas moi-même
	if (OtherActor && OtherActor != this)
	{
		// J'appelle Interact via l'interface, en considérant que l’acteur qui déclenche l’overlap est celui avec qui je veux interagir
		Execute_Interact(this, OtherActor);
	}
}

// Cette fonction me permet de savoir si le cooldown est actif
bool AInteractableBase::IsOnCooldown_Implementation() const
{
	return bIsOnCooldown;
}
