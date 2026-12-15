#include "Actors/TankShell.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Kismet/GameplayStatics.h"

ATankShell::ATankShell(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	CollisionSphere->SetSphereRadius(25.0f);

	ShellMesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
}

void ATankShell::BeginPlay()
{
	Super::BeginPlay();

	FBasicShapeLoad::LoadRes(ShellMesh, EMeshType::Sphere);
	FBasicShapeLoad::LoadRes(ShellMesh, EMatType::White);
}

void ATankShell::CauseDamage(AActor* otherActor, const FHitResult& hit, AController* controller)
{
	Super::CauseDamage(otherActor, hit, controller);

	UGameplayStatics::ApplyRadialDamage(
		GetWorld(),
		RadialDamage,
		hit.Location,
		ExplosionRadius,
		nullptr,
		TArray<AActor*> { Shooter },
		Shooter,
		controller,
		false
	);

	UE_LOG(LogTemp, Warning, TEXT("cause radial damage!"));
}