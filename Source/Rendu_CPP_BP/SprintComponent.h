#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SprintComponent.generated.h"

/**
 * Structure représentant un boost temporaire de sprint.
 * - Amount : valeur ajoutée à la vitesse max de sprint.
 * - TimerHandle : gère la durée du boost.
 */
struct FSprintBoost
{
	float Amount;
	FTimerHandle TimerHandle;
};

/**
 * Composant gérant la mécanique de sprint :
 * - Accélération progressive vers la vitesse max.
 * - Possibilité d’ajouter plusieurs boosts cumulables et temporaires.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API USprintComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Constructeur par défaut
	USprintComponent();

	// Initialisation au début du jeu
	virtual void BeginPlay() override;

	// Tick appelé à chaque frame pour gérer la vitesse durant le sprint
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	// Lance le sprint (démarre l’accélération)
	UFUNCTION(BlueprintCallable, Category = "Sprint")
	void StartSprint();

	// Stoppe le sprint (remet à la vitesse initiale)
	UFUNCTION(BlueprintCallable, Category = "Sprint")
	void StopSprint();

	/**
	 * Ajoute un boost temporaire à la vitesse max de sprint.
	 * Les boosts sont cumulables.
	 * @param BoostAmount Montant du boost.
	 * @param Duration Durée du boost en secondes.
	 */
	UFUNCTION(BlueprintCallable, Category = "Sprint")
	void AddSprintBoost(float BoostAmount, float Duration);

protected:
	/** Vitesse max de sprint sans boost */
	UPROPERTY(EditAnywhere, Category = "Sprint")
	float MaxSprintSpeed = 1200.f;

	/** Durée pour atteindre la vitesse max (accélération) */
	UPROPERTY(EditAnywhere, Category = "Sprint")
	float AccelerationDuration = 2.0f;

	/** Liste des boosts actifs qui s’additionnent à la vitesse max */
	TArray<FSprintBoost> ActiveBoosts;

public:
	/** Temps écoulé depuis début du sprint, pour calcul d’accélération */
	float CurrentSprintTime = 0.0f;

	/** Indique si le sprint est actif */
	bool bIsSprinting = false;

	/** Vitesse initiale avant sprint (vitesse de marche normale) */
	float InitialSpeed = 600.f;

	/**
	 * Met à jour la vitesse max de sprint selon l’accélération et boosts.
	 * @param DeltaTime Temps écoulé depuis le dernier tick
	 */
	void UpdateSprint(float DeltaTime);
};
