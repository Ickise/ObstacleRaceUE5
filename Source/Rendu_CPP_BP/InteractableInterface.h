#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

UINTERFACE(Blueprintable)
class RENDU_CPP_BP_API UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

class RENDU_CPP_BP_API IInteractableInterface
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	void Interact(AActor* InteractingActor);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	bool IsOnCooldown() const;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	void StartCooldown();
};
