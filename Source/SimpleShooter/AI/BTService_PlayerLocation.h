#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_PlayerLocation.generated.h"

/**
 * Behavior Tree Service that writes the player pawn's world location
 * to the selected Blackboard key every service tick.
 *
 * This gives the AI unconditional awareness of the player's position —
 * use BTService_PlayerLocationIfSeen when line-of-sight gating is required.
 */
UCLASS()
class SIMPLESHOOTER_API UBTService_PlayerLocation : public UBTService_BlackboardBase {
	GENERATED_BODY()
	
public:
	UBTService_PlayerLocation();

protected:
	/**
	 * Called each time the service ticks while its parent node is active.
	 * Writes the player location to the Blackboard key selected in the editor.
	 */
	void TickNode(UBehaviorTreeComponent& aOwnerComp, 
				  uint8* aNodeMemory, 
				  float aDeltaSeconds) override;
};
