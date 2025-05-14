// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DashComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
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

	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
protected:
	virtual void BeginPlay() override;

	void PerformDash(const FVector& Direction);
	void RechargeDash();

	UPROPERTY(EditAnywhere, Category="Dash")
	float DashStrength = 1200.f;

	UPROPERTY(EditAnywhere, Category="Dash")
	float DashDuration = 0.2f;

	UPROPERTY(EditAnywhere, Category="Dash")
	float DashCooldown = 2.0f;

	UPROPERTY(EditAnywhere, Category="Dash")
	int32 MaxCharges = 2;

	int32 CurrentCharges = 2;

	FTimerHandle DashCooldownHandle;
	ACharacter* OwnerCharacter;

	bool bIsDashing = false;
};
