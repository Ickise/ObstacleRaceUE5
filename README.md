# Obstacle Race UE5

Third-person obstacle race prototype made with Unreal Engine 5.4. The gameplay is written in C++ components and the obstacles are built and tuned in Blueprints.

Solo project made in May 2025.

## What I programmed

- **Dash:** [two charges](Source/Rendu_CPP_BP/DashComponent.cpp) that recharge separately, plus a temporary third one. The dash follows the player's movement, forward or sideways.
- **Sprint:** [speed](Source/Rendu_CPP_BP/SprintComponent.cpp) that builds up over time. Boosts and slowdowns share one function and each one ends on its own timer.
- **Interactable objects:** a C++ [interface](Source/Rendu_CPP_BP/InteractableInterface.h) and [base class](Source/Rendu_CPP_BP/InteractableBase.cpp) handle contact and cooldown. The effect is written in Blueprint, so a new object needs no C++.
- **Four objects in Blueprint:** boost area, slow area, obstacle and collectable.
- **Race:** a [component](Source/Rendu_CPP_BP/RaceManagerComponent.cpp) runs the clock and sends the time, the speed and the gold, silver and bronze times to the HUD. The [HUD class](Source/Rendu_CPP_BP/RaceHUDWidget.h) only exposes events, so its look stays in Blueprint.

## Credits

The character, its animations and the level blocks come from Unreal's Third Person template.

## Open the project

Unreal Engine 5.4, `Rendu_CPP_BP.uproject`.
