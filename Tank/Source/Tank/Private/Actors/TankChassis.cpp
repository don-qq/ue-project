#include "Actors/TankChassis.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Components/TurretComponent.h"
#include "Components/GunBarrelComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/TankViewComponent.h"
#include "Components/TankDamageComponent.h"
#include "Components/BoxComponent.h"
#include "Components/ParticleBaseComponent.h"
#include "Components/TankRecoilComponent.h"
#include "Utils/DebugTool.h"

ATankChassis::ATankChassis()
{
	PrimaryActorTick.bCanEverTick = true;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;
	CollisionBox->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionBox->SetSimulatePhysics(true);
	CollisionBox->SetNotifyRigidBodyCollision(true);
	CollisionBox->SetBoxExtent(FVector(200.0f, 150.0f, 50.0f));
	
	DamageComp = CreateDefaultSubobject<UTankDamageComponent>(TEXT("DamageComponent"));
	DamageComp->SetCollision(CollisionBox);
	DamageComp->SetDamageCauser(this);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChassisMeshComponent"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetRelativeScale3D(FVector(4.0f, 3.0f, 1.0f));
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Turret = CreateDefaultSubobject<UTurretComponent>(TEXT("TurretComponent"));
	Turret->SetupAttachment(RootComponent);
	Turret->SetRelativeLocation(FVector(0.0f, 0.0f, 51.0f));
	
	GunBarrel = CreateDefaultSubobject<UGunBarrelComponent>(TEXT("GunBarrelComponent"));
	GunBarrel->SetupAttachment(Turret);
	GunBarrel->SetRelativeLocation(FVector(60.0f, 0.0f, 45.0f));
	
	TankView = CreateDefaultSubobject<UTankViewComponent>(TEXT("TankViewComponent"));
	TankView->SetupAttachment(RootComponent);
	TankView->SetRelativeLocation(FVector(0.0f, 0.0f, 51.0f));

	TankTrailLeft = CreateDefaultSubobject<UParticleBaseComponent>(TEXT("TankTrailLeft"));
	TankTrailLeft->SetupAttachment(RootComponent);
	TankTrailLeft->SetParticleType(EParticleType::TankTrail);
	TankTrailLeft->SetRelativeLocation(FVector(-200.0f, -110.0f, -50.0f));

	TankTrailRight = CreateDefaultSubobject<UParticleBaseComponent>(TEXT("TankTrailRight"));
	TankTrailRight->SetupAttachment(RootComponent);
	TankTrailRight->SetParticleType(EParticleType::TankTrail);
	TankTrailRight->SetRelativeLocation(FVector(-200.0f, 110.0f, -50.0f));

	TankRecoilComp = CreateDefaultSubobject<UTankRecoilComponent>(TEXT("TankRecoilComponent"));
	TankRecoilComp->BindComponent(Mesh);
	TankRecoilComp->SetRecoilRotateFactor(0.5f);
	TankRecoilComp->SetRecoilMoveFactor(0.1f);
	
	bUseControllerRotationYaw = false;
}

void ATankChassis::BeginPlay()
{
	Super::BeginPlay();

	FBasicShapeLoad::LoadRes(Mesh, EMeshType::Cube);
	FBasicShapeLoad::LoadRes(Mesh, EMatType::White);

	if(DamageComp != nullptr) DamageComp->OnCompHit.AddDynamic(this, &ATankChassis::HandleCompHit);
	if(GunBarrel != nullptr) GunBarrel->OnShellShoot.AddDynamic(this, &ATankChassis::HandleShellShoot);
	if(TankRecoilComp != nullptr) TankRecoilComp->OnFinishRespond.AddDynamic(this, &ATankChassis::ResetMesh);
}

void ATankChassis::Tick(float deltaTime)
{
	Super::Tick(deltaTime);
	
	float forward = mForwardInput * MoveSpeed * deltaTime;
	if(!FMath::IsNearlyZero(forward)) AddActorLocalOffset(FVector(forward, 0.0f, 0.0f));

	if(mForwardInput > 0.0f && mLastHitFlag != mHitFlag)
	{
		TankTrailLeft->Play(true);
		TankTrailRight->Play(true);
	}

	else
	{
		TankTrailLeft->Play(false);
		TankTrailRight->Play(false);
	}

	mLastHitFlag = mHitFlag;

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

	if(TankView != nullptr) 
	{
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

void ATankChassis::HandleCompHit()
{
	mHitFlag = !mLastHitFlag;
}

void ATankChassis::HandleShellShoot(const FRotator& direction, float recoil)
{
	TankRecoilComp->RecoilRespond(direction, recoil);
	Turret->OnRecoilRespond(direction, recoil);
	TankView->OnRecoilRespond(direction, recoil);
}

void ATankChassis::ResetMesh()
{
	FDebugTool::Print(TEXT("tank"));
	Mesh->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	Mesh->SetRelativeScale3D(FVector(4.0f, 3.0f, 1.0f));
	Mesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
}