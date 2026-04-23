#pragma once

#include "Blueprint/UserWidget.h"
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ShooterPlayerController.generated.h"

/** Custom log category for the player controller system. */
DECLARE_LOG_CATEGORY_EXTERN(LogShooterController, Log, All);

/**
 * Player controller responsible for the full HUD lifecycle and end-game screen management.
 *
 * Flow:
 *   BeginPlay         → CreateAndAddHUDWidget (shows health bar and crosshair)
 *   GameHasEnded      → RemoveHUDWidget → CreateAndShowGameStateWidget → start restart timer
 *   mRestartDelay sec → RestartLevel
 */
UCLASS()
class SIMPLESHOOTER_API AShooterPlayerController : public APlayerController {
	GENERATED_BODY()

public:
	/**
	 * Called by AKillThemAllGameMode::EndGame when the match concludes.
	 * Removes the HUD, displays the win or lose screen, and schedules a level restart.
	 *
	 * @param aEndGameFocus   The actor to focus the camera on (can be null).
	 * @param aIsWinner       True if this player won the match.
	 */
	void GameHasEnded(class AActor* aEndGameFocus = nullptr, 
					  bool aIsWinner = false) override;

protected:
	void BeginPlay() override;

private:
	/** Creates and adds the HUD widget to the viewport. Called once in BeginPlay. */
	void CreateAndAddHUDWidget();

	/** Removes the HUD widget from the viewport. Called before showing win/lose screen. */
	void RemoveHUDWidget();

	/**
	 * Instantiates and displays the win or lose screen widget based on match outcome.
	 *
	 * @param aIsWinner   If true, shows mWinScreenWidgetClass; otherwise mLoseScreenWidgetClass.
	 */
	void CreateAndShowGameStateWidget(const bool aIsWinner);

	/** Widget class displayed when the player wins. Set in the derived Blueprint. */
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> mWinScreenWidgetClass;

	/** Widget class displayed when the player loses. Set in the derived Blueprint. */
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> mLoseScreenWidgetClass;

	/** Widget class for the in-game HUD (health bar, crosshair, etc.). Set in the derived Blueprint. */
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> mHudWidgetClass;

	/** Live HUD widget instance, kept as a reference so it can be removed on game end. */
	UPROPERTY()
	UUserWidget* mHudWidget = nullptr;

	/** Seconds to wait after showing the win/lose screen before restarting the level. */
	UPROPERTY(EditAnywhere)
	float mRestartDelay = 3.0f;

	/** Timer handle for the delayed RestartLevel call. */
	FTimerHandle mRestartTimer;
};
