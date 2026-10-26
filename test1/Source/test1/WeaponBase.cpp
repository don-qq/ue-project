#include "WeaponBase.h"

AWeaponBase::AWeaponBase()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube"));
	if (CubeMesh.Succeeded())
	{
		MeshComp->SetStaticMesh(CubeMesh.Object);
		StaticMeshs.Add(CubeMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		StaticMeshs.Add(CylinderMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> WhiteMat(TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	if (WhiteMat.Succeeded())
	{
		MeshComp->SetMaterial(0, WhiteMat.Object);
	}

	MeshComp->SetRelativeScale3D(FVector(-0.2f, 0.12f, 1.5f));
	MeshComp->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
}

void AWeaponBase::UpdateMeshForType()
{
	MeshComp->SetStaticMesh(StaticMeshs[(int8)WeaponType]);
}

void AWeaponBase::SetWeaponType(int Number)
{
	if (Number == 1) WeaponType = EWeaponType::Rifle;
	else if (Number == 3) WeaponType = EWeaponType::LaserGun;
	else return;
	UpdateMeshForType();
}

FTransform AWeaponBase::GetMuzzleTransform() const
{
	const FRotator Rot = GetActorRotation();
	return FTransform(Rot, GetActorLocation() + Rot.RotateVector(MuzzleOffset));
}

void AWeaponBase::UpdateWeaponRecoil()
{
	if (WeaponType == EWeaponType::Rifle)
	{
		RecoilVertical = 0.3f;
		RecoilHorizontal = 0.08f;
		RecoilRandomRatio = 1.f;
	}
	else if (WeaponType == EWeaponType::LaserGun)
	{
		RecoilVertical = 0.f;
		RecoilHorizontal = 0.f;
		RecoilRandomRatio = 0.f;
	}
}