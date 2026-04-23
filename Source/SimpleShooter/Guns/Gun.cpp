#include "Gun.h"

#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"

// Define the log category declared in Gun.h
DEFINE_LOG_CATEGORY(LogGun);

AGun::AGun() {
 	PrimaryActorTick.bCanEverTick = true;
	
	InitComponents();
}

void 
AGun::BeginPlay() {
	Super::BeginPlay();
}

void
AGun::PullTrigger() {
	// Guard: muzzle flash must be set in the Blueprint — warn and abort if missing.
	if (mMuzzleFlash == nullptr) {
		UE_LOG(LogGun, Warning,
			   TEXT("%s: PullTrigger aborted — mMuzzleFlash is not set."),
			   *GetName());
		return;
	}

	SpawnMuzzleFlashAndImpactEmitters();
}

void 
AGun::Tick(float aDeltaTime) {
	Super::Tick(aDeltaTime);
}

void 
AGun::InitComponents() {
	// Invariant: components must not exist before initialization.
	check(mRoot == nullptr);
	mRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(mRoot);

	check(mMesh == nullptr);
	mMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	mMesh->SetupAttachment(mRoot);
}

void 
AGun::DrawDebugPointsAtPlayerLocationAndHitLocation() {
	APawn* owner = Cast<APawn>(GetOwner());
	if (owner == nullptr) {
		return;
	}

	AController* ownerController = owner->GetController();
	if (ownerController == nullptr) {
		return;
	}

	FVector location;
	FRotator rotation;
	ownerController->GetPlayerViewPoint(location, rotation);

	const FVector endPoint = location + rotation.Vector() * mEndPointMaxRange;

	const float pointSize = 20.0f;
	const FColor pointColor = FColor::Purple;

	DrawDebugPoint(GetWorld(), location, pointSize, pointColor, true);

	FHitResult hitResult;
	const ECollisionChannel collisionChannel = ECollisionChannel::ECC_GameTraceChannel1;
	const bool success = GetWorld()->LineTraceSingleByChannel(hitResult,
															  location,
															  endPoint,
															  collisionChannel);
	if (success) {
		DrawDebugPoint(GetWorld(), hitResult.Location, pointSize, pointColor, true);
	}
}

void 
AGun::SpawnMuzzleFlashAndImpactEmitters() {
	APawn* owner = Cast<APawn>(GetOwner());
	if (owner == nullptr) {
		UE_LOG(LogGun, Warning, TEXT("%s: SpawnMuzzleFlashAndImpactEmitters — owner is not a Pawn."), *GetName());
		return;
	}

	AController* ownerController = owner->GetController();
	if (ownerController == nullptr) {
		UE_LOG(LogGun, Warning, TEXT("%s: SpawnMuzzleFlashAndImpactEmitters — owner has no controller."), *GetName());
		return;
	}

	// Spawn muzzle VFX and SFX at the socket regardless of whether the trace hits anything.
	UGameplayStatics::SpawnEmitterAttached(mMuzzleFlash, mMesh, TEXT("MuzzleFlashSocket"));
	UGameplayStatics::SpawnSoundAttached(mMuzzleSound, mMesh, TEXT("MuzzleFlashSocket"));

	FVector location;
	FRotator rotation;
	ownerController->GetPlayerViewPoint(location, rotation);

	const FVector endPoint = location + rotation.Vector() * mEndPointMaxRange;

	// Exclude gun and owner so the trace does not self-hit.
	FCollisionQueryParams collisionQueryParams;
	collisionQueryParams.AddIgnoredActor(this);
	collisionQueryParams.AddIgnoredActor(GetOwner());

	FHitResult hitResult;
	const ECollisionChannel collisionChannel = ECollisionChannel::ECC_GameTraceChannel1;
	const bool success = GetWorld()->LineTraceSingleByChannel(hitResult,
															  location,
															  endPoint,
															  collisionChannel,
															  collisionQueryParams);
	if (success) {
		if (mImpactEffect == nullptr) {
			UE_LOG(LogGun, Warning,
				   TEXT("%s: Hit registered on %s but mImpactEffect is not set."),
				   *GetName(),
				   *GetOwner()->GetName());
		} else {
			// Shot direction is inverted rotation vector (pointing back toward the shooter).
			const FVector shotDirection = -rotation.Vector();

			UGameplayStatics::SpawnEmitterAtLocation(GetWorld(),
													 mImpactEffect,
													 hitResult.Location,
													 shotDirection.Rotation());
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), mImpactSound, hitResult.Location);

			DoDamageToHitActor(hitResult, shotDirection);
		}
	}
}

void 
AGun::DoDamageToHitActor(const FHitResult& aHitResult,
						 const FVector& aShotDirection) {
	APawn* owner = Cast<APawn>(GetOwner());
	// Invariants: owner and its controller must exist — gun cannot fire without them.
	check(owner != nullptr);

	AController* ownerController = owner->GetController();
	check(ownerController != nullptr);

	AActor* hitActor = aHitResult.GetActor();
	if (hitActor == nullptr) {
		return;
	}

	UE_LOG(LogGun, Log,
		   TEXT("%s: Applying %.1f damage to %s"),
		   *GetName(), mDamage, *hitActor->GetName());

	const FPointDamageEvent pointDamageEvent(mDamage, aHitResult, aShotDirection, nullptr);

	hitActor->TakeDamage(mDamage, pointDamageEvent, ownerController, this);
}
