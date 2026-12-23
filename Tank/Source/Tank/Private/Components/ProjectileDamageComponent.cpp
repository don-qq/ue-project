#include "Components/ProjectileDamageComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Actor.h"
#include "Utils/DebugTool.h"

UProjectileDamageComponent::UProjectileDamageComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{

}

void UProjectileDamageComponent::BeginPlay()
{
	Super::BeginPlay();


}

void UProjectileDamageComponent::CauseDamage(AActor* otherActor, const FHitResult& hit, class AController* controller)
{
	if (mHasHit == true || otherActor == nullptr || otherActor == DamageCauser) return;
	mHasHit = true;

	FDebugTool::Print(TEXT("on hit call, hit: %s"), *otherActor->GetName());

	UGameplayStatics::ApplyPointDamage(
		otherActor,
		DirectDamage,
		-hit.Location,
		hit,
		controller,
		DamageCauser,
		UDamageType::StaticClass()
	);

	if (IsExplodable == true)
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

	if (CollisionComp != nullptr)
	{
		CollisionComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}
