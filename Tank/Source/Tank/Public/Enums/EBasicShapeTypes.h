#pragma once
#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EMeshType : uint8
{
	Cube,
	Sphere,
	Cylinder,
	None,
};

UENUM(BlueprintType)
enum class EMatType : uint8
{
	White,
	None,
};

UENUM(BlueprintType)
enum class ECollisionType : uint8
{
	Box,
	Sphere,
};