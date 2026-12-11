#include "Components/TurretComponent.h"
#include "Actors/TankChassis.h"
#include "Components/StaticMeshComponent.h"
#include "Utils/BasicShapeLoad.h"

UTurretComponent::UTurretComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UTurretComponent::RotationCompensation(float input)
{
	if (input == 0.0f) return;

	RotateYaw(-input);
}

void UTurretComponent::BeginPlay()
{
	Super::BeginPlay();

}

void UTurretComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);

	float input = mMouseXInput * YawSensitivity;
	if(input == 0.0f) return;

	RotateYaw(input);
}

void UTurretComponent::RotateYaw(float yaw)
{
	FRotator rot = GetRelativeRotation();
	rot.Yaw += yaw;
	SetRelativeRotation(rot);
}