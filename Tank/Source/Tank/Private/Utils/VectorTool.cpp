#include "Utils/VectorTool.h"
#include "Components/SceneComponent.h"
#include "GameFramework/Actor.h"
#include "Utils/DebugTool.h"

bool FVectorTool::GetRelativeTransformToRoot(USceneComponent* comp, FTransform& out)
{
	if(comp == nullptr) return false;
	AActor* owner = comp->GetOwner();
	if(owner == nullptr) return false;

	FTransform compInWorld = comp->GetComponentTransform();
	FTransform rootInWorld = owner->GetActorTransform();

	out = compInWorld * rootInWorld.Inverse();
	return true;
}