#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "InteractableBase.generated.h"

// Cette classe me sert de base pour tous les objets qui ont une interaction dans le jeu.
// J'implémente l'interface IInteractableInterface pour garantir que tous mes objets aient les fonctions d’interaction.
// J'utilise un BoxComponent pour détecter les collisions avec le joueur.
// J'utilise également un cooldown pour éviter les interactions trop fréquentes.
UCLASS()
class RENDU_CPP_BP_API AInteractableBase : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	// Constructeur : j’y initialise mes components et les valeurs par défaut
	AInteractableBase();

protected:
	// J’utilise ce bool pour savoir si l’objet est en cooldown, et par conséquent bloquer l’interaction temporairement
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	bool bIsOnCooldown;

	// Je définis ici la durée du cooldown en secondes
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	float CooldownDuration;

	// Je me sers d’un BoxComponent pour détecter les overlaps, par exemple quand le joueur s’approche
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable", meta = (AllowPrivateAccess = "true"))
	class UBoxComponent* CollisionBox;

	// Cette fonction est appelée automatiquement quand un autre acteur entre en collision avec ma box
	// C’est ici que je déclenche l’interaction
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                    const FHitResult& SweepResult);

	// Je stocke ici un handle pour gérer le timer du cooldown
	FTimerHandle CooldownTimerHandle;

	// Cette fonction est appelée automatiquement à la fin du cooldown pour réactiver l’interaction
	void EndCooldown();

public:
	// Fonction principale appelée lors d'une interaction
	// Elle vérifie d'abord si le cooldown est terminé avant de continuer
	virtual void Interact_Implementation(AActor* InteractingActor) override;

	// Permet de vérifier si l’objet est actuellement en cooldown
	virtual bool IsOnCooldown_Implementation() const override;

	// Lance le cooldown : l’objet devient temporairement non-interactif
	virtual void StartCooldown_Implementation() override;

	// Cette fonction peut être overridée en Blueprint ou C++ pour définir un comportement personnalisé
	UFUNCTION(BlueprintNativeEvent, Category = "Interactable")
	void OnInteract(AActor* InteractingActor);

	// Version C++ par défaut (vide), à override si besoin
	virtual void OnInteract_Implementation(AActor* InteractingActor);
};
