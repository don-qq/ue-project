#pragma once
#include "Actors/ActorBase.h"
#include "Enums/EBasicShapeTypes.h"
#include "BasicShapeActor.generated.h"

class UBasicShapeComponent;
class UHealthBarComponent;

UCLASS()
class TANK_API ABasicShapeActor : public AActorBase
{
	GENERATED_BODY()

public:
	ABasicShapeActor(const FObjectInitializer& objectInit);
	virtual void OnActorHealthChanged(float newHealth, float deltaHealth) override;
	void ShowHealthBar(bool show);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBasicShapeComponent* BasicShapeMesh;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UHealthBarComponent* HealthBarComp;
};

