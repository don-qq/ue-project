#include "Actors/ProjectileBase.h"
#include "Components/ProjectileDamageComponent.h"
#include "Components/BasicShapeComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"

AProjectileBase::AProjectileBase(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	RootComponent = CollisionSphere;
	CollisionSphere->SetSphereRadius(SphereRadius);
	CollisionSphere->SetCollisionProfileName("BlockAllDynamic");
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	DamageComp = CreateDefaultSubobject<UProjectileDamageComponent>(TEXT("DamageComp"));
	DamageComp->SetCollision(CollisionSphere);

	BasicShapeComp = CreateDefaultSubobject<UBasicShapeComponent>(TEXT("BasicShapeComp"));
	BasicShapeComp->SetupAttachment(RootComponent);
	BasicShapeComp->SetCollisionEnable(false);
	BasicShapeComp->SetMeshType(EMeshType::Sphere);
	BasicShapeComp->SetRelativeScale3D(FVector(0.20f, 0.20f, 0.20f));

	ProjectileMove = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMove"));
	ProjectileMove->SetUpdatedComponent(RootComponent);
	ProjectileMove->InitialSpeed = 5000.0f;
	ProjectileMove->MaxSpeed = 5000.0f;
	ProjectileMove->bRotationFollowsVelocity = true;
	ProjectileMove->bShouldBounce = false;
	ProjectileMove->ProjectileGravityScale = 1.0f;
}

void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();

	if(DamageComp != nullptr) DamageComp->OnCompHit.AddDynamic(this, &AProjectileBase::HandleCompHit);

	SetLifeSpan(LifeSpan);
}

void AProjectileBase::HandleCompHit()
{
	OnCompHit();
}

void AProjectileBase::OnCompHit()
{
	if (ProjectileMove)
	{
		ProjectileMove->StopMovementImmediately();
		ProjectileMove->SetActive(false);
	}

	SetLifeSpan(LifeSpanAfterHit);
}

void AProjectileBase::SetShooter(AActor* shooter)
{
	if(DamageComp != nullptr)
	{
		DamageComp->SetDamageCauser(shooter);
	}
}