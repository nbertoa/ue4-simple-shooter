#include "ShooterCharacter.h"

#include "Components/CapsuleComponent.h"
#include "SimpleShooter/Guns/Gun.h"
#include "SimpleShooter/SimpleShooter.h"
#include "SimpleShooter/SimpleShooterGameModeBase.h"

AShooterCharacter::AShooterCharacter() {
 	PrimaryActorTick.bCanEverTick = true;
}

void 
AShooterCharacter::BeginPlay() {
	Super::BeginPlay();

	InitGun();
	InitHealth();

	UE_LOG(LogSimpleShooter, Log,
		   TEXT("%s: BeginPlay complete — Health=%.1f, Gun=%s"),
		   *GetName(),
		   mCurrentHealth,
		   mGun ? *mGun->GetName() : TEXT("null"));
}

void 
AShooterCharacter::Tick(float aDeltaTime) {
	Super::Tick(aDeltaTime);
}

void 
AShooterCharacter::SetupPlayerInputComponent(UInputComponent* aPlayerInputComponent) {
	Super::SetupPlayerInputComponent(aPlayerInputComponent);

	// Legacy input system bindings (UE 4.25 — pre-Enhanced Input).
	aPlayerInputComponent->BindAction(TEXT("Jump"),
									  EInputEvent::IE_Pressed,
									  this,
									  &ACharacter::Jump);

	aPlayerInputComponent->BindAction(TEXT("Shoot"),
									  EInputEvent::IE_Pressed,
									  this,
									  &AShooterCharacter::Shoot);

	aPlayerInputComponent->BindAxis(TEXT("MoveForward"),
									this,
									&AShooterCharacter::MoveForward);

	aPlayerInputComponent->BindAxis(TEXT("MoveRight"),
									this,
									&AShooterCharacter::MoveRight);

	aPlayerInputComponent->BindAxis(TEXT("LookUp"),
									this,
									&APawn::AddControllerPitchInput);

	aPlayerInputComponent->BindAxis(TEXT("LookRight"),
									this,
									&APawn::AddControllerYawInput);
}

void 
AShooterCharacter::MoveForward(const float aValue) {
	AddMovementInput(GetActorForwardVector() * aValue);
}

void 
AShooterCharacter::MoveRight(const float aValue) {
	AddMovementInput(GetActorRightVector() * aValue);
}

float 
AShooterCharacter::TakeDamage(float aDamageAmount,
							  struct FDamageEvent const& aDamageEvent,
							  class AController* aEventInstigator,
							  AActor* aDamageCauser) {
	// Clamp damage so health never goes below zero.
	const float damageToApply = FMath::Min(mCurrentHealth,
										   Super::TakeDamage(aDamageAmount,
															 aDamageEvent,
															 aEventInstigator,
															 aDamageCauser));
	mCurrentHealth -= damageToApply;

	UE_LOG(LogSimpleShooter, Log,
		   TEXT("%s: TakeDamage — Applied=%.1f, RemainingHealth=%.1f"),
		   *GetName(), damageToApply, mCurrentHealth);

	ProcessDeath();

	return damageToApply;
}

bool 
AShooterCharacter::IsDead() const {
	return mCurrentHealth <= 0.0f;
}

float 
AShooterCharacter::GetHealthPercentage() const {
	return mCurrentHealth / mMaxHealth;
}

void
AShooterCharacter::Shoot() {
	// Invariant: gun must exist before shooting. Spawned in BeginPlay.
	check(mGun != nullptr);
	mGun->PullTrigger();
}

void 
AShooterCharacter::InitGun() {
	// Invariant: gun must not exist yet — InitGun is only called once from BeginPlay.
	check(mGun == nullptr);

	mGun = GetWorld()->SpawnActor<AGun>(mGunClass);

	// Hide the skeletal weapon bone so the mesh does not clip through the spawned gun actor.
	GetMesh()->HideBoneByName(TEXT("weapon_r"), EPhysBodyOp::PBO_None);

	mGun->AttachToComponent(GetMesh(),
							FAttachmentTransformRules::KeepRelativeTransform,
							TEXT("WeaponSocket"));

	mGun->SetOwner(this);
}

void
AShooterCharacter::InitHealth() {
	mCurrentHealth = mMaxHealth;
}

void 
AShooterCharacter::ProcessDeath() {
	if (IsDead() == false) {
		return;
	}

	UE_LOG(LogSimpleShooter, Log, TEXT("%s: ProcessDeath — notifying game mode."), *GetName());

	// Notify the game mode before detaching the controller so it can still cast it.
	ASimpleShooterGameModeBase* gameMode = GetWorld()->GetAuthGameMode<ASimpleShooterGameModeBase>();
	if (gameMode != nullptr) {
		gameMode->PawnKilled(this);
	}

	// Detach controller so the pawn is no longer player/AI controlled.
	DetachFromControllerPendingDestroy();

	// Disable capsule collision so the corpse does not block other characters.
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
