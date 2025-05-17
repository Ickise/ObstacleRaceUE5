#include "DashComponent.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"

UDashComponent::UDashComponent()
{
	// Je mets directement le bool à false puisque je n’utilise pas le tick dans ce component
	PrimaryComponentTick.bCanEverTick = false;
}

void UDashComponent::BeginPlay()
{
	Super::BeginPlay();

	// Je caste le propriétaire du component pour récupérer le ACharacter
	OwnerCharacter = Cast<ACharacter>(GetOwner());

	// J'ajoute directement des charges de dash au début du jeu pour que le joueur puisse les utiliser
	for (int32 i = 0; i < MaxCharges; ++i)
	{
		Charges.Add(FDashCharge());
	}
}

bool UDashComponent::CanDash() const
{
	// Je vérifie que j’ai bien un personnage valide
	if (!OwnerCharacter) return false;

	// Je calcule le temps écoulé depuis le dernier dash
	const float TimeSinceLastDash = GetWorld()->TimeSeconds - LastDashTime;

	// Je parcours les charges pour voir si y'en a une de disponible
	for (const FDashCharge& Charge : Charges)
	{
		if (!Charge.bUsed && TimeSinceLastDash >= MinTimeBetweenDashes)
			return true;
	}

	return false;
}

void UDashComponent::TryDash(const FVector& Direction)
{
	// Si je ne peux pas dasher ou que le personnage est null, je return
	if (!CanDash() || !OwnerCharacter) return;

	int32 ChargeToRemoveIndex = -1;

	// Je cherche la première charge qui n'est pas encore utilisée
	for (int32 i = 0; i < Charges.Num(); ++i)
	{
		if (!Charges[i].bUsed)
		{
			PerformDash(Direction); // Je lance le dash
			Charges[i].bUsed = true;
			LastDashTime = GetWorld()->TimeSeconds;

			// Si la charge utilisée est celle de la surcharge, je la désactive
			if (bDashOverchargeActive && Charges.Num() == 3 && i == 2)
			{
				bDashOverchargeActive = false;
				MaxCharges = 2;
				ChargeToRemoveIndex = 2;

				UE_LOG(LogTemp, Log, TEXT("Back to 2 charges"));
			}

			// Je lance un timer pour recharger cette charge
			GetWorld()->GetTimerManager().SetTimer(
				Charges[i].CooldownTimer,
				FTimerDelegate::CreateUObject(this, &UDashComponent::RechargeCharge, i),
				DashCooldown,
				false
			);

			break;
		}
	}

	// Si j’ai utilisé la surcharge, je l’enlève proprement
	if (ChargeToRemoveIndex != -1)
	{
		GetWorld()->GetTimerManager().ClearTimer(Charges[ChargeToRemoveIndex].CooldownTimer);
		Charges.RemoveAt(ChargeToRemoveIndex);
	}
}

void UDashComponent::PerformDash(const FVector& Direction)
{
	// Je normalise la direction pour éviter des effets indésirables
	FVector DashVector = Direction.GetSafeNormal() * DashStrength;
	OwnerCharacter->LaunchCharacter(DashVector, true, true); // Je l’utilise comme un Launch en Unreal
}

void UDashComponent::RechargeCharge(int32 Index)
{
	// Je vérifie que l’index est bon avant de remettre la charge à disposition
	if (Charges.IsValidIndex(Index))
	{
		Charges[Index].bUsed = false;
		UE_LOG(LogTemp, Log, TEXT("Dash %d recharged."), Index + 1);
	}
}

void UDashComponent::AddDashCharge()
{
	// Si une charge est utilisée, je la restaure
	for (FDashCharge& Charge : Charges)
	{
		if (Charge.bUsed)
		{
			Charge.bUsed = false;
			UE_LOG(LogTemp, Log, TEXT("Dash charge restored"));
			return;
		}
	}

	// Si toutes les charges sont déjà pleines, je ne fais rien
	UE_LOG(LogTemp, Log, TEXT("Dash is already full"));
}

void UDashComponent::ActivateDashOvercharge()
{
	// Je vérifie que la surcharge n'est pas déjà activée
	if (bDashOverchargeActive) return;

	bDashOverchargeActive = true;
	MaxCharges = 3;

	// Je rajoute une nouvelle charge
	Charges.Add(FDashCharge());

	UE_LOG(LogTemp, Log, TEXT("Dash overcharge activated"));
}

void UDashComponent::DeactivateDashOvercharge()
{
	bDashOverchargeActive = false;

	// Si la 3e charge existe encore, je la supprime
	if (Charges.Num() > 2)
	{
		GetWorld()->GetTimerManager().ClearTimer(Charges[2].CooldownTimer);
		Charges.RemoveAt(2);
	}

	MaxCharges = 2;

	UE_LOG(LogTemp, Log, TEXT("Back to 2 dash charges"));
}
