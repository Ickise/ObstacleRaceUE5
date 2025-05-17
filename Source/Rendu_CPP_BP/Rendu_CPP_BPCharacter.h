// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DashComponent.h"
#include "GameFramework/Character.h"
#include "SprintComponent.h"
#include "Logging/LogMacros.h"
#include "Rendu_CPP_BPCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class ARendu_CPP_BPCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SprintAction; // Action pour le sprint

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* DashAction; // Action pour le dash

public:
	ARendu_CPP_BPCharacter();

protected:
	void Move(const FInputActionValue& Value);

	void Look(const FInputActionValue& Value);

	// StartSprinting : appelé au début du sprint via l'input qui appelle StartSprint() dans le SprintComponent.
	UFUNCTION()
	void StartSprinting();

	// StopSprinting : appelé à la fin du sprint via l'input qui appelle StopSprint() dans le SprintComponent.
	UFUNCTION()
	void StopSprinting();

	 // Dash : fonction appelée lors de l'input dash (bouton pressé)
	 // Elle utilise MovementInputVector pour définir la direction, empêche de dash en arrière, et appelle TryDash() dans DashComponent.
	UFUNCTION(BlueprintCallable, Category="Dash")
	void Dash();

protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void BeginPlay();

	 // SprintComponent : component attaché au personnage pour gérer le sprint.
	 // Permet de séparer proprement la logique de sprint.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USprintComponent* SprintComponent;

	 // DashComponent : component attaché au personnage pour gérer le dash.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UDashComponent* DashComponent;

	 // MovementInputVector : stocke la dernière valeur d'input de déplacement reçue.
	 // Utile pour définir la direction du dash en fonction du mouvement actuel.
	FVector2D MovementInputVector;

public:
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};
