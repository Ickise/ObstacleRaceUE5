#include "InteractableBase.h"
#include "TimerManager.h"

AInteractableBase::AInteractableBase()
{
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
	GetWorldTimerManager().SetTimer(CooldownTimerHandle, this, &AInteractableBase::EndCooldown, CooldownDuration, false);
}

void AInteractableBase::EndCooldown()
{
	bIsOnCooldown = false;
}
