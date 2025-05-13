#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SprintComponent.generated.h"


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

protected:
	UPROPERTY(EditAnywhere, Category = "Sprint")
	float MaxSprintSpeed = 1200.f;

	UPROPERTY(EditAnywhere, Category = "Sprint")
	float AccelerationDuration = 2.0f;

public:
	float CurrentSprintTime = 0.0f;
	bool bIsSprinting = false;
	float InitialSpeed = 600.f;

	void UpdateSprint(float DeltaTime);
};
