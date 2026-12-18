#include "Components/GunBarrelComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Actors/TankShell.h"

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

	if (ShellClass == nullptr) ShellClass = ATankShell::StaticClass();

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

void UGunBarrelComponent::TurnTo(FRotator target, float deltaTime)
{
	FRotator rot = GetRelativeRotation();
	float diffPitch = FMath::FindDeltaAngleDegrees(rot.Pitch, target.Pitch);
	float speed = diffPitch / deltaTime;
	if (FMath::Abs(speed) > MaxTurnSpeed)
	{
		float deltaPitch = MaxTurnSpeed * deltaTime;
		if (speed > 0) rot.Pitch += deltaPitch;
		else rot.Pitch -= deltaPitch;
	}

	else rot.Pitch = target.Pitch;

	rot.Pitch = FMath::ClampAngle(rot.Pitch, MinPitch, MaxPitch);
	SetRelativeRotation(rot);
}

void UGunBarrelComponent::ShootShell()
{
	FVector muzzlePos = GetComponentLocation() + GetForwardVector() * 300.0f;
	FRotator muzzleRot = GetComponentRotation();

	ATankShell* shell = GetWorld()->SpawnActor<ATankShell>(ShellClass, muzzlePos, muzzleRot);
	if(shell) shell->SetShooter(this->GetOwner());

	UE_LOG(LogTemp, Warning, TEXT("shoot shell!"));
}