#pragma once
#include "Utils/LoadHelper.h"
#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EMeshType : uint8
{
	Cube,
	Sphere,
	Cylinder,
};

UENUM(BlueprintType)
enum class EMatType : uint8
{
	White,
};

class FBasicShapeLoad : public FLoadHelper 
{
public:
	static class UStaticMesh* LoadRes(class UStaticMeshComponent* comp, EMeshType type);
	static class UMaterial* LoadRes(class UStaticMeshComponent* comp, EMatType type);

private:
	static const FString BASIC_SHAPE_ROOT;
	static const TMap<EMeshType, FString> MeshRes;
	static const TMap<EMatType, FString> MatRes;
};