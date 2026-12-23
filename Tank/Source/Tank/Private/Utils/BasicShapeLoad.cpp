#include "Utils/BasicShapeLoad.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/Material.h"

const FString FBasicShapeLoad::BASIC_SHAPE_ROOT = TEXT("/Engine/BasicShapes/");

const TMap<EMeshType, FString> FBasicShapeLoad::MeshRes = {
	{ EMeshType::Cube, TEXT("Cube") },
	{ EMeshType::Sphere, TEXT("Sphere") },
	{ EMeshType::Cylinder, TEXT("Cylinder") },
};

const TMap<EMatType, FString> FBasicShapeLoad::MatRes = {
	{ EMatType::White, TEXT("BasicShapeMaterial") },
};

UStaticMesh* FBasicShapeLoad::LoadRes(UStaticMeshComponent* comp, EMeshType type)
{
	if(type == EMeshType::None)
	{
		comp->SetStaticMesh(nullptr);
	}

	else if(const FString* item = MeshRes.Find(type))
	{
		FString path = BASIC_SHAPE_ROOT + *item;
		// UE_LOG(LogTemp, Warning, TEXT("res path: %s"), *path);
		UStaticMesh* found = GetRes<UStaticMesh>(path);
		if(found == nullptr) return nullptr;

		if(comp != nullptr) 
		{
			// UE_LOG(LogTemp, Warning, TEXT("found res: %s"), *found->GetName());
			comp->SetStaticMesh(found);
		}
		
		return found;
	}

	return nullptr;
}

UMaterial* FBasicShapeLoad::LoadRes(UStaticMeshComponent* comp, EMatType type)
{
	if (type == EMatType::None)
	{
		comp->SetMaterial(0, nullptr);
	}

	else if (const FString* item = MatRes.Find(type))
	{
		FString path = BASIC_SHAPE_ROOT + *item;
		// UE_LOG(LogTemp, Warning, TEXT("res path: %s"), *path);
		UMaterial* found = GetRes<UMaterial>(path);
		if (found == nullptr) return nullptr;
		if (comp == nullptr) return found;

		if(comp != nullptr)
		{
			// UE_LOG(LogTemp, Warning, TEXT("found res: %s"), *found->GetName());
			comp->SetMaterial(0, found);
		}
		
		return found;
	}

	return nullptr;
}

