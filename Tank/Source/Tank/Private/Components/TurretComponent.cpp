#include "Components/TurretComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Components/TankRecoilComponent.h"
#include "Utils/DebugTool.h"

UTurretComponent::UTurretComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMeshComponent"));
	TurretMesh->SetupAttachment(this);

	TurretMesh->SetRelativeScale3D(FVector(2.5f, 2.5f, 0.9f));
	TurretMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 45.0f));
	TurretMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	TurretRecoilComp = CreateDefaultSubobject<UTankRecoilComponent>(TEXT("TankRecoilComponent"));
	TurretRecoilComp->BindComponent(TurretMesh);
	TurretRecoilComp->SetRecoilRotateFactor(0.8f);
	TurretRecoilComp->SetRecoilMoveFactor(0.2f);
}

void UTurretComponent::BeginPlay()
{
	Super::BeginPlay();

	FBasicShapeLoad::LoadRes(TurretMesh, EMeshType::Cube);
	FBasicShapeLoad::LoadRes(TurretMesh, EMatType::White);

	if(TurretRecoilComp != nullptr) TurretRecoilComp->OnFinishRespond.AddDynamic(this, &UTurretComponent::ResetMesh);
}

void UTurretComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);

	float input = mMouseXInput * YawSensitivity;
	if(input == 0.0f) return;

	RotateYaw(input);
}

void UTurretComponent::RotationCompensation(float input)
{
	if (input == 0.0f) return;

	RotateYaw(-input);
}

void UTurretComponent::RotateYaw(float yaw)
{
	FRotator rot = GetRelativeRotation();
	rot.Yaw += yaw;
	SetRelativeRotation(rot);
}

void UTurretComponent::TurnTo(FRotator target, float deltaTime)
{
	FRotator rot = GetRelativeRotation();
	float diffYaw = FMath::FindDeltaAngleDegrees(rot.Yaw, target.Yaw);
	float speed = diffYaw / deltaTime;
	if (FMath::Abs(speed) > MaxTurnSpeed)
	{
		float deltaYaw = MaxTurnSpeed * deltaTime;
		if(speed > 0) rot.Yaw += deltaYaw;
		else rot.Yaw -= deltaYaw;
	} 

	else rot.Yaw = target.Yaw;

	SetRelativeRotation(rot);
}

void UTurretComponent::OnRecoilRespond(const FRotator& direction, float recoil)
{
	TurretRecoilComp->RecoilRespond(direction, recoil);
}

void UTurretComponent::ResetMesh()
{
	FDebugTool::Print(TEXT("turret"));
	TurretMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 45.0f));
	TurretMesh->SetRelativeScale3D(FVector(2.5f, 2.5f, 0.9f));
	TurretMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
}

void UTurretComponent::ShowMeshLineStroke(bool show)
{
	TurretMesh->SetCustomDepthStencilValue(1);
	TurretMesh->SetRenderCustomDepth(show);
}