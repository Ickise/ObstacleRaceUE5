#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

 /*
 * Interface définissant un contrat pour les objets interactifs du jeu.
 * 
 * Les classes qui implémentent cette interface (ex : obstacles, bonus, collectibles)
 * peuvent réagir lorsqu’un joueur entre en contact avec eux ou déclenche une interaction.
 *
 * L’usage d’une interface permet de rendre le système **modulaire** et **générique** :
 * le joueur ou d'autres systèmes peuvent appeler Interact() sans connaître le type exact de l'objet.
 */

// Permet d’utiliser l’interface dans les Blueprints (pour appeler les fonctions via des nœuds)
UINTERFACE(Blueprintable)
class RENDU_CPP_BP_API UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

 /*
 * Interface à implémenter dans n'importe quelle classe C++ ou Blueprint souhaitant réagir à une interaction.
 * Exemple : un collectible, un piège, une zone de boost...
 */
class RENDU_CPP_BP_API IInteractableInterface
{
	GENERATED_BODY()

public:

	 /*
	 * Fonction principale d’interaction. Appelée lorsqu’un autre acteur (souvent le joueur) interagit avec cet objet.
	 * @param InteractingActor L’acteur qui interagit (souvent le joueur)
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	void Interact(AActor* InteractingActor);

	 /*
	 * Vérifie si l’objet est actuellement en cooldown (pour éviter des interactions multiples en boucle).
	 * Peut être utilisé pour bloquer l’interaction ou griser l’objet dans l’UI.
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	bool IsOnCooldown() const;

	 /*
	 * Lance manuellement un cooldown sur cet objet.
	 * Souvent appelé automatiquement après une interaction réussie.
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	void StartCooldown();
};
