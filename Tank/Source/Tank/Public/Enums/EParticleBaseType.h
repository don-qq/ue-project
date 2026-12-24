#pragma once
#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EParticleType : uint8
{
	None,
	ShellTrail,
	ShellExplosion,
	TankTrail,
};