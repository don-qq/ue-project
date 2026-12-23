#pragma once
#include "Utils/LoadHelper.h"
#include "Enums/EBasicShapeTypes.h"
#include "CoreMinimal.h"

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