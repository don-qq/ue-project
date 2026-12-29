#pragma once
#include "Actors/ActorBase.h"
#include "Enums/EBasicShapeTypes.h"
#include "BasicShapeActor.generated.h"

class UBasicShapeComponent;
class UWidgetComponent;
class UHealthBarWidget;

UCLASS()
class TANK_API ABasicShapeActor : public AActorBase
{
	GENERATED_BODY()

public:
	ABasicShapeActor(const FObjectInitializer& objectInit);
	virtual void OnActorHealthChanged(float newHealth, float deltaHealth) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBasicShapeComponent* BasicShapeMesh;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UWidgetComponent* HealthBarComp;

	UPROPERTY(EditAnywhere, Category = "Widget")
	TSubclassOf<UHealthBarWidget> HealthBarClass;

	UPROPERTY(VisibleAnywhere, Category = "Widget")
	UHealthBarWidget* HealthBar;
};

