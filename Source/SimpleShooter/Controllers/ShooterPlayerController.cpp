#include "ShooterPlayerController.h"

#include "TimerManager.h"

// Define the log category declared in ShooterPlayerController.h
DEFINE_LOG_CATEGORY(LogShooterController);

void 
AShooterPlayerController::GameHasEnded(class AActor* aEndGameFocus,
									   bool aIsWinner) {
	Super::GameHasEnded(aEndGameFocus, aIsWinner);

	UE_LOG(LogShooterController, Log,
		   TEXT("%s: GameHasEnded — isWinner=%s"),
		   *GetName(),
		   aIsWinner ? TEXT("true") : TEXT("false"));

	RemoveHUDWidget();
	CreateAndShowGameStateWidget(aIsWinner);

	// Schedule automatic level restart after the result screen has been visible.
	FTimerManager& timerManager = GetWorldTimerManager();
	timerManager.SetTimer(mRestartTimer,
						  this,
						  &APlayerController::RestartLevel,
						  mRestartDelay);
}

void 
AShooterPlayerController::BeginPlay() {
	Super::BeginPlay();

	CreateAndAddHUDWidget();
}

void 
AShooterPlayerController::CreateAndAddHUDWidget() {
	// Invariant: HUD must not exist yet — this is called exactly once from BeginPlay.
	check(mHudWidget == nullptr);

	mHudWidget = CreateWidget(this, mHudWidgetClass);

	if (mHudWidget != nullptr) {
		mHudWidget->AddToViewport();
		UE_LOG(LogShooterController, Log, TEXT("%s: HUD widget added to viewport."), *GetName());
	} else {
		UE_LOG(LogShooterController, Warning,
			   TEXT("%s: CreateAndAddHUDWidget — mHudWidgetClass is not set, HUD will be missing."),
			   *GetName());
	}
}

void 
AShooterPlayerController::RemoveHUDWidget() {
	// Invariant: HUD must exist before removing it — GameHasEnded is only called after BeginPlay.
	check(mHudWidget != nullptr);
	mHudWidget->RemoveFromViewport();

	UE_LOG(LogShooterController, Log, TEXT("%s: HUD widget removed from viewport."), *GetName());
}

void 
AShooterPlayerController::CreateAndShowGameStateWidget(const bool aIsWinner) {
	TSubclassOf<UUserWidget>& widgetClass = aIsWinner ? mWinScreenWidgetClass : mLoseScreenWidgetClass;

	UUserWidget* widget = CreateWidget(this, widgetClass);
	if (widget != nullptr) {
		widget->AddToViewport();
		UE_LOG(LogShooterController, Log,
			   TEXT("%s: Showing %s screen."),
			   *GetName(),
			   aIsWinner ? TEXT("Win") : TEXT("Lose"));
	} else {
		UE_LOG(LogShooterController, Warning,
			   TEXT("%s: CreateAndShowGameStateWidget — widget class not set for %s screen."),
			   *GetName(),
			   aIsWinner ? TEXT("Win") : TEXT("Lose"));
	}
}
