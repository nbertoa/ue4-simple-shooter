#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_Shoot.generated.h"

/**
 * Behavior Tree Task that triggers a single shot from the AI-controlled ShooterCharacter.
 *
 * Retrieves the AI controller's pawn, casts it to AShooterCharacter, and calls Shoot().
 * Returns Failed if the pawn is missing or is not a ShooterCharacter.
 */
UCLASS()
class SIMPLESHOOTER_API UBTTask_Shoot : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_Shoot();

protected:
	/**
	 * Calls AShooterCharacter::Shoot on the AI's controlled pawn.
	 *
	 * @return   Succeeded if the shot was fired; Failed if the pawn or cast is invalid.
	 */
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& aOwnerComp,
									uint8* aNodeMemory) override;
};
