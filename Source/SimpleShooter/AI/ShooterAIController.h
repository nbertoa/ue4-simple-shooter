#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "ShooterAIController.generated.h"

/** Custom log category for the AI controller system. */
DECLARE_LOG_CATEGORY_EXTERN(LogShooterAI, Log, All);

/**
 * AI controller for enemy ShooterCharacters.
 *
 * Responsibilities:
 *   - Runs the Behavior Tree assigned via mAIBehavior.
 *   - Initializes Blackboard keys (PlayerLocation, LastKnownPlayerLocation, StartLocation).
 *   - Keeps the AI focused on the player pawn at all times.
 *   - Exposes IsDead() so KillThemAllGameMode can query enemy state without accessing the pawn directly.
 */
UCLASS()
class SIMPLESHOOTER_API AShooterAIController : public AAIController {
	GENERATED_BODY()	

public:
	/**
	 * Returns true if the controlled ShooterCharacter reports IsDead().
	 * Returns false if the pawn is null (not yet possessed or already destroyed).
	 */
	bool IsDead() const;

protected:
	void BeginPlay() override;

private:
	/** Returns the player pawn at index 0. Crashes in development if no player pawn exists. */
	APawn* GetPlayerPawn() const;

	/** Runs mAIBehavior and initializes Blackboard values if mAIBehavior is set. */
	void InitBehaviorTree();

	/** Writes initial Blackboard key values. Called only after RunBehaviorTree succeeds. */
	void InitBehaviorTreeValues();

	/** Sets the AI focus to the player pawn so the character always faces the player. */
	void SetFocusOnPlayer();

	/** Behavior Tree asset to run for this AI. Set in the derived Blueprint. */
	UPROPERTY(EditAnywhere)
	UBehaviorTree* mAIBehavior = nullptr;
};
