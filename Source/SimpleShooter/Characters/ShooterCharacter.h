#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ShooterCharacter.generated.h"

class AGun;

/**
 * Base character class shared by the player and AI-controlled enemies.
 * Manages health, the equipped gun, movement input, and death processing.
 *
 * Gun lifecycle: spawned from mGunClass in BeginPlay, attached to the mesh
 * at the "WeaponSocket" bone, and owned by this character.
 */
UCLASS()
class SIMPLESHOOTER_API AShooterCharacter : public ACharacter {
	GENERATED_BODY()

public:
	AShooterCharacter();

protected:
	void BeginPlay() override;

public:	
	void Tick(float aDeltaTime) override;

	void SetupPlayerInputComponent(UInputComponent* aPlayerInputComponent) override;

	/** Applies directional movement along the actor's forward axis. */
	void MoveForward(const float aValue);

	/** Applies directional movement along the actor's right axis. */
	void MoveRight(const float aValue);

	/**
	 * Handles incoming damage, reduces health, and triggers death if health reaches zero.
	 * Clamps damage so health never goes below zero.
	 *
	 * @return   The actual damage applied after clamping.
	 */
	float TakeDamage(float aDamageAmount,
					 struct FDamageEvent const& aDamageEvent,
					 class AController* aEventInstigator,
					 AActor* aDamageCauser) override;

	/** Returns true if current health is at or below zero. Exposed as a BlueprintPure node for HUD binding. */
	UFUNCTION(BlueprintPure)
	bool IsDead() const;

	/** Returns health as a 0..1 ratio for progress bar widgets. Exposed as a BlueprintPure node. */
	UFUNCTION(BlueprintPure)
	float GetHealthPercentage() const;

	/** Delegates the shoot action to the equipped gun. Called by input binding and by BTTask_Shoot. */
	void Shoot();
	
private:
	/** Spawns the gun from mGunClass, hides the skeletal weapon bone, and attaches it to WeaponSocket. */
	void InitGun();

	/** Sets mCurrentHealth to mMaxHealth at match start. */
	void InitHealth();

	/**
	 * Called when health reaches zero. Notifies the game mode, detaches the controller,
	 * and disables capsule collision so the corpse does not block movement.
	 */
	void ProcessDeath();

	/** Blueprint class to spawn as this character's weapon. Set in the derived Blueprint. */
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AGun> mGunClass;

	/** The live gun instance, spawned in BeginPlay. Not editable — set programmatically. */
	UPROPERTY()
	AGun* mGun = nullptr;

	/** Maximum health value. Designer-tunable in the derived Blueprint. */
	UPROPERTY(EditDefaultsOnly)
	float mMaxHealth = 100.0f;

	/** Current health. Read-only in the editor — driven entirely by TakeDamage. */
	UPROPERTY(VisibleAnywhere)
	float mCurrentHealth = 0.0f;
};
