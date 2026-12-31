#include "Actors/TankPawn.h"
#include "Components/BoxComponent.h"
#include "Components/BasicShapeComponent.h"
#include "Components/TurretComponent.h"
#include "Components/GunBarrelComponent.h"
#include "Components/TankViewComponent.h"
#include "Components/TankDamageComponent.h"
#include "Components/TankRecoilComponent.h"
#include "Components/ParticleBaseComponent.h"
#include "Components/HealthComponent.h"
#include "Components/HealthBarComponent.h"

ATankPawn::ATankPawn(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationYaw = false;

	HealthComp->SetMaxHealth(500.0f);
	HealthBarComp->SetRelativeLocation(FVector(0.0f, 0.0f, 51.0f + 45.0f));

	BoxCollisionComp = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollisionComp"));
	RootComponent = BoxCollisionComp;
	BoxCollisionComp->SetCollisionProfileName("BlockAllDynamic");
	BoxCollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BoxCollisionComp->SetSimulatePhysics(true);
	BoxCollisionComp->SetNotifyRigidBodyCollision(true);
	BoxCollisionComp->SetBoxExtent(FVector(200.0f, 150.0f, 50.0f));

	ChassisMeshComp = CreateDefaultSubobject<UBasicShapeComponent>(TEXT("ChassisMeshComp"));
	ChassisMeshComp->SetupAttachment(RootComponent);
	ChassisMeshComp->SetCollisionEnable(false);
	ChassisMeshComp->SetMeshType(EMeshType::Cube);
	ChassisMeshComp->SetMatType(EMatType::White);
	ChassisMeshComp->SetRelativeScale3D(FVector(4.0f, 3.0f, 1.0f));

	TurretComp = CreateDefaultSubobject<UTurretComponent>(TEXT("TurretComp"));
	TurretComp->SetupAttachment(RootComponent);
	TurretComp->SetRelativeLocation(FVector(0.0f, 0.0f, 51.0f));
	
	GunBarrelComp = CreateDefaultSubobject<UGunBarrelComponent>(TEXT("GunBarrelComp"));
	GunBarrelComp->SetupAttachment(TurretComp);
	GunBarrelComp->SetRelativeLocation(FVector(60.0f, 0.0f, 45.0f));

	ViewComp = CreateDefaultSubobject<UTankViewComponent>(TEXT("ViewComp"));
	ViewComp->SetupAttachment(RootComponent);
	ViewComp->SetRelativeLocation(FVector(0.0f, 0.0f, 51.0f));

	DamageComp = CreateDefaultSubobject<UTankDamageComponent>(TEXT("DamageComp"));
	DamageComp->SetCollision(BoxCollisionComp);
	DamageComp->SetDamageCauser(this);

	RecoilComp = CreateDefaultSubobject<UTankRecoilComponent>(TEXT("RecoilComp"));
	RecoilComp->BindComponent(ChassisMeshComp);
	RecoilComp->SetRecoilRotateFactor(0.5f);
	RecoilComp->SetRecoilMoveFactor(0.1f);

	LeftTrailComp = CreateDefaultSubobject<UParticleBaseComponent>(TEXT("LeftTrailComp"));
	LeftTrailComp->SetupAttachment(RootComponent);
	LeftTrailComp->SetParticleType(EParticleType::TankTrail);
	LeftTrailComp->SetRelativeLocation(FVector(-200.0f, -110.0f, -50.0f));

	RightTrailComp = CreateDefaultSubobject<UParticleBaseComponent>(TEXT("RightTrailComp"));
	RightTrailComp->SetupAttachment(RootComponent);
	RightTrailComp->SetParticleType(EParticleType::TankTrail);
	RightTrailComp->SetRelativeLocation(FVector(-200.0f, 110.0f, -50.0f));
}

void ATankPawn::BeginPlay()
{
	Super::BeginPlay();

	DamageComp->OnCompHit.AddDynamic(this, &ATankPawn::HandleCompHit);
	GunBarrelComp->OnShellShoot.AddDynamic(this, &ATankPawn::HandleShellShoot);
	RecoilComp->OnFinishRespond.AddDynamic(this, &ATankPawn::HandleRecoilFinish);
}

void ATankPawn::Tick(float deltaTime)
{
	Super::Tick(deltaTime);

	float forward = mForwardInput * MoveSpeed * deltaTime;
	if(!FMath::IsNearlyZero(forward)) AddActorLocalOffset(FVector(forward, 0.0f, 0.0f));
	if(forward > 0.0f && mIsOnLand)
	{
		LeftTrailComp->Play(true);
		RightTrailComp->Play(true);
	}

	else 
	{
		LeftTrailComp->Play(false);
		RightTrailComp->Play(false);
	}

	mIsOnLand = false;

	float turn = mTurnInput * TurnSpeed * deltaTime;
	if(!FMath::IsNearlyZero(turn)) AddActorLocalRotation(FRotator(0.0f, turn, 0.0f));
	TurretComp->RotationCompensation(turn);
	ViewComp->RotationCompensation(turn, 0.0f);

	CaculateCompInput(deltaTime);
}

void ATankPawn::SetupPlayerInputComponent(UInputComponent* input)
{
	Super::SetupPlayerInputComponent(input);

	input->BindAxis("MoveForward", this, &ATankPawn::UpdateForwardInput);
	input->BindAxis("Turn", this, &ATankPawn::UpdateTurnInput);
	input->BindAxis("MouseX", ViewComp, &UTankViewComponent::SetMouseXInput);
	input->BindAxis("MouseY", ViewComp, &UTankViewComponent::SetMouseYInput);

	input->BindAction("ShootShell", IE_Pressed ,GunBarrelComp, &UGunBarrelComponent::ShootShell);
}

void ATankPawn::HandleCompHit()
{
	mIsOnLand = true;
}

void ATankPawn::HandleShellShoot(const FRotator& direction, float recoil)
{
	RecoilComp->RecoilRespond(direction, recoil);
	TurretComp->OnRecoilRespond(direction, recoil);
	ViewComp->OnRecoilRespond(direction, recoil);
}

void ATankPawn::HandleRecoilFinish()
{
	ChassisMeshComp->SetRelativeLocation(FVector::ZeroVector);
	ChassisMeshComp->SetRelativeRotation(FRotator::ZeroRotator);
	ChassisMeshComp->SetRelativeScale3D(FVector(4.0f, 3.0f, 1.0f));
}

// 使炮台和炮管缓慢跟随视角转动
void ATankPawn::CaculateCompInput(float deltaTime)
{
	FRotator target = ViewComp->GetRelativeRotation();
	TurretComp->TurnTo(target, deltaTime);
	GunBarrelComp->TurnTo(target, deltaTime);
}

void ATankPawn::ShowMeshLineStroke(bool show)
{
	ChassisMeshComp->ShowLineStroke(show);
	TurretComp->ShowMeshLineStroke(show);
	GunBarrelComp->ShowMeshLineStroke(show);
}