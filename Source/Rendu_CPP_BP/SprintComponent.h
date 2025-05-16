#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SprintComponent.generated.h"

struct FSprintBoost
{
	float Amount;
	FTimerHandle TimerHandle;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API USprintComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USprintComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category="Sprint")
	void StartSprint();
	UFUNCTION(BlueprintCallable, Category="Sprint")
	void StopSprint();

	UFUNCTION(BlueprintCallable, Category = "Sprint")
	void AddSprintBoost(float BoostAmount, float Duration);

protected:
	UPROPERTY(EditAnywhere, Category = "Sprint")
	float MaxSprintSpeed = 1200.f;

	UPROPERTY(EditAnywhere, Category = "Sprint")
	float AccelerationDuration = 2.0f;

	TArray<FSprintBoost> ActiveBoosts;

public:
	float CurrentSprintTime = 0.0f;
	bool bIsSprinting = false;
	float InitialSpeed = 600.f;

	void UpdateSprint(float DeltaTime);
};
