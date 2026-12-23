#include "Actors/BasicShapeActor.h"
#include "Components/BasicShapeComponent.h"

ABasicShapeActor::ABasicShapeActor(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	BasicShapeMesh = CreateDefaultSubobject<UBasicShapeComponent>(TEXT("BasicShapeMesh"));
	RootComponent = BasicShapeMesh;

}

void ABasicShapeActor::BeginPlay()
{
	Super::BeginPlay();

}