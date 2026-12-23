#include "Components/DamageSystemComponent.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Actor.h"

UDamageSystemComponent::UDamageSystemComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	if(CollisionType == ECollisionType::Sphere)
	{
		USphereComponent* SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
		SphereCollision->SetSphereRadius(CollisionSize);
		CollisionComp = SphereCollision;
	}

	else 
	{
		UBoxComponent* BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
		BoxCollision->SetBoxExtent(FVector(CollisionSize, CollisionSize, CollisionSize), true);
		CollisionComp = BoxCollision;
	}

	CollisionComp->SetCollisionProfileName(TEXT("BlockAll"));
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
}

void UDamageSystemComponent::BeginPlay()
{
	Super::BeginPlay();

	if (CollisionComp != nullptr) CollisionComp->OnComponentHit.AddDynamic(this, &UDamageSystemComponent::HandleComponentHit);
}

void UDamageSystemComponent::HandleComponentHit(
	UPrimitiveComponent* hitComp, 
	AActor* otherActor, 
	UPrimitiveComponent* otherComp, 
	FVector normalImpulse, 
	const FHitResult& hit
) {
	if (mHasHit == true || otherActor == nullptr || otherActor == DamageCauser) return;
	mHasHit = true;

	UE_LOG(LogTemp, Warning, TEXT("on hit call, hit: %s"), *otherActor->GetName());

	AController* controller = DamageCauser ? DamageCauser->GetInstigatorController() : nullptr;
	CauseDamage(otherActor, hit, controller);

	if(CollisionComp != nullptr)
	{
		CollisionComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	OnCompHit.Broadcast();
}

void UDamageSystemComponent::CauseDamage(AActor* otherActor, const FHitResult& hit, AController* controller)
{
	UGameplayStatics::ApplyPointDamage(
		otherActor,
		DirectDamage,
		-hit.Location,
		hit,
		controller,
		DamageCauser,
		UDamageType::StaticClass()
	);

	if(IsExplodable == true) 
	{
		UGameplayStatics::ApplyRadialDamage(
			GetWorld(),
			RadialDamage,
			hit.ImpactPoint,
			ExplosionRadius,
			UDamageType::StaticClass(),
			TArray<AActor*> { DamageCauser },
			DamageCauser,
			controller,
			false
		);
	}
}

void UDamageSystemComponent::SetCollisionSize(float size)
{
	if (CollisionComp == nullptr) return;
	CollisionSize = size;
	
	if (CollisionType == ECollisionType::Box)
	{
		UBoxComponent* BoxCollision = Cast<UBoxComponent>(CollisionComp);
		BoxCollision->SetBoxExtent(FVector(CollisionSize, CollisionSize, CollisionSize), true);
	}

	else if (CollisionType == ECollisionType::Sphere)
	{
		USphereComponent* SphereCollision = Cast<USphereComponent>(CollisionComp);
		SphereCollision->SetSphereRadius(CollisionSize);
	}
}