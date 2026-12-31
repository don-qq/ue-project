#include "Components/BasicShapeComponent.h"
#include "Utils/BasicShapeLoad.h"

UBasicShapeComponent::UBasicShapeComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	BasicShapeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BasicShapeMesh"));
	BasicShapeMesh->SetupAttachment(this);
}

void UBasicShapeComponent::BeginPlay()
{
	Super::BeginPlay();

	RefreshMesh();
}

void UBasicShapeComponent::RefreshMesh()
{
	FBasicShapeLoad::LoadRes(BasicShapeMesh, MeshType);
	FBasicShapeLoad::LoadRes(BasicShapeMesh, MatType);
}

void UBasicShapeComponent::SetCollisionEnable(bool enable)
{
	if(BasicShapeMesh == nullptr) return;

	if(enable == true)
	{
		BasicShapeMesh->SetCollisionProfileName(TEXT("BlockAll"));
		BasicShapeMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}

	else 
	{
		BasicShapeMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void UBasicShapeComponent::ShowLineStroke(bool show)
{
	BasicShapeMesh->SetCustomDepthStencilValue(1);
	BasicShapeMesh->SetRenderCustomDepth(show);
}