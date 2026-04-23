#include "ShooterAIController.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "SimpleShooter/Characters/ShooterCharacter.h"

// Define the log category declared in ShooterAIController.h
DEFINE_LOG_CATEGORY(LogShooterAI);

bool 
AShooterAIController::IsDead() const {
	AShooterCharacter* controlledCharacter = Cast<AShooterCharacter>(GetPawn());

	// If the pawn is null (destroyed or not yet possessed), treat the AI as dead.
	return controlledCharacter != nullptr && controlledCharacter->IsDead();
}

void 
AShooterAIController::BeginPlay() {
	Super::BeginPlay();

	InitBehaviorTree();
	SetFocusOnPlayer();

	UE_LOG(LogShooterAI, Log,
		   TEXT("%s: BeginPlay complete — BehaviorTree=%s"),
		   *GetName(),
		   mAIBehavior ? *mAIBehavior->GetName() : TEXT("null"));
}

APawn* 
AShooterAIController::GetPlayerPawn() const {
	APawn* playerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	// Invariant: a valid player pawn must always exist during AI controller lifetime.
	check(playerPawn != nullptr);

	return playerPawn;
}

void 
AShooterAIController::InitBehaviorTree() {
	if (mAIBehavior != nullptr) {
		RunBehaviorTree(mAIBehavior);
		InitBehaviorTreeValues();
	} else {
		UE_LOG(LogShooterAI, Warning,
			   TEXT("%s: mAIBehavior is not set — AI will not run any behavior."),
			   *GetName());
	}
}

void 
AShooterAIController::InitBehaviorTreeValues() {
	check(mAIBehavior != nullptr);

	UBlackboardComponent* blackboardComponent = GetBlackboardComponent();
	check(blackboardComponent != nullptr);

	APawn* playerPawn = GetPlayerPawn();
	const FVector playerLocation = playerPawn->GetActorLocation();

	// Seed both location keys with the real player position so the AI never starts
	// with a stale (0,0,0) value on the first Behavior Tree evaluation.
	blackboardComponent->SetValueAsVector(TEXT("PlayerLocation"), playerLocation);
	blackboardComponent->SetValueAsVector(TEXT("LastKnownPlayerLocation"), playerLocation);

	const FVector selfLocation = GetPawn()->GetActorLocation();
	blackboardComponent->SetValueAsVector(TEXT("StartLocation"), selfLocation);

	UE_LOG(LogShooterAI, Log,
		   TEXT("%s: Blackboard initialized — PlayerLocation=%s, StartLocation=%s"),
		   *GetName(),
		   *playerLocation.ToString(),
		   *selfLocation.ToString());
}

void 
AShooterAIController::SetFocusOnPlayer() {
	SetFocus(GetPlayerPawn());
}
