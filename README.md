# Obstacle Race UE5

Third-person obstacle race made with Unreal Engine 5.4. The gameplay systems are C++ components exposed to Blueprints, so obstacles and tuning stay in the editor.

Solo project, May 2025.

## What I programmed

- **Dash:** [DashComponent](Source/Rendu_CPP_BP/DashComponent.cpp), with two charges that recharge separately and a temporary third one.
- **Sprint:** [SprintComponent](Source/Rendu_CPP_BP/SprintComponent.cpp), which builds up speed over time and accepts temporary boosts.
- **Interactable objects:** a C++ [interface](Source/Rendu_CPP_BP/InteractableInterface.h) and [base class](Source/Rendu_CPP_BP/InteractableBase.cpp), extended in Blueprints into boost areas, slow areas, obstacles and collectables.
- **Race:** [RaceManagerComponent](Source/Rendu_CPP_BP/RaceManagerComponent.cpp) times the run against gold, silver and bronze times and feeds the HUD.

## Open the project

Unreal Engine 5.4, "Rendu_CPP_BP.uproject".
