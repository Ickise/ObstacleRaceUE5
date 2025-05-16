#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RaceHUDWidget.generated.h"

/*
* Classe UI pour l'HUD de la course. Elle expose des événements implémentables en Blueprint pour :
* - afficher le temps qui s'écoule depuis le début de la course,
* - afficher la vitesse actuelle du joueur,
* - gérer dynamiquement les conditions d'obtention des médailles.
* L'implémentation est laissée côté Blueprint.
*/

UCLASS()
class RENDU_CPP_BP_API URaceHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/*
	* Met à jour l'affichage du temps écoulé pendant la course.
	* Appelé depuis le RaceManagerComponent à chaque tick. 
	* @param TimeInSeconds Temps actuel écoulé depuis le début de la course.
	*/
	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateTimerDisplay(float TimeInSeconds);

	/*
	* Met à jour l'affichage de la vitesse du joueur.
	* Permet au joueur de voir à quel point il accélère ou ralentit.
	* @param Speed Vitesse actuelle (en Unreal Units par seconde).
	*/
	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateSpeedDisplay(float Speed);

	/*
	* Met à jour dynamiquement l’état d’affichage des médailles (or, argent, bronze).
	* Les médailles qui ne sont plus accessibles sont masquées.
	* @param CurrentTime Temps actuel de la course
	* @param GoldTime Temps limite pour obtenir la médaille d'or
	* @param SilverTime Temps limite pour obtenir la médaille d'argent
	* @param BronzeTime Temps limite pour obtenir la médaille de bronze
	*/
	UFUNCTION(BlueprintImplementableEvent, Category = "UI")
	void UpdateMedalsDisplay(float CurrentTime, float GoldTime, float SilverTime, float BronzeTime);
};
