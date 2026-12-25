#include "Components/RecoilRespondComponent.h"
#include "Components/SceneComponent.h"

URecoilRespondComponent::URecoilRespondComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryComponentTick.bCanEverTick = true;
}

void URecoilRespondComponent::BeginPlay()
{
	Super::BeginPlay();
}

void URecoilRespondComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);
}

void URecoilRespondComponent::RecoilRespond(const FRotator& direction, float recoil) {}