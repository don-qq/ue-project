#include "Components/GunBarrelComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Actors/TankShell.h"
#include "../TankPlayerController.h"
#include "Utils/VectorTool.h"
#include "Utils/DebugTool.h"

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

	if (ShellClass == nullptr)
	{
		ShellClass = FLoadHelper::LoadBlueprintClass<ATankShell>(TEXT("/Game/B_TankShell4.B_TankShell4_C"));
		if(ShellClass == nullptr)
		{
			ShellClass = ATankShell::StaticClass();
		}
	}

	APawn* pawn = Cast<APawn>(GetOwner());
	if (pawn != nullptr)
	{
		TankController = Cast<ATankPlayerController>(pawn->GetController());
	}

	FBasicShapeLoad::LoadRes(GunBarrelMesh, EMeshType::Cube);
	FBasicShapeLoad::LoadRes(GunBarrelMesh, EMatType::White);
}

void UGunBarrelComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);

	float input = mMouseYInput * PitchSensitivity;
	if(input != 0.0f) 
	{
		FRotator rot = GetRelativeRotation();
		rot.Pitch += input;
		rot.Pitch = FMath::ClampAngle(rot.Pitch, MinPitch, MaxPitch);
		SetRelativeRotation(rot);
	}

	mShootShellTimer -= deltaTime;
	if (TankController != nullptr)
	{
		if (mShootShellTimer <= 0)
		{
			TankController->SetCrosshairActive(true);
		}

		else
		{
			TankController->SetCrosshairActive(false);
		}

		float progress = 1 - mShootShellTimer / ShootShellCooldown;
		if(progress >= 1.0f) progress = 0.0f;
		TankController->SetFillProgress(progress);
	}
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
	if(mShootShellTimer > 0) return;
	mShootShellTimer = ShootShellCooldown;

	FVector muzzlePos = GetComponentLocation() + GetForwardVector() * 300.0f;
	FRotator muzzleRot = GetComponentRotation();

	ATankShell* shell = GetWorld()->SpawnActor<ATankShell>(ShellClass, muzzlePos, muzzleRot);
	if(shell != nullptr) shell->SetShooter(this->GetOwner());

	FTransform transform;
	FVectorTool::GetRelativeTransformToRoot(GunBarrelMesh, transform);
	OnShellShoot.Broadcast(transform.Rotator(), 600.0f);
}

void UGunBarrelComponent::ShowMeshLineStroke(bool show)
{
	GunBarrelMesh->SetCustomDepthStencilValue(1);
	GunBarrelMesh->SetRenderCustomDepth(show);
}