#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Gun.generated.h"

/** Custom log category for the Gun system. */
DECLARE_LOG_CATEGORY_EXTERN(LogGun, Log, All);

/**
 * Weapon actor attached to a ShooterCharacter's mesh at the WeaponSocket bone.
 *
 * Shooting is performed via a line trace from the owning controller's view point.
 * On hit, the gun applies point damage, spawns impact effects, and plays audio.
 * The owner (APawn) and the gun itself are excluded from the collision query.
 */
UCLASS()
class SIMPLESHOOTER_API AGun : public AActor {
	GENERATED_BODY()
	
public:	
	AGun();

	void Tick(float aDeltaTime) override;

	/**
	 * Main entry point for firing. Validates the muzzle flash, then runs the
	 * full fire sequence: muzzle VFX/SFX, line trace, impact VFX/SFX, damage.
	 */
	void PullTrigger();

protected:
	void BeginPlay() override;

private:
	/** Creates and attaches Root and Mesh subobjects. Called from constructor. */
	void InitComponents();

	/** Debug helper — draws persistent points at the view origin and hit location. Not called in shipping. */
	void DrawDebugPointsAtPlayerLocationAndHitLocation();

	/** Runs the full fire sequence: muzzle effects, line trace, impact effects, damage. */
	void SpawnMuzzleFlashAndImpactEmitters();

	/**
	 * Applies point damage to the actor that was hit by the line trace.
	 *
	 * @param aHitResult      The result of the line trace containing the hit actor and location.
	 * @param aShotDirection  The normalized direction of the shot (used to orient the impact effect).
	 */
	void DoDamageToHitActor(const FHitResult& aHitResult,
							const FVector& aShotDirection);

	UPROPERTY(VisibleAnywhere)
	USceneComponent* mRoot = nullptr;

	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* mMesh = nullptr;

	/** Particle system spawned at MuzzleFlashSocket on every shot. Required — logs a warning if null. */
	UPROPERTY(EditAnywhere)
	UParticleSystem* mMuzzleFlash = nullptr;

	/** Particle system spawned at the hit location. Optional — logs a warning if null on hit. */
	UPROPERTY(EditAnywhere)
	UParticleSystem* mImpactEffect = nullptr;

	/** Maximum reach of the line trace in world units. */
	UPROPERTY(EditAnywhere)
	float mEndPointMaxRange = 3000.0f;

	/** Damage applied per shot to the hit actor. */
	UPROPERTY(EditAnywhere)
	float mDamage = 10.0f;

	UPROPERTY(EditAnywhere)
	USoundBase* mMuzzleSound = nullptr;

	UPROPERTY(EditAnywhere)
	USoundBase* mImpactSound = nullptr;
};
