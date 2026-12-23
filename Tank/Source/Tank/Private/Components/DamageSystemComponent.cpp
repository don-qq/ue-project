#include "Components/DamageSystemComponent.h"
#include "GameFramework/Actor.h"

UDamageSystemComponent::UDamageSystemComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryComponentTick.bCanEverTick = false;

}

void UDamageSystemComponent::BeginPlay()
{
	Super::BeginPlay();

	if(CollisionComp != nullptr) 
	{
		CollisionComp->OnComponentHit.AddDynamic(this, &UDamageSystemComponent::HandleComponentHit);
	}
}

void UDamageSystemComponent::HandleComponentHit(
	UPrimitiveComponent* hitComp, 
	AActor* otherActor, 
	UPrimitiveComponent* otherComp, 
	FVector normalImpulse, 
	const FHitResult& hit
) {
	AController* controller = DamageCauser ? DamageCauser->GetInstigatorController() : nullptr;
	CauseDamage(otherActor, hit, controller);

	OnCompHit.Broadcast();
}