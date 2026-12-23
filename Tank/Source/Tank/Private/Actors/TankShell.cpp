#include "Actors/TankShell.h"
#include "Components/DamageSystemComponent.h"
#include "Components/BasicShapeComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Utils/BasicShapeLoad.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"

ATankShell::ATankShell(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	DamageComp->SetCollisionSize(25.0f);
	DamageComp->SetIsExplodable(true);

	BasicShapeComp->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
	
	ShellSpark = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ShellSpark"));
	ShellSpark->SetupAttachment(RootComponent);

	ShellSpark->bAutoActivate = false;

	ShellExplosion = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ShellExplosion"));
	ShellExplosion->SetupAttachment(RootComponent);

	ShellExplosion->bAutoActivate = false;

	LifeSpanAfterHit = 3.0f;
}

void ATankShell::BeginPlay()
{
	Super::BeginPlay();

	if (ShellSparkMat != nullptr)
	{
		ShellSpark->SetTemplate(ShellSparkMat);
		ShellSpark->Activate();
	}
}

void ATankShell::OnCompHit()
{
	Super::OnCompHit();

	if(BasicShapeComp != nullptr)
	{
		BasicShapeComp->SetVisibility(false, true);
	}

	if(ShellSpark != nullptr)
	{
		ShellSpark->Deactivate();
	}

	if(ShellExplosion != nullptr)
	{
		ShellExplosion->Activate();
	}
}