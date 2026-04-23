#pragma once

#include "CoreMinimal.h"
#include "SimpleShooterGameModeBase.h"
#include "KillThemAllGameMode.generated.h"

/**
 * Game mode where the player wins by eliminating all enemies,
 * and loses if the player pawn is killed.
 *
 * Win condition:  all AShooterAIControllers report IsDead() == true.
 * Lose condition: the killed pawn is controlled by a APlayerController.
 */
UCLASS()
class SIMPLESHOOTER_API AKillThemAllGameMode : public ASimpleShooterGameModeBase {
	GENERATED_BODY()
	
public:
	/**
	 * Entry point called by AShooterCharacter::ProcessDeath whenever any pawn dies.
	 * Evaluates win and lose conditions and calls EndGame accordingly.
	 *
	 * @param aKilledPawn   The pawn that just died. Must not be null.
	 */
	void PawnKilled(APawn* aKilledPawn) override;

private:
	/**
	 * Broadcasts the match result to all controllers in the world.
	 * Each controller receives GameHasEnded with the correct winner flag.
	 *
	 * @param aDidPlayerWin   True if the player won; false if enemies won.
	 */
	void EndGame(const bool aDidPlayerWin);
};
