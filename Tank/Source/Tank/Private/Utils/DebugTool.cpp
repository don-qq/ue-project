#include "Utils/DebugTool.h"

void FDebugTool::PrintTransform(const TCHAR* name, FTransform transform)
{
	FVector scale = transform.GetScale3D();
	FVector pos = transform.GetLocation();
	FRotator rot = transform.Rotator();

	FDebugTool::Print(TEXT("%s scale, x: %f, y: %f, z: %f"), name, scale.X, scale.Y, scale.Z);
	FDebugTool::Print(TEXT("%s pos, x: %f, y: %f, z: %f"), name, pos.X, pos.Y, pos.Z);
	FDebugTool::Print(TEXT("%s rot, pitch: %f, yaw: %f, roll: %f"), name, rot.Pitch, rot.Yaw, rot.Roll);
}

void FDebugTool::PrintVector(const TCHAR* name, FVector vector)
{
	FDebugTool::Print(TEXT("%s, x: %f, y: %f, z: %f"), name, vector.X, vector.Y, vector.Z);
}

void FDebugTool::PrintRotator(const TCHAR* name, FRotator rotator)
{
	FDebugTool::Print(TEXT("%s, pitch: %f, yaw: %f, roll: %f"), name, rotator.Pitch, rotator.Yaw, rotator.Roll);
}