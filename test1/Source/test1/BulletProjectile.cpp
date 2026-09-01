#include "BulletProjectile.h"
#include "ClickButton.h"
#include "test1GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

ABulletProjectile::ABulletProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

	// Collision, Root
	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	CollisionComp->InitSphereRadius(5.f);
	CollisionComp->SetCollisionProfileName(TEXT("Projectile"));

	CollisionComp->SetNotifyRigidBodyCollision(true);
	CollisionComp->OnComponentHit.AddDynamic(this, &ABulletProjectile::OnHit);
	RootComponent = CollisionComp;

	// Mesh
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere"));
	if (SphereMesh.Succeeded())
	{
		MeshComp->SetStaticMesh(SphereMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> WhiteMat(TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	if (WhiteMat.Succeeded())
	{
		MeshComp->SetMaterial(0, WhiteMat.Object);
	}

	MeshComp->SetRelativeScale3D(FVector(0.1f, 0.1f, 0.1f));
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MeshComp->SetupAttachment(RootComponent);

	// Projectile movement
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
	ProjectileMovement->UpdatedComponent = RootComponent;
	ProjectileMovement->InitialSpeed = 8000.f;
	ProjectileMovement->MaxSpeed = 8000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;
	ProjectileMovement->ProjectileGravityScale = 0.0f;
}

void ABulletProjectile::BeginPlay()
{
	Super::BeginPlay();
}

void ABulletProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == GetOwner()) return;

	auto playerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (playerCharacter && OtherActor == playerCharacter) return;

	auto HitButton = Cast<AClickButton>(OtherActor);
	if (HitButton)
	{
		HitButton->OnButtonClicked();
	}

	ReturnToPool();
}

void ABulletProjectile::SpawnFromPool(const FTransform& BulletTransform)
{
	SetActorTransform(BulletTransform);	

	FVector Forward = BulletTransform.GetRotation().GetForwardVector();
	ProjectileMovement->Velocity = Forward * ProjectileMovement->InitialSpeed;
	ProjectileMovement->Activate();

	GetWorld()->GetTimerManager().SetTimer(LifeSpanTimer,
		this, &ABulletProjectile::ReturnToPool,
		LifeSpan, false
	);
}

void ABulletProjectile::ReturnToPool()
{
	GetWorld()->GetTimerManager().ClearTimer(LifeSpanTimer);

	if (mOwner)
	{
		mOwner->ReturnBullet(this);
		ProjectileMovement->Deactivate();
		return;
	}
}