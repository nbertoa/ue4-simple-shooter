# SimpleShooter

A third-person shooter game prototype built with **Unreal Engine 4.25**, using **C++ and Blueprints**.

The project covers core gameplay systems — character movement, a weapon system with line-trace hit detection, enemy AI driven by Behavior Trees, and a game mode that tracks win/loss conditions in real time.

---

## Features

- Third-person character with movement, jumping, aiming, and shooting
- Line-trace weapon system with muzzle flash, impact effects, and sound
- Enemy AI using Behavior Trees, Blackboard, and custom BT Services and Tasks
- AI perception via line-of-sight checks (not UE Perception — manual `LineOfSightTo`)
- Game mode that detects player death or full enemy elimination to end the match
- HUD with health display; Win/Lose screens shown on game end
- Auto-restart timer after match conclusion

---

## Architecture Overview

```
ASimpleShooterGameModeBase        (base game mode — exposes PawnKilled hook)
    └── AKillThemAllGameMode      (win/lose logic — checks all AI dead or player dead)

AShooterCharacter                 (player and AI shared character)
    └── AGun                      (spawned and attached at BeginPlay — handles shooting)

AShooterPlayerController          (HUD lifecycle, win/lose widget, restart timer)

AShooterAIController              (runs Behavior Tree, initializes Blackboard values)
    ├── UBTService_PlayerLocation          (updates player location every BT tick)
    ├── UBTService_PlayerLocationIfSeen    (updates location only if AI has LOS)
    ├── UBTTask_Shoot                      (calls ShooterCharacter::Shoot from BT)
    └── UBTTask_ClearBlackboardValue       (generic key clear task)
```

---

## Learning Source

This prototype was built following the Udemy course:  
[Unreal Engine C++ Developer: Learn C++ & Make Video Games](https://www.udemy.com/course/unrealcourse/)

Step-by-step implementation explained in this YouTube playlist:  
[SimpleShooter – Full Playlist](https://www.youtube.com/playlist?list=PLtR9QbM1yHYi-pTLTW1JNRH7rgy3-6nzU)

---

## Project Structure

```
SimpleShooter/
├── Source/
│   └── SimpleShooter/
│       ├── SimpleShooter.h / .cpp          (primary game module)
│       ├── SimpleShooter.Build.cs          (module dependencies)
│       ├── SimpleShooterGameModeBase.h/.cpp
│       ├── KillThemAllGameMode.h/.cpp
│       ├── Characters/
│       │   ├── ShooterCharacter.h/.cpp
│       ├── Guns/
│       │   ├── Gun.h/.cpp
│       ├── Controllers/
│       │   ├── ShooterPlayerController.h/.cpp
│       └── AI/
│           ├── ShooterAIController.h/.cpp
│           ├── BTService_PlayerLocation.h/.cpp
│           ├── BTService_PlayerLocationIfSeen.h/.cpp
│           ├── BTTask_Shoot.h/.cpp
│           └── BTTask_ClearBlackboardValue.h/.cpp
└── SimpleShooter.uproject
```

---

## Engine & Dependencies

| Item | Value |
|---|---|
| Engine | Unreal Engine 4.25 |
| Language | C++ + Blueprints |
| Key Modules | Core, CoreUObject, Engine, InputCore, GameplayTasks, UMG, AIModule |

---

## Code Notes

- All UPROPERTY member pointers use raw pointers (UE4 style — `TObjectPtr<T>` was introduced in UE5).
- Input bindings use the legacy axis/action system (Enhanced Input was not available in UE 4.25).
- Logging uses `LogTemp` — in a production codebase this should be replaced with custom log categories per system.
- `IsDead()` and `GetHealthPercentage()` are exposed to Blueprints via `BlueprintPure`, allowing HUD widgets to bind directly without C++ coupling.
