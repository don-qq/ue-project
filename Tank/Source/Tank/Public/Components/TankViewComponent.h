#pragma once
#include "CameraBaseComponent.h"
#include "TankViewComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TANK_API UTankViewComponent : public UCameraBaseComponent
{
	GENERATED_BODY()

public:
	UTankViewComponent();
	void RotationCompensation(float yaw, float pitch);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;
};

