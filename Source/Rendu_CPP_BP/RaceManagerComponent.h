#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RaceManagerComponent.generated.h"

 /*
 * Composant de gestion de la course, attaché au joueur.
 * Il gère le temps écoulé, le déclenchement des événements de HUD (UI), et les conditions d'obtention des médailles.
 * Il est conçu pour être contrôlé par Blueprint ou C++ (start, pause, reset) et mis à jour à chaque tick.
 * Je n'ai pas eu le temps de tout implémenter mais j'avais déjà fait les fonctions pour les utiliser plus tard.
 */

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API URaceManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URaceManagerComponent();

	/* Temps écoulé depuis le début de la course (en secondes) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float TimeElapsed = 0.f;

	/* Flag indiquant si la course est en cours (timer actif) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	bool bIsRunning = false;

	/* Seuils de temps pour obtenir les différentes médailles */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float GoldTime = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float SilverTime = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float BronzeTime = 120.f;

	/* Classe du widget HUD à afficher à l'écran */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class URaceHUDWidget> HUDWidgetClass;

	UPROPERTY()
	URaceHUDWidget* RaceHUD;

	// Initialisation
	virtual void BeginPlay() override;

	// Mise à jour à chaque frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	/* Démarre le chronomètre */
	UFUNCTION(BlueprintCallable, Category = "Race")
	void StartTimer();

	/* Met le chronomètre en pause */
	UFUNCTION(BlueprintCallable, Category = "Race")
	void PauseTimer();

	/* Réinitialise le chronomètre */
	UFUNCTION(BlueprintCallable, Category = "Race")
	void ResetTimer();
};
