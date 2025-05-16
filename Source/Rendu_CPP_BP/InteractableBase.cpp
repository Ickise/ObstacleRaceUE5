#include "InteractableBase.h"
#include "TimerManager.h"
#include "Components/BoxComponent.h"

AInteractableBase::AInteractableBase()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;

	CollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AInteractableBase::OnOverlapBegin);

	bIsOnCooldown = false;
	CooldownDuration = 5.f;
}

void AInteractableBase::Interact_Implementation(AActor* InteractingActor)
{
	if (!bIsOnCooldown)
	{
		OnInteract(InteractingActor);
		StartCooldown_Implementation();
	}
}

void AInteractableBase::OnInteract_Implementation(AActor* InteractingActor)
{
}

void AInteractableBase::StartCooldown_Implementation()
{
	bIsOnCooldown = true;
	GetWorldTimerManager().SetTimer(CooldownTimerHandle, this, &AInteractableBase::EndCooldown, CooldownDuration,
	                                false);
}

void AInteractableBase::EndCooldown()
{
	bIsOnCooldown = false;
}

void AInteractableBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                       const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		Execute_Interact(this, OtherActor);
	}
}

bool AInteractableBase::IsOnCooldown_Implementation() const
{
	return bIsOnCooldown;
}
