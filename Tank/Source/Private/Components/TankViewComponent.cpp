#include "Components/TankViewComponent.h"

UTankViewComponent::UTankViewComponent()
: Super()
{}

void UTankViewComponent::BeginPlay()
{
	Super::BeginPlay();


}

void UTankViewComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);


}

void UTankViewComponent::RotationCompensation(float yaw, float pitch)
{
	if(yaw == 0.0f && pitch == 0.0f) return;

	Rotate(-yaw, -pitch);
}

