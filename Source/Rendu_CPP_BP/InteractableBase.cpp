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

void AInteractableBase::Interact()
{
	if (!bIsOnCooldown)
	{
		OnInteract();
		StartCooldown();
	}
}

void AInteractableBase::OnInteract()
{
}

void AInteractableBase::StartCooldown()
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
		Interact();
	}
}
