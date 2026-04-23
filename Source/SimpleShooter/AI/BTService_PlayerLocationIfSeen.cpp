#include "BTService_PlayerLocationIfSeen.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

UBTService_PlayerLocationIfSeen::UBTService_PlayerLocationIfSeen() {
    NodeName = "Update Player Location If Seen";
}

void
UBTService_PlayerLocationIfSeen::TickNode(UBehaviorTreeComponent& aOwnerComp,
										  uint8* aNodeMemory,
										  float aDeltaSeconds) {
	Super::TickNode(aOwnerComp, aNodeMemory, aDeltaSeconds);

	APawn* playerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (playerPawn == nullptr) {
		return;
	}

	AAIController* aiController = aOwnerComp.GetAIOwner();
	if (aiController == nullptr) {
		return;
	}

	UBlackboardComponent* blackboardComponent = aOwnerComp.GetBlackboardComponent();
	if (blackboardComponent == nullptr) {
		return;
	}

	if (aiController->LineOfSightTo(playerPawn)) {
		// Player is visible — store the pawn object so BT decorators can react to it.
		blackboardComponent->SetValueAsObject(GetSelectedBlackboardKey(), playerPawn);
	} else {
		// Player left sight — clear the key so the BT falls through to the search branch.
		blackboardComponent->ClearValue(GetSelectedBlackboardKey());
	}
}
