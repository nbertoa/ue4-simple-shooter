#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_ClearBlackboardValue.generated.h"

/**
 * Generic Behavior Tree Task that clears the selected Blackboard key.
 *
 * This is intentionally key-agnostic — the key to clear is configured per-node
 * in the Behavior Tree editor, making this task reusable across any BT in the project.
 */
UCLASS()
class SIMPLESHOOTER_API UBTTask_ClearBlackboardValue : public UBTTask_BlackboardBase { 
	GENERATED_BODY()

public:
	UBTTask_ClearBlackboardValue();

protected:
	/**
	 * Clears the Blackboard key selected in the editor and returns Succeeded.
	 * Crashes in development if the Blackboard component is unexpectedly null.
	 */
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& aOwnerComp, 
									uint8* aNodeMemory) override;
};
