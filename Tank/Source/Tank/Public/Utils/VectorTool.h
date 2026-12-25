#pragma once
#include "CoreMinimal.h"

class FVectorTool
{
public:
	static bool GetRelativeTransformToRoot(class USceneComponent* comp, FTransform& out);
};