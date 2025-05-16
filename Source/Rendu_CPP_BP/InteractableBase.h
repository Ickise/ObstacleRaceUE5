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

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable", meta = (AllowPrivateAccess = "true"))
	class UBoxComponent* CollisionBox;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                    const FHitResult& SweepResult);

	FTimerHandle CooldownTimerHandle;

	void EndCooldown();

public:
	virtual void Interact_Implementation(AActor* InteractingActor) override;
	virtual bool IsOnCooldown_Implementation() const override;
	virtual void StartCooldown_Implementation() override;

	UFUNCTION(BlueprintNativeEvent, Category = "Interactable")
	void OnInteract(AActor* InteractingActor);

	virtual void OnInteract_Implementation(AActor* InteractingActor);
};
