#include "Components/GunBarrelComponent.h"

UGunBarrelComponent::UGunBarrelComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UGunBarrelComponent::BeginPlay()
{
	Super::BeginPlay();

}

void UGunBarrelComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);

	float input = mMouseYInput * PitchSensitivity;
	if(input == 0.0f) return;

	FRotator rot = GetRelativeRotation();
	rot.Pitch += input;
	rot.Pitch = FMath::ClampAngle(rot.Pitch, MinPitch, MaxPitch);
	UE_LOG(LogTemp, Warning, TEXT("[test] gun barrel rot: %f"), rot.Pitch);
	SetRelativeRotation(rot);
}