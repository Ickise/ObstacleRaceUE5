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

// Déclare un log category spécifique pour ce personnage,
// utile pour filtrer les messages de debug relatifs à ce template
DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class ARendu_CPP_BPCharacter : public ACharacter
{
	GENERATED_BODY()

	/** 
	 * CameraBoom : Un SpringArmComponent qui positionne la caméra derrière le personnage,
	 * avec une gestion souple de collision pour garder la caméra dans une bonne position.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/**
	 * FollowCamera : Caméra attachée au bout du CameraBoom, qui suit le personnage.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	/**
	 * DefaultMappingContext : Contexte d'entrée (Enhanced Input)
	 * qui gère la configuration des touches/actions.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	// Définition des actions d'entrée (InputActions) pour la gestion du gameplay

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction; // Action pour sauter

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction; // Action pour déplacer le personnage

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction; // Action pour contrôler la caméra

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SprintAction; // Action pour le sprint

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* DashAction; // Action pour le dash

public:
	// Constructeur : initialise les composants
	ARendu_CPP_BPCharacter();

protected:
	/**
	 * Move : fonction appelée quand le joueur donne un input de déplacement
	 * La valeur reçue est un vecteur 2D (X/Y) qui sera stocké dans MovementInputVector
	 * pour être utilisé aussi dans la fonction Dash.
	 */
	void Move(const FInputActionValue& Value);

	/**
	 * Look : fonction appelée quand le joueur donne un input de rotation (caméra)
	 */
	void Look(const FInputActionValue& Value);

	/**
	 * StartSprinting : wrapper appelé au début du sprint via l'input
	 * qui appelle StartSprint() dans le SprintComponent.
	 */
	UFUNCTION()
	void StartSprinting();

	/**
	 * StopSprinting : wrapper appelé à la fin du sprint via l'input
	 * qui appelle StopSprint() dans le SprintComponent.
	 */
	UFUNCTION()
	void StopSprinting();

	/**
	 * Dash : fonction appelée lors de l'input dash (bouton pressé)
	 * Elle utilise MovementInputVector pour définir la direction,
	 * empêche de dash en arrière, et appelle TryDash() dans DashComponent.
	 */
	UFUNCTION(BlueprintCallable, Category="Dash")
	void Dash();

protected:
	// Override de la fonction SetupPlayerInputComponent pour binder les inputs aux fonctions ci-dessus
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Override BeginPlay pour initialisations supplémentaires si nécessaire
	virtual void BeginPlay();

	/**
	 * SprintComponent : component attaché au personnage pour gérer le sprint.
	 * Permet de séparer proprement la logique de sprint.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USprintComponent* SprintComponent;

	/**
	 * DashComponent : component attaché au personnage pour gérer le dash.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UDashComponent* DashComponent;

	/**
	 * MovementInputVector : stocke la dernière valeur d'input déplacement reçue.
	 * Utile pour définir la direction du dash en fonction du mouvement actuel.
	 */
	FVector2D MovementInputVector;

public:
	// Accesseurs inline pour récupérer les composants caméra
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};
