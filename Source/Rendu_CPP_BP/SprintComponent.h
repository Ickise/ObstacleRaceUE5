#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SprintComponent.generated.h"

// Struct représentant un boost temporaire de sprint, avec sa valeur et un handle de timer associé
struct FSprintBoost
{
	float Amount;
	FTimerHandle TimerHandle;
};

// Component permettant de gérer une mécanique de sprint progressif, avec possibilité d’ajouter des boosts temporaires
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API USprintComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Constructeur par défaut
	USprintComponent();

	// Initialisation à la création
	virtual void BeginPlay() override;

	// Tick exécuté chaque frame, utilisé ici pour gérer l'accélération pendant le sprint
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	// Démarre le sprint
	UFUNCTION(BlueprintCallable, Category = "Sprint")
	void StartSprint();

	// Arrête le sprint et restaure la vitesse de marche initiale
	UFUNCTION(BlueprintCallable, Category = "Sprint")
	void StopSprint();
	
	// Ajoute un boost temporaire à la vitesse maximale de sprint
	UFUNCTION(BlueprintCallable, Category = "Sprint")
	void AddSprintBoost(float BoostAmount, float Duration);

protected:
	// Vitesse maximale atteignable pendant le sprint (hors boosts)
	UPROPERTY(EditAnywhere, Category = "Sprint")
	float MaxSprintSpeed = 1200.f;

	// Durée nécessaire pour atteindre la vitesse maximale (accélération progressive)
	UPROPERTY(EditAnywhere, Category = "Sprint")
	float AccelerationDuration = 2.0f;

	// Liste des boosts actuellement actifs
	TArray<FSprintBoost> ActiveBoosts;

public:
	// Temps écoulé depuis le début du sprint (utilisé pour le Lerp)
	float CurrentSprintTime = 0.0f;

	// Indique si le sprint est actuellement actif
	bool bIsSprinting = false;

	// Vitesse de marche de base, utilisée pour revenir à l’état initial
	float InitialSpeed = 600.f;

	// Fonction interne de mise à jour de la vitesse en fonction du temps
	void UpdateSprint(float DeltaTime);
};
