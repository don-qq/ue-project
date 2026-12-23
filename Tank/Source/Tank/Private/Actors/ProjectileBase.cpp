#include "Actors/ProjectileBase.h"
#include "Components/DamageSystemComponent.h"
#include "Components/BasicShapeComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AProjectileBase::AProjectileBase(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryActorTick.bCanEverTick = false;

	DamageComp = CreateDefaultSubobject<UDamageSystemComponent>(TEXT("DamageComp"));

	UPrimitiveComponent* collisionComp = DamageComp->GetCollisionComp();
	if(collisionComp == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("collision comp is null"));
		return;
	}

	RootComponent = collisionComp;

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