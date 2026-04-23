#include "BTTask_ClearBlackboardValue.h"

#include "BehaviorTree/BlackboardComponent.h"

UBTTask_ClearBlackboardValue::UBTTask_ClearBlackboardValue() {
    NodeName = "Clear Blackboard Value";
}

EBTNodeResult::Type 
UBTTask_ClearBlackboardValue::ExecuteTask(UBehaviorTreeComponent& aOwnerComp,
                                          uint8* aNodeMemory) {
    Super::ExecuteTask(aOwnerComp, aNodeMemory);

    UBlackboardComponent* blackboardComponent = aOwnerComp.GetBlackboardComponent();
    // Invariant: a running Behavior Tree must always have a Blackboard component.
    check(blackboardComponent != nullptr);

    // Clear the key configured in the BT editor — this task is intentionally generic.
    const FName blackboardKey = GetSelectedBlackboardKey();
    blackboardComponent->ClearValue(blackboardKey);

    return EBTNodeResult::Succeeded;
}
