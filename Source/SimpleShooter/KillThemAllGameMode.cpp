#include "KillThemAllGameMode.h"

#include "EngineUtils.h"
#include "GameFramework/Controller.h"
#include "SimpleShooter/AI/ShooterAIController.h"
#include "SimpleShooter/SimpleShooter.h"

void
AKillThemAllGameMode::PawnKilled(APawn* aKilledPawn) {
    // Invariant: PawnKilled must never be called with a null pawn.
    check(aKilledPawn != nullptr);

    Super::PawnKilled(aKilledPawn);

    AController* killedPawnController = aKilledPawn->GetController();
    APlayerController* playerController = Cast<APlayerController>(killedPawnController);

    // If the player was killed, the player loses immediately — no need to check AI state.
    if (playerController != nullptr) {
        UE_LOG(LogSimpleShooter, Log, TEXT("AKillThemAllGameMode: Player pawn killed — triggering loss."));
        EndGame(false);
        return;
    }

    // Scan all AI controllers to determine if every enemy is now dead.
    bool allAiWasKilled = true;
    for (TActorIterator<AShooterAIController> controllerIt(GetWorld()); controllerIt; ++controllerIt) {
        AShooterAIController* controller = *controllerIt;
        if (controller->IsDead() == false) {
            allAiWasKilled = false;
            break;
        }
    }

    if (allAiWasKilled) {
        UE_LOG(LogSimpleShooter, Log, TEXT("AKillThemAllGameMode: All enemies eliminated — triggering win."));
        EndGame(true);
    }
}

void 
AKillThemAllGameMode::EndGame(const bool aDidPlayerWin) {
    // Notify every controller in the world of the match result.
    // Player controllers receive bIsWinner = aDidPlayerWin;
    // AI controllers receive bIsWinner = !aDidPlayerWin (they win if the player lost).
    for (TActorIterator<AController> controllerIt(GetWorld()); controllerIt; ++controllerIt) {
        AController* controller = *controllerIt;
        const bool isWinner = controller->IsPlayerController() == aDidPlayerWin;

        UE_LOG(LogSimpleShooter, Log,
               TEXT("AKillThemAllGameMode::EndGame — notifying %s, isWinner=%s"),
               *controller->GetName(),
               isWinner ? TEXT("true") : TEXT("false"));

        controller->GameHasEnded(controller->GetPawn(), isWinner);
    }
}
