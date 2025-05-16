#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DashComponent.generated.h"

USTRUCT()
struct FDashCharge
{
	GENERATED_BODY()

	bool bUsed = false;
	FTimerHandle CooldownTimer;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RENDU_CPP_BP_API UDashComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDashComponent();

	UFUNCTION(BlueprintCallable, Category="Dash")
	void TryDash(const FVector& Direction);

	UFUNCTION(BlueprintCallable, Category="Dash")
	bool CanDash() const;

	UFUNCTION(BlueprintCallable, Category="Dash")
	int32 GetCurrentCharges() const;

	UFUNCTION(BlueprintCallable, Category = "Dash")
	void AddDashCharge();

	UPROPERTY(EditAnywhere, Category = "Dash")
	float DashOverchargeDuration = 10.f;

	UFUNCTION(BlueprintCallable, Category = "Dash")
	void ActivateDashOvercharge();

	void DeactivateDashOvercharge();

protected:
	virtual void BeginPlay() override;

	void RechargeCharge(int32 Index);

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
