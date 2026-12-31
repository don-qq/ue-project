#pragma once
#include "Actors/PawnBase.h"
#include "Enums/EBasicShapeTypes.h"
#include "BasicShapeActor.generated.h"

class UBasicShapeComponent;

UCLASS()
class TANK_API ABasicShapeActor : public APawnBase
{
	GENERATED_BODY()

public:
	ABasicShapeActor(const FObjectInitializer& objectInit);
	virtual void ShowMeshLineStroke(bool show) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBasicShapeComponent* BasicShapeMesh;
};

