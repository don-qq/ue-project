#pragma once
#include "CoreMinimal.h"

class FDebugTool
{
public:
	template <typename FmtType, typename... Args>
	static typename TEnableIf<TIsArrayOrRefOfType<FmtType, TCHAR>::Value, void>::Type
	Print(const FmtType& format, Args&&... args)
	{
		FString text = FString::Printf(format, Forward<Args>(args)...);
		UE_LOG(LogTemp, Warning, TEXT("%s"), *text);
	}

	static void PrintTransform(const TCHAR* name, FTransform transform)
	{
		FTransform result = transform;
		FVector scale = result.GetScale3D();
		FDebugTool::Print(TEXT("%s scale, x: %f, y: %f, z: %f"), name, scale.X, scale.Y, scale.Z);
		FVector pos = result.GetLocation();
		FDebugTool::Print(TEXT("%s pos, x: %f, y: %f, z: %f"), name, pos.X, pos.Y, pos.Z);
		FRotator rot = result.Rotator();
		FDebugTool::Print(TEXT("%s rot, ptich: %f, yaw: %f, roll: %f"), name, rot.Pitch, rot.Yaw, rot.Roll);
	}
};