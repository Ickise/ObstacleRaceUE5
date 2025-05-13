// Copyright Epic Games, Inc. All Rights Reserved.

#include "Rendu_CPP_BPGameMode.h"
#include "Rendu_CPP_BPCharacter.h"
#include "UObject/ConstructorHelpers.h"

ARendu_CPP_BPGameMode::ARendu_CPP_BPGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
