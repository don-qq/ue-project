#pragma once
#include "Components/RecoilRespondComponent.h"
#include "RecoilMoveComponent.generated.h"

UCLASS()
class TANK_API URecoilMoveComponent : public URecoilRespondComponent
{
	GENERATED_BODY()

public:
	URecoilMoveComponent(const FObjectInitializer& objectInit);
	virtual void RecoilRespond(const FRotator& direction, float recoil);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

private:
	FVector mForward = FVector::ZeroVector;
	float mRecoilPos = 0.0f;
	float mRecoilVel = 0.0f;
};