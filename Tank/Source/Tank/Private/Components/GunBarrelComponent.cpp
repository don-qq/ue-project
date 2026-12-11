#include "Components/GunBarrelComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Utils/BasicShapeLoad.h"

UGunBarrelComponent::UGunBarrelComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	GunBarrelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GunBarrelMeshComponent"));
	GunBarrelMesh->SetupAttachment(this);

	GunBarrelMesh->SetRelativeScale3D(FVector(3.0f, 0.5f, 0.5f));
	GunBarrelMesh->SetRelativeLocation(FVector(150.0f, 0.0f, 0.0f));
	GunBarrelMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void UGunBarrelComponent::BeginPlay()
{
	Super::BeginPlay();

	FBasicShapeLoad::LoadRes(GunBarrelMesh, EMeshType::Cube);
	FBasicShapeLoad::LoadRes(GunBarrelMesh, EMatType::White);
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