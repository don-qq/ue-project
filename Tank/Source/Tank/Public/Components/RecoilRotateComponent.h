#pragma once
#include "Components/RecoilRespondComponent.h"
#include "RecoilRotateComponent.generated.h"

UCLASS()
class TANK_API URecoilRotateComponent : public URecoilRespondComponent
{
	GENERATED_BODY()

public:
	URecoilRotateComponent(const FObjectInitializer& objectInit);
	virtual void RecoilRespond(const FRotator& direction, float recoil);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

private:
	FVector mAxis = FVector();
	float mRecoilAngVel = 0.0f;
	float mRecoilAngle = 0.0f;
};