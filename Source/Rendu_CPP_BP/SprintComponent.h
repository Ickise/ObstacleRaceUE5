#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SprintComponent.generated.h"

/**
 * Structure représentant un boost de sprint temporaire.
 * - Amount : montant du bonus ajouté à la vitesse max.
 * - TimerHandle : gestion du timer pour la durée du boost.
 */
struct FSprintBoost
{
	float Amount;
	FTimerHandle TimerHandle;
};

/**
 * Composant gérant la mécanique de sprint du personnage.
 * Permet d'appliquer plusieurs boosts de vitesse cumulables pendant une durée limitée.
 * Gère également l'accélération progressive vers la vitesse max.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API USprintComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Constructeur : initialise les valeurs par défaut
	USprintComponent();

	// Appelé au début du jeu, pour initialisations supplémentaires
	virtual void BeginPlay() override;

	// Tick appelé chaque frame pour mettre à jour la vitesse si le sprint est actif
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	// Commence le sprint (déclenche l’accélération)
	UFUNCTION(BlueprintCallable, Category="Sprint")
	void StartSprint();

	// Arrête le sprint (remet la vitesse à la normale)
	UFUNCTION(BlueprintCallable, Category="Sprint")
	void StopSprint();

	/**
	 * Ajoute un boost temporaire de vitesse max de sprint.
	 * Le boost est cumulatif avec les autres boosts actifs.
	 * @param BoostAmount Montant du boost ajouté à la vitesse max.
	 * @param Duration Durée du boost en secondes.
	 */
	UFUNCTION(BlueprintCallable, Category = "Sprint")
	void AddSprintBoost(float BoostAmount, float Duration);

protected:
	/** Vitesse max de sprint de base sans boost */
	UPROPERTY(EditAnywhere, Category = "Sprint")
	float MaxSprintSpeed = 1200.f;

	/** Durée en secondes pour atteindre la vitesse max (accélération progressive) */
	UPROPERTY(EditAnywhere, Category = "Sprint")
	float AccelerationDuration = 2.0f;

	/** Liste des boosts actifs cumulés sur la vitesse max */
	TArray<FSprintBoost> ActiveBoosts;

public:
	/** Temps écoulé depuis le début du sprint (utilisé pour l'accélération) */
	float CurrentSprintTime = 0.0f;

	/** Indique si le personnage est actuellement en sprint */
	bool bIsSprinting = false;

	/** Vitesse initiale avant sprint (vitesse de marche) */
	float InitialSpeed = 600.f;

	/**
	 * Met à jour la vitesse de sprint en fonction du temps écoulé et des boosts actifs.
	 * @param DeltaTime Temps écoulé depuis le dernier tick (frame)
	 */
	void UpdateSprint(float DeltaTime);
};
