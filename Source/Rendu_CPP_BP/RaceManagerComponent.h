#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RaceManagerComponent.generated.h"

// Ce component gère toute la logique liée au chronomètre de la course.
// Je le rends spawnable dans les Blueprints, ce qui me permet de l'ajouter à un acteur directement dans l'éditeur.
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API URaceManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Constructeur du component
	URaceManagerComponent();

	// Temps écoulé depuis le début de la course, mis à jour chaque frame si la course est active
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float TimeElapsed = 0.f;

	// Bool indiquant si le chronomètre est en cours d'exécution
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	bool bIsRunning = false;

	// Seuils de temps pour les médailles
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float GoldTime = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float SilverTime = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float BronzeTime = 120.f;

	// Classe du widget HUD à afficher pendant la course
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class URaceHUDWidget> HUDWidgetClass;

	// Référence au widget HUD instancié
	UPROPERTY()
	URaceHUDWidget* RaceHUD;

	// Surcharge de BeginPlay pour initialiser le widget HUD
	virtual void BeginPlay() override;

	// Tick appelé à chaque frame, utilisé ici pour mettre à jour le temps et l’UI
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	// Lance le chronomètre
	UFUNCTION(BlueprintCallable, Category = "Race")
	void StartTimer();

	// Met en pause le chronomètre, je ne l'utilise pas pour l'instant mais c'était en prévision pour le reste des consignes
	UFUNCTION(BlueprintCallable, Category = "Race")
	void PauseTimer();

	// Réinitialise le temps à zéro, je ne l'utilise pas pour l'instant mais c'était en prévision pour le reste des consignes
	UFUNCTION(BlueprintCallable, Category = "Race")
	void ResetTimer();
};
