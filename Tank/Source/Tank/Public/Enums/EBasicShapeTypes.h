#pragma once
#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EMeshType : uint8
{
	None,
	Cube,
	Sphere,
	Cylinder,
};

UENUM(BlueprintType)
enum class EMatType : uint8
{
	None,
	White,
};