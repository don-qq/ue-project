#pragma once
#include "Actors/ActorBase.h"
#include "Utils/BasicShapeLoad.h"
#include "BasicShapeActor.generated.h"

UCLASS()
class TANK_API ABasicShapeActor : public AActorBase
{
	GENERATED_BODY()

public:
	ABasicShapeActor(const FObjectInitializer& objectInit);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "BasicShape")
	class UStaticMeshComponent* BasicShapeMesh;

	UPROPERTY(EditAnywhere, Category = "BasicShape")
	EMeshType MeshType = EMeshType::Cube;

	UPROPERTY(EditAnywhere, Category = "BasicShape")
	EMatType MatType = EMatType::White;
};

