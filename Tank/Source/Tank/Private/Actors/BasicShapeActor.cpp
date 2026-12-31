#include "Actors/BasicShapeActor.h"
#include "Components/BasicShapeComponent.h"
#include "Components/HealthComponent.h"
#include "Components/HealthBarComponent.h"

ABasicShapeActor::ABasicShapeActor(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	BasicShapeMesh = CreateDefaultSubobject<UBasicShapeComponent>(TEXT("BasicShapeMesh"));
	RootComponent = BasicShapeMesh;

	HealthBarComp = CreateDefaultSubobject<UHealthBarComponent>(TEXT("HealthBarComp"));
	HealthBarComp->SetupAttachment(RootComponent);
}

void ABasicShapeActor::BeginPlay()
{
	Super::BeginPlay();

	HealthBarComp->SetMaxHealth(ActorHealth->GetMaxHealth(), true);
	HealthBarComp->SetIsVisible(false);
	HealthBarComp->ShowActorName(*GetName());
}

void ABasicShapeActor::OnActorHealthChanged(float newHealth, float deltaHealth)
{
	HealthBarComp->SetCurHealth(newHealth);
}

void ABasicShapeActor::ShowHealthBar(bool show)
{
	HealthBarComp->SetIsVisible(show);
	BasicShapeMesh->ShowLineStroke(show);
}