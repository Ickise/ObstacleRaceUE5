#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

// Je définis ici une interface Unreal. Je précise qu’elle est exposable aux Blueprints avec Blueprintable.
UINTERFACE(Blueprintable)
class RENDU_CPP_BP_API UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

// Ici je définis les fonctions que toutes les classes utilisant cette interface devront implémenter.
// Je les rends aussi accessibles et redéfinissables en Blueprint pour permettre une personnalisation visuelle.
class RENDU_CPP_BP_API IInteractableInterface
{
	GENERATED_BODY()

public:
	// Cette fonction est appelée lorsqu’un acteur tente d’interagir avec un objet qui implémente cette interface.
	// Je passe l’acteur qui interagit en paramètre (généralement le joueur).
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	void Interact(AActor* InteractingActor);

	// Cette fonction me permet de savoir si l’objet est actuellement en cooldown,
	// c’est-à-dire s’il bloque l’interaction pendant un délai défini.
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	bool IsOnCooldown() const;

	// Je l’utilise pour déclencher manuellement le cooldown après une interaction.
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	void StartCooldown();
};
