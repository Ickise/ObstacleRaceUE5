#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DashComponent.generated.h"

/**
 * Structure représentant une charge de dash.
 * Contient un état (utilisée ou non) et un timer pour gérer le cooldown de recharge.
 */
USTRUCT()
struct FDashCharge
{
	GENERATED_BODY()

	bool bUsed = false;
	FTimerHandle CooldownTimer;
};

/**
 * Composant gérant la mécanique de dash pour un personnage.
 * Supporte 2 charges par défaut, avec possibilité d’une 3e charge temporaire (surcharge).
 * Chaque charge dispose de son propre timer de recharge.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API UDashComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDashComponent();

	/* Tente d'exécuter un dash si une charge est disponible */
	UFUNCTION(BlueprintCallable, Category="Dash")
	void TryDash(const FVector& Direction);

	/* Vérifie si un dash est possible (charge dispo + délai respecté) */
	UFUNCTION(BlueprintCallable, Category="Dash")
	bool CanDash() const;

	/* Retourne le nombre de charges de dash disponibles */
	UFUNCTION(BlueprintCallable, Category="Dash")
	int32 GetCurrentCharges() const;

	/* Recharge manuellement une charge de dash, appelé par exemple lors de la collecte d'un pickup */
	UFUNCTION(BlueprintCallable, Category = "Dash")
	void AddDashCharge();

	/* Durée optionnelle pour la surcharge (non utilisée dans cette version, mais paramétrable) */
	UPROPERTY(EditAnywhere, Category = "Dash")
	float DashOverchargeDuration = 10.f;

	/* Active une 3e charge temporaire (bonus) */
	UFUNCTION(BlueprintCallable, Category = "Dash")
	void ActivateDashOvercharge();

	/* Supprime la surcharge et revient à 2 charges. Peut être appelé automatiquement après usage de la surcharge. */
	void DeactivateDashOvercharge();

protected:
	virtual void BeginPlay() override;

	/* Recharge automatique une charge au bout du cooldown */
	void RechargeCharge(int32 Index);

	/* Applique physiquement la vélocité du dash au joueur */
	void PerformDash(const FVector& Direction);

	UPROPERTY(EditAnywhere, Category="Dash")
	float DashStrength = 1200.f;

	UPROPERTY(EditAnywhere, Category="Dash")
	float DashDuration = 0.2f;

	UPROPERTY(EditAnywhere, Category="Dash")
	int32 MaxCharges = 2;

	UPROPERTY(EditAnywhere, Category="Dash")
	float DashCooldown = 4.f;

	UPROPERTY(EditAnywhere, Category="Dash")
	float MinTimeBetweenDashes = 1.f;

	UPROPERTY()
	ACharacter* OwnerCharacter;

	TArray<FDashCharge> Charges;
	float LastDashTime = -999.f;

	bool bDashOverchargeActive = false;
	FTimerHandle OverchargeTimerHandle;
};
