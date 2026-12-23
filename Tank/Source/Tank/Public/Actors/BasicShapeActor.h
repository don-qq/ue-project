#pragma once
#include "Actors/ActorBase.h"
#include "Enums/EBasicShapeTypes.h"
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
	class UBasicShapeComponent* BasicShapeMesh;
};

