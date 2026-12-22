#include "Actors/TankShell.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"
#include "DrawDebugHelpers.h"

ATankShell::ATankShell(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	CollisionSphere->SetSphereRadius(25.0f);

	ProjectileMesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
	
	ShellSpark = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ShellSpark"));
	ShellSpark->SetupAttachment(RootComponent);

	ShellSpark->bAutoActivate = false;

	ShellExplosion = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ShellExplosion"));
	ShellExplosion->SetupAttachment(RootComponent);

	ShellExplosion->bAutoActivate = false;
}

void ATankShell::BeginPlay()
{
	Super::BeginPlay();

	FBasicShapeLoad::LoadRes(ProjectileMesh, EMeshType::Sphere);
	FBasicShapeLoad::LoadRes(ProjectileMesh, EMatType::White);

	if (ShellSparkMat != nullptr)
	{
		ShellSpark->SetTemplate(ShellSparkMat);
		ShellSpark->Activate();
	}
}

void ATankShell::CauseDamage(AActor* otherActor, const FHitResult& hit, AController* controller)
{
	Super::CauseDamage(otherActor, hit, controller);

	UGameplayStatics::ApplyRadialDamage(
		GetWorld(),
		RadialDamage,
		hit.ImpactPoint,
		ExplosionRadius,
		UDamageType::StaticClass(),
		TArray<AActor*> { Shooter },
		Shooter,
		controller,
		false
	);

	DrawDebugSphere(
		GetWorld(),
		hit.ImpactPoint,
		ExplosionRadius,
		32,
		FColor::Red,
		0,
		3.0f
	);

	if(ProjectileMesh != nullptr)
	{
		ProjectileMesh->SetVisibility(false);
	}

	if(ShellSpark != nullptr)
	{
		ShellSpark->Deactivate();
	}

	if(ShellExplosion != nullptr)
	{
		ShellExplosion->Activate();
	}

	// UE_LOG(LogTemp, Warning, TEXT("cause radial damage!"));
}