// Copyright Epic Games, Inc. All Rights Reserved.

#include "Rendu_CPP_BPCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "SprintComponent.h"
#include "DashComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

ARendu_CPP_BPCharacter::ARendu_CPP_BPCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// J'ajoute au constructeur les components de sprint et de dash
	SprintComponent = CreateDefaultSubobject<USprintComponent>(TEXT("SprintComponent"));
	DashComponent = CreateDefaultSubobject<UDashComponent>(TEXT("DashComponent"));
}

void ARendu_CPP_BPCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ARendu_CPP_BPCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<
			UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ARendu_CPP_BPCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ARendu_CPP_BPCharacter::Look);

		// Sprinting
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this,
		                                   &ARendu_CPP_BPCharacter::StartSprinting);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this,
		                                   &ARendu_CPP_BPCharacter::StopSprinting);

		// Dashing
		EnhancedInputComponent->BindAction(DashAction, ETriggerEvent::Started, this, &ARendu_CPP_BPCharacter::Dash);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error,
		       TEXT(
			       "'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."
		       ), *GetNameSafe(this));
	}
}

void ARendu_CPP_BPCharacter::Move(const FInputActionValue& Value)
{
	MovementInputVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementInputVector.Y);
		AddMovementInput(RightDirection, MovementInputVector.X);
	}
}

void ARendu_CPP_BPCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

// Déclenche le début du sprint en appelant la fonction correspondante du SprintComponent
void ARendu_CPP_BPCharacter::StartSprinting()
{
	if (SprintComponent)
	{
		SprintComponent->StartSprint();
	}
}

// Arrête le sprint en appelant la fonction correspondante du SprintComponent
void ARendu_CPP_BPCharacter::StopSprinting()
{
	if (SprintComponent)
	{
		SprintComponent->StopSprint();
	}
}

// Exécute le dash dans la direction calculée selon l’input du joueur
void ARendu_CPP_BPCharacter::Dash()
{
	// Vérifie que le DashComponent est valide et que le Controller est présent
	if (!DashComponent || !Controller) return;

	// Récupère le vecteur 2D du mouvement actuel (input du joueur)
	const FVector2D Input = MovementInputVector;
	// Ignore si aucun input de déplacement (pas de direction)
	if (Input.IsNearlyZero()) return;

	// Calcule la rotation Yaw du Controller (ignore pitch et roll)
	const FRotator ControlRot(0.f, Controller->GetControlRotation().Yaw, 0.f);

	// Obtient les vecteurs forward et right selon la rotation du controller
	const FVector Forward = FRotationMatrix(ControlRot).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(ControlRot).GetUnitAxis(EAxis::Y);

	// Calcule la direction finale du dash selon l’input du joueur (forward * input Y + right * input X)
	FVector DashDirection = Forward * Input.Y + Right * Input.X;

	// Empêche le dash vers l’arrière en vérifiant le dot product
	if (FVector::DotProduct(DashDirection, Forward) < -0.1f)
		return;

	// Tente d’exécuter le dash via le DashComponent dans la direction calculée
	DashComponent->TryDash(DashDirection);
}

