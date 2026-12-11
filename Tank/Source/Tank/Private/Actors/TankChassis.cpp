#include "Actors/TankChassis.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Components/TurretComponent.h"
#include "Components/GunBarrelComponent.h"

ATankChassis::ATankChassis()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	Mesh->SetCollisionProfileName(TEXT("Pawn"));
	RootComponent = Mesh;

	bUseControllerRotationYaw = false;
}

void ATankChassis::BeginPlay()
{
	Super::BeginPlay();

}

void ATankChassis::Tick(float deltaTime)
{
	Super::Tick(deltaTime);
	
	FVector move(mForwardInput * MoveSpeed * deltaTime, 0.0f, 0.0f);
	AddActorLocalOffset(move);

	FRotator rot(0.0f, mTurnInput * TurnSpeed * deltaTime, 0.0f);
	AddActorLocalRotation(rot);
	if(Turret != nullptr) Turret->RotationCompensation(rot.Yaw);
}

void ATankChassis::SetupPlayerInputComponent(UInputComponent* input)
{
	Super::SetupPlayerInputComponent(input);

	input->BindAxis("MoveForward", this, &ATankChassis::SetForwardInput);
	input->BindAxis("Turn", this, &ATankChassis::SetTurnInput);
	if(Turret != nullptr) input->BindAxis("MouseX", Turret, &UTurretComponent::SetMouseXInput);
	if(GunBarrel != nullptr) input->BindAxis("MouseY", GunBarrel, &UGunBarrelComponent::SetMouseYInput);
}