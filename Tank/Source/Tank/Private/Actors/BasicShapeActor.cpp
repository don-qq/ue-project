#include "Actors/BasicShapeActor.h"
#include "Components/StaticMeshComponent.h"

ABasicShapeActor::ABasicShapeActor(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	BasicShapeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BasicShapeMesh"));
	RootComponent = BasicShapeMesh;


}

void ABasicShapeActor::BeginPlay()
{
	Super::BeginPlay();

	FBasicShapeLoad::LoadRes(BasicShapeMesh, MeshType);
	FBasicShapeLoad::LoadRes(BasicShapeMesh, MatType);
}