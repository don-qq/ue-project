#include "Actors/ActorBase.h"
#include "Components/HealthComponent.h"

AActorBase::AActorBase(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryActorTick.bCanEverTick = false;

	ActorHealth = CreateDefaultSubobject<UHealthComponent>(TEXT("ActorHealth"));
}

void AActorBase::BeginPlay()
{
	Super::BeginPlay();

	if(ActorHealth != nullptr && HasHealth == true)
	{
		ActorHealth->OnHealthChanged.AddDynamic(this, &AActorBase::HandleHealthChanged);
		ActorHealth->OnDeath.AddDynamic(this, &AActorBase::HandleDeath);

		// UE_LOG(LogTemp, Warning, TEXT("add dynamic success: OnHealthChanged and OnDeath"));
		// UE_LOG(LogTemp, Warning, TEXT("on health broadcast: %p"), &ActorHealth->OnHealthChanged);
		// UE_LOG(LogTemp, Warning, TEXT("on health broadcast: %p"), &ActorHealth->OnDeath);
	}

	// UE_LOG(LogTemp, Warning, TEXT("actor health is null: %s"), ActorHealth ? TEXT("false") : TEXT("true"));
}

void AActorBase::OnActorHealthChanged(float newHealth, float deltaHealth) {}

void AActorBase::OnActorDeath()
{
	Destroy();
}

void AActorBase::HandleHealthChanged(AActor* targetActor, float newHealth, float deltaHealth)
{
	if(targetActor != this) return;

	OnActorHealthChanged(newHealth, deltaHealth);

	// UE_LOG(LogTemp, Warning, TEXT("health changed: %f"), deltaHealth);
	// UE_LOG(LogTemp, Warning, TEXT("new health: %f"), newHealth);
}

void AActorBase::HandleDeath(AActor* deadActor)
{
	if(deadActor != this) return;

	OnActorDeath();

	// UE_LOG(LogTemp, Warning, TEXT("actor dead"))
}