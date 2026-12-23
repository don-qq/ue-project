#include "Components/TankDamageComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Utils/DebugTool.h"
#include "Engine/StaticMeshActor.h"

UTankDamageComponent::UTankDamageComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryComponentTick.bCanEverTick = true;


}

void UTankDamageComponent::BeginPlay()
{
	Super::BeginPlay();

}

void UTankDamageComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);

	mImpactTimer -= deltaTime;
}

void UTankDamageComponent::CauseDamage(AActor* otherActor, const FHitResult& hit, AController* controller)
{
	if(otherActor != nullptr && otherActor->IsA<AStaticMeshActor>()) return;

	if(mImpactTimer > 0.0f || otherActor == nullptr || otherActor == DamageCauser) return;
	mImpactTimer = ImpactCooldown;

	FDebugTool::Print(TEXT("on hit call, impact %s"), *otherActor->GetName());

	UGameplayStatics::ApplyPointDamage(
		otherActor,
		ImpactDamage,
		-hit.Location,
		hit,
		controller,
		DamageCauser,
		UDamageType::StaticClass()
	);
}