#include "Actors/ProjectileBase.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Kismet/GameplayStatics.h"

AProjectileBase::AProjectileBase(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	RootComponent = CollisionSphere;

	CollisionSphere->SetSphereRadius(6.0f);
	CollisionSphere->SetCollisionProfileName(TEXT("BlockAll"));
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	ProjectileMesh->SetupAttachment(RootComponent);
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMesh->SetRelativeScale3D(FVector(0.12f, 0.12f, 0.12f));

	ProjectileMove = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMove"));
	ProjectileMove->SetUpdatedComponent(RootComponent);
	ProjectileMove->InitialSpeed = 5000.0f;
	ProjectileMove->MaxSpeed = 5000.0f;
	ProjectileMove->bRotationFollowsVelocity = true;
	ProjectileMove->bShouldBounce = false;
	ProjectileMove->ProjectileGravityScale = 1.0f;

	CollisionSphere->OnComponentHit.AddDynamic(this, &AProjectileBase::OnHitCallback);
}

void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();

	SetLifeSpan(LifeSpan);
}

void AProjectileBase::OnHitCallback(UPrimitiveComponent* hitComp, AActor* otherActor, UPrimitiveComponent* otherComp, FVector normalImpulse, const FHitResult& hit)
{
	if (mHasExploded == true || otherActor == nullptr || otherActor == Shooter) return;
	mHasExploded = true;

	UE_LOG(LogTemp, Warning, TEXT("on hit call, hit: %s"), *otherActor->GetName());

	AController* controller = Shooter ? Shooter->GetInstigatorController() : nullptr;
	CauseDamage(otherActor, hit, controller);

	if (ProjectileMove)
	{
		ProjectileMove->StopMovementImmediately();
		ProjectileMove->SetActive(false);
	}

	if (CollisionSphere)
	{
		CollisionSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	SetLifeSpan(LifeSpanAfterHit);
}

void AProjectileBase::CauseDamage(AActor* otherActor, const FHitResult& hit, AController* controller)
{
	UGameplayStatics::ApplyPointDamage(
		otherActor,
		DirectDamage,
		-hit.Location,
		hit,
		controller,
		Shooter,
		UDamageType::StaticClass()
	);

	// UE_LOG(LogTemp, Warning, TEXT("cause point damage!"));
}