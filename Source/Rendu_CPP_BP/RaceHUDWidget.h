#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RaceHUDWidget.generated.h"

UCLASS()
class RENDU_CPP_BP_API URaceHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateTimerDisplay(float TimeInSeconds);

	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateSpeedDisplay(float Speed);

	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateMedalsDisplay(float CurrentTime, float GoldTime, float SilverTime, float BronzeTime);

};
