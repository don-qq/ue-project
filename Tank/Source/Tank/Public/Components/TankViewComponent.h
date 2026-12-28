#pragma once
#include "CameraBaseComponent.h"
#include "TankViewComponent.generated.h"

UCLASS()
class TANK_API UTankViewComponent : public UCameraBaseComponent
{
	GENERATED_BODY()

public:
	UTankViewComponent(const FObjectInitializer& objectInit);
	void RotationCompensation(float yaw, float pitch);
	void OnRecoilRespond(const FRotator& direction, float recoil);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;
	virtual void Rotate(float yaw, float pitch) override;

	UFUNCTION()
	void ResetView();

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UTankRecoilComponent* ViewRecoilComp;

private:
	FRotator mCurRotator = FRotator::ZeroRotator;
};

