#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "InteractableBase.generated.h"

/**
 * Classe de base pour tout objet interactable dans le jeu.
 * Implémente l'interface IInteractableInterface pour garantir un comportement standard d’interaction.
 * Utilise un UBoxComponent pour détecter la présence d’un acteur (ex: joueur).
 * Gère un système de cooldown pour éviter les interactions répétées trop fréquentes.
 */
UCLASS()
class RENDU_CPP_BP_API AInteractableBase : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	// Constructeur : initialise composants et variables par défaut
	AInteractableBase();

protected:
	/** Booléen indiquant si l’objet est actuellement en cooldown, bloquant l’interaction */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	bool bIsOnCooldown;

	/** Durée du cooldown en secondes */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	float CooldownDuration;

	/** Composant box collision servant à détecter les overlaps (ex: joueur proche) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable", meta = (AllowPrivateAccess = "true"))
	class UBoxComponent* CollisionBox;

	/**
	 * Callback appelé automatiquement lors du début de chevauchement avec CollisionBox.
	 * Permet de déclencher l’interaction avec l’acteur détecté.
	 */
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                    const FHitResult& SweepResult);

	/** Timer interne gérant la durée du cooldown entre interactions */
	FTimerHandle CooldownTimerHandle;

	/** Fonction appelée à la fin du cooldown pour réautoriser l’interaction */
	void EndCooldown();

public:
	/**
	 * Implémentation de la fonction Interact() de l’interface IInteractableInterface.
	 * Permet de lancer l’interaction si l’objet n’est pas en cooldown,
	 * puis démarre le cooldown.
	 * @param InteractingActor L’acteur qui interagit (ex: joueur).
	 */
	virtual void Interact_Implementation(AActor* InteractingActor) override;

	/** Retourne true si l’objet est en cooldown et bloque l’interaction */
	virtual bool IsOnCooldown_Implementation() const override;

	/** Démarre le cooldown empêchant les interactions répétées immédiates */
	virtual void StartCooldown_Implementation() override;

	/**
	 * Fonction BlueprintNativeEvent appelée lors de l’interaction effective.
	 * À override en Blueprint ou dans une classe dérivée pour définir un comportement spécifique.
	 * @param InteractingActor L’acteur déclenchant l’interaction.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Interactable")
	void OnInteract(AActor* InteractingActor);

	// Implémentation par défaut vide, à override si besoin
	virtual void OnInteract_Implementation(AActor* InteractingActor);
};
