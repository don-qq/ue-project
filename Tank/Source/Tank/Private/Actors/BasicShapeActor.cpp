#include "Actors/BasicShapeActor.h"
#include "Components/BasicShapeComponent.h"
#include "Components/HealthComponent.h"
#include "Components/HealthBarComponent.h"

ABasicShapeActor::ABasicShapeActor(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	HealthComp->SetMaxHealth(500.0f);

	BasicShapeMesh = CreateDefaultSubobject<UBasicShapeComponent>(TEXT("BasicShapeMesh"));
	RootComponent = BasicShapeMesh;
}

void ABasicShapeActor::BeginPlay()
{
	Super::BeginPlay();
}


void ABasicShapeActor::ShowMeshLineStroke(bool show)
{
	BasicShapeMesh->ShowLineStroke(show);
}