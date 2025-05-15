#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "InteractableBase.generated.h"

UCLASS()
class RENDU_CPP_BP_API AInteractableBase : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	AInteractableBase();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	bool bIsOnCooldown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	float CooldownDuration;

	FTimerHandle CooldownTimerHandle;

	void EndCooldown();

public:
	virtual void Interact() override;

	virtual bool IsOnCooldown() const override { return bIsOnCooldown; }

	virtual void StartCooldown() override;

	virtual void OnInteract();
};
