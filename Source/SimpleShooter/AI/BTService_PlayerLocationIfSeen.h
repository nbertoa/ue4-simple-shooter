#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_PlayerLocationIfSeen.generated.h"

/**
 * Behavior Tree Service that updates the selected Blackboard key with the player pawn
 * only when the AI has direct line of sight to the player.
 *
 * If the player is not visible, the key is cleared — allowing the BT to fall through
 * to a "search last known location" branch. This implements the classic "sight memory" pattern.
 */
UCLASS()
class SIMPLESHOOTER_API UBTService_PlayerLocationIfSeen : public UBTService_BlackboardBase {
	GENERATED_BODY()

public:
	UBTService_PlayerLocationIfSeen();

protected:
	/**
	 * Called each tick while the service's parent node is active.
	 * Sets the Blackboard key to the player pawn if seen, or clears it if not.
	 */
	void TickNode(UBehaviorTreeComponent& aOwnerComp,
				  uint8* aNodeMemory,
				  float aDeltaSeconds) override;
};
