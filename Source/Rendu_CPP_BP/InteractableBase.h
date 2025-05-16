#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "InteractableBase.generated.h"

/**
 * Classe de base pour tout objet interactable dans le jeu.
 * Cette classe implémente l'interface IInteractableInterface,
 * garantissant un comportement standard d'interaction et de cooldown.
 * 
 * Elle utilise un UBoxComponent pour détecter les chevauchements (ex: joueur proche)
 * et gère un système de cooldown pour éviter les interactions répétées trop rapides.
 */
UCLASS()
class RENDU_CPP_BP_API AInteractableBase : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	// Constructeur pour initialiser les composants et variables
	AInteractableBase();

protected:
	/** Indique si l'objet est actuellement en cooldown (bloque l'interaction) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	bool bIsOnCooldown;

	/** Durée du cooldown en secondes */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	float CooldownDuration;

	/** Composant de collision (box) détectant la présence d'acteurs à proximité */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable", meta = (AllowPrivateAccess = "true"))
	class UBoxComponent* CollisionBox;

	/**
	 * Fonction appelée automatiquement lors d'un début de chevauchement avec CollisionBox.
	 * Elle déclenche l'interaction avec l'acteur détecté.
	 */
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                    const FHitResult& SweepResult);

	/** Timer interne pour gérer la durée du cooldown */
	FTimerHandle CooldownTimerHandle;

	/** Fonction appelée à la fin du cooldown pour autoriser à nouveau l'interaction */
	void EndCooldown();

public:
	/**
	 * Implémentation de la fonction Interact de l'interface.
	 * Lance l'interaction si l'objet n'est pas en cooldown, puis démarre le cooldown.
	 * @param InteractingActor L'acteur qui déclenche l'interaction (ex: joueur).
	 */
	virtual void Interact_Implementation(AActor* InteractingActor) override;

	/**
	 * Indique si l'objet est actuellement en cooldown.
	 * @return true si en cooldown, false sinon.
	 */
	virtual bool IsOnCooldown_Implementation() const override;

	/**
	 * Démarre le cooldown pour empêcher les interactions répétées trop rapides.
	 */
	virtual void StartCooldown_Implementation() override;

	/**
	 * Fonction virtuelle appelée lors de l'interaction, à surcharger en Blueprint ou C++.
	 * Permet de définir un comportement spécifique à chaque type d'objet interactable.
	 * @param InteractingActor L'acteur qui interagit avec cet objet.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Interactable")
	void OnInteract(AActor* InteractingActor);

	// Implémentation par défaut vide à surcharger selon besoin
	virtual void OnInteract_Implementation(AActor* InteractingActor);
};
