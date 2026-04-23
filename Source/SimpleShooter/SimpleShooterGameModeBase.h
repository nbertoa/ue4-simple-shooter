#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SimpleShooterGameModeBase.generated.h"

/**
 * Base game mode for SimpleShooter.
 * Defines the PawnKilled contract that all derived game modes must implement.
 * This class intentionally has no win/lose logic — subclasses decide what
 * "a pawn dying" means in the context of their specific rules.
 */
UCLASS()
class SIMPLESHOOTER_API ASimpleShooterGameModeBase : public AGameModeBase {
	GENERATED_BODY()

public:
	/**
	 * Called by AShooterCharacter::ProcessDeath when any pawn dies.
	 * Override in subclasses to implement match-ending logic.
	 *
	 * @param aKilledPawn   The pawn that just died. Never null at the call site.
	 */
	virtual void PawnKilled(APawn* aKilledPawn);
};
