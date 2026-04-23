#include "BTTask_Shoot.h"

#include "AIController.h"
#include "SimpleShooter/Characters/ShooterCharacter.h"

UBTTask_Shoot::UBTTask_Shoot() {
    NodeName = "Shoot";
}

EBTNodeResult::Type
UBTTask_Shoot::ExecuteTask(UBehaviorTreeComponent& aOwnerComp,
                           uint8* aNodeMemory) {
    Super::ExecuteTask(aOwnerComp, aNodeMemory);

    AAIController* aiController = aOwnerComp.GetAIOwner();
    if (aiController == nullptr) {
        return EBTNodeResult::Failed;
    }

    // Cast to ShooterCharacter — only this class has the Shoot() interface.
    AShooterCharacter* shooterCharacter = Cast<AShooterCharacter>(aiController->GetPawn());
    if (shooterCharacter == nullptr) {
        return EBTNodeResult::Failed;
    }

    shooterCharacter->Shoot();

    return EBTNodeResult::Succeeded;
}
