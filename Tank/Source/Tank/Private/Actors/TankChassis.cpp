#include "Actors/TankChassis.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Components/TurretComponent.h"
#include "Components/GunBarrelComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/TankViewComponent.h"

ATankChassis::ATankChassis()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChassisMeshComponent"));
	RootComponent = Mesh;

	Mesh->SetCollisionProfileName(TEXT("Pawn"));
	Mesh->SetSimulatePhysics(true);
	Mesh->SetRelativeScale3D(FVector(4.0f, 3.0f, 1.0f));

	Turret = CreateDefaultSubobject<UTurretComponent>(TEXT("TurretComponent"));
	Turret->SetRelativeLocation(FVector(0.0f, 0.0f, 51.0f));
	Turret->SetRelativeScale3D(FVector(0.25f, 0.33f, 1.0f));

	GunBarrel = CreateDefaultSubobject<UGunBarrelComponent>(TEXT("GunBarrelComponent"));
	GunBarrel->SetRelativeLocation(FVector(60.0f, 0.0f, 45.0f));

	TankView = CreateDefaultSubobject<UTankViewComponent>(TEXT("TankViewComponent"));
	TankView->SetRelativeLocation(FVector(0.0f, 0.0f, 51.0f));
	TankView->SetRelativeScale3D(FVector(0.25f, 0.33f, 1.0f));

	bUseControllerRotationYaw = false;
}

void ATankChassis::BeginPlay()
{
	Super::BeginPlay();

	FBasicShapeLoad::LoadRes(Mesh, EMeshType::Cube);
	FBasicShapeLoad::LoadRes(Mesh, EMatType::White);

	Turret->AttachToComponent(Mesh, FAttachmentTransformRules::KeepRelativeTransform);
	GunBarrel->AttachToComponent(Turret, FAttachmentTransformRules::KeepRelativeTransform);
	TankView->AttachToComponent(Mesh, FAttachmentTransformRules::KeepRelativeTransform);
}

void ATankChassis::Tick(float deltaTime)
{
	Super::Tick(deltaTime);
	
	FVector move(mForwardInput * MoveSpeed * deltaTime, 0.0f, 0.0f);
	AddActorLocalOffset(move);

	FRotator rot(0.0f, mTurnInput * TurnSpeed * deltaTime, 0.0f);
	AddActorLocalRotation(rot);
	if(Turret != nullptr) Turret->RotationCompensation(rot.Yaw);
	if(TankView != nullptr) TankView->RotationCompensation(rot.Yaw, rot.Pitch);

	CalculateComponentInput(deltaTime);
}

void ATankChassis::SetupPlayerInputComponent(UInputComponent* input)
{
	Super::SetupPlayerInputComponent(input);

	input->BindAxis("MoveForward", this, &ATankChassis::SetForwardInput);
	input->BindAxis("Turn", this, &ATankChassis::SetTurnInput);

	if(TankView != nullptr) {
		input->BindAxis("MouseX", TankView, &UTankViewComponent::SetMouseXInput);
		input->BindAxis("MouseY", TankView, &UTankViewComponent::SetMouseYInput);
	}

	if(GunBarrel != nullptr) input->BindAction("ShootShell", IE_Pressed, GunBarrel, &UGunBarrelComponent::ShootShell);

}

void ATankChassis::CalculateComponentInput(float deltaTime)
{
	FRotator target = TankView->GetRelativeRotation();
	Turret->TurnTo(target, deltaTime);
	GunBarrel->TurnTo(target, deltaTime);
}