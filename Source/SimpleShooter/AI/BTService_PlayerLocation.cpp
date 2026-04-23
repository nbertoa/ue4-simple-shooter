#include "BTService_PlayerLocation.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

UBTService_PlayerLocation::UBTService_PlayerLocation() {
	NodeName = "Update Player Location";
}

void 
UBTService_PlayerLocation::TickNode(UBehaviorTreeComponent& aOwnerComp,
									uint8* aNodeMemory,
									float aDeltaSeconds) {
	Super::TickNode(aOwnerComp, aNodeMemory, aDeltaSeconds);

	APawn* playerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (playerPawn == nullptr) {
		return;
	}

	UBlackboardComponent* blackboardComponent = aOwnerComp.GetBlackboardComponent();
	if (blackboardComponent == nullptr) {
		return;
	}

	// Write the current player position unconditionally — no LOS check.
	const FVector playerLocation = playerPawn->GetActorLocation();
	blackboardComponent->SetValueAsVector(GetSelectedBlackboardKey(), playerLocation);
}
