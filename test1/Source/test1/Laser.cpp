#include "Laser.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "ClickButton.h"

ALaser::ALaser()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Root"));
	CollisionComponent->SetNotifyRigidBodyCollision(true);
	CollisionComponent->OnComponentHit.AddDynamic(this, &ALaser::OnHit);
	RootComponent = CollisionComponent;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		MeshComponent->SetStaticMesh(CylinderMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> WhiteMat(TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	if (WhiteMat.Succeeded())
	{
		MeshComponent->SetMaterial(0, WhiteMat.Object);
	}

	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CollisionComponent->SetRelativeScale3D(FVector(-0.12f, 0.12f, 100.f));
	CollisionComponent->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
	MeshComponent->SetupAttachment(RootComponent);
}

void ALaser::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (HitTimer > 0) return;

	auto playerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (playerCharacter && OtherActor == playerCharacter) return;

	auto HitButton = Cast<AClickButton>(OtherActor);
	if (HitButton)
	{
		HitButton->OnButtonClicked();
	}

	HitTimer += HitCooldown;

}