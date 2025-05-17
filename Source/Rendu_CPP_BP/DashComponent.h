#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DashComponent.generated.h"

/**
 * Je définis une struct qui représente une charge de dash.
 * Chaque charge sait si elle est utilisée ou pas, et a un timer pour gérer son cooldown.
 */
USTRUCT()
struct FDashCharge
{
	GENERATED_BODY()

	bool bUsed = false; // Je la mets à false directement puisque la charge est disponible dès le début du jeu
	FTimerHandle CooldownTimer; // C’est ce timer qui permet de relancer la charge après un certain temps
};

/**
 * Component que j’utilise pour gérer le système de dash.
 * J’ai 2 charges de base et je peux activer une 3e charge temporairement (une sorte de bonus).
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API UDashComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDashComponent();

	// Fonction que j’appelle pour tenter un dash. Si une charge est disponible, alors le joueur dash.
	UFUNCTION(BlueprintCallable, Category="Dash")
	void TryDash(const FVector& Direction);

	// Vérifie si on a le droit de dasher : il faut une charge et respecter le délai entre deux dashs
	UFUNCTION(BlueprintCallable, Category="Dash")
	bool CanDash() const;

	// Permet de rendre une charge disponible manuellement, par exemple via un pickup
	UFUNCTION(BlueprintCallable, Category = "Dash")
	void AddDashCharge();

	// Ajoute une 3e charge de manière temporaire
	UFUNCTION(BlueprintCallable, Category = "Dash")
	void ActivateDashOvercharge();

	// Supprime la surcharge et revient aux 2 charges de base
	void DeactivateDashOvercharge();

protected:
	virtual void BeginPlay() override;

	// Recharge une charge spécifique après son cooldown
	void RechargeCharge(int32 Index);

	// C’est là que je lance le dash et que j'applique la physique (la vélocité)
	void PerformDash(const FVector& Direction);

	UPROPERTY(EditAnywhere, Category="Dash")
	float DashStrength = 1200.f; // Force appliquée au moment du dash

	UPROPERTY(EditAnywhere, Category="Dash")
	int32 MaxCharges = 2; // De base je veux 2 charges

	UPROPERTY(EditAnywhere, Category="Dash")
	float DashCooldown = 4.f; // Temps de recharge d’une charge

	UPROPERTY(EditAnywhere, Category="Dash")
	float MinTimeBetweenDashes = 1.f; // Pour éviter de spammer les dash

	UPROPERTY()
	ACharacter* OwnerCharacter; // Je garde une référence du joueur qui possède ce component

	TArray<FDashCharge> Charges; // Tableau contenant les charges

	float LastDashTime = -999.f; // Je mets une valeur négative pour forcer le premier dash à fonctionner

	bool bDashOverchargeActive = false; // Sert à savoir si la surcharge est activée ou pas
};
