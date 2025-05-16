#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RaceManagerComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API URaceManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URaceManagerComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float TimeElapsed = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	bool bIsRunning = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float GoldTime = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float SilverTime = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
	float BronzeTime = 120.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class URaceHUDWidget> HUDWidgetClass;

	UPROPERTY()
	URaceHUDWidget* RaceHUD;

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Race")
	void StartTimer();

	UFUNCTION(BlueprintCallable, Category = "Race")
	void PauseTimer();

	UFUNCTION(BlueprintCallable, Category = "Race")
	void ResetTimer();
};
