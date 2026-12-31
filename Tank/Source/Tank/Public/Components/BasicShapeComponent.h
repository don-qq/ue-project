#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "Enums/EBasicShapeTypes.h"
#include "BasicShapeComponent.generated.h"

UCLASS()
class TANK_API UBasicShapeComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UBasicShapeComponent();
	void RefreshMesh();
	void ShowLineStroke(bool show);
	
	void SetMeshType(EMeshType type) { MeshType = type; }
	void SetMatType(EMatType type) { MatType = type; }
	void SetCollisionEnable(bool enable);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "BasicShape")
	class UStaticMeshComponent* BasicShapeMesh;

	UPROPERTY(EditAnywhere, Category = "BasicShape")
	EMeshType MeshType = EMeshType::Cube;

	UPROPERTY(EditAnywhere, Category = "BasicShape")
	EMatType MatType = EMatType::White;
};

