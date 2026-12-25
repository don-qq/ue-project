#include "Utils/VectorTool.h"
#include "Components/SceneComponent.h"
#include "GameFramework/Actor.h"

bool FVectorTool::GetRelativeTransformToRoot(USceneComponent* comp, FTransform& out)
{
	if(comp == nullptr) return false;
	AActor* owner = comp->GetOwner();
	if(owner == nullptr) return false;

	FTransform compToWorld = comp->GetComponentTransform();
	FTransform rootToWorld = owner->GetActorTransform();

	out = compToWorld * rootToWorld.Inverse();
	return true;
}