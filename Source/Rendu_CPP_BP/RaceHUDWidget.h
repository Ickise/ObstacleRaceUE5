#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RaceHUDWidget.generated.h"

// Cette classe représente le widget principal de l'HUD pendant la course.
// Elle hérite de UserWidget et sert uniquement de base pour des fonctions à implémenter dans les Blueprints.
UCLASS()
class RENDU_CPP_BP_API URaceHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// Je déclare ici une fonction Event Blueprint qui permet de mettre à jour l’affichage du timer à l’écran.
	// Le temps est en secondes et sera formaté dans le Blueprint selon mes besoins.
	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateTimerDisplay(float TimeInSeconds);

	// Cette fonction Event me permet de mettre à jour l'affichage de la vitesse actuelle du joueur.
	// La valeur est transmise depuis le C++ et affichée dans l’UI.
	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateSpeedDisplay(float Speed);

	// Ici, je gère l'affichage des médailles à partir du temps actuel de course et des temps à battre.
	// J’envoie au Blueprint le temps qui s'est écoulé depuis le début de la course, ainsi que les seuils or, argent et bronze.
	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateMedalsDisplay(float CurrentTime, float GoldTime, float SilverTime, float BronzeTime);
};
