#pragma once
#include "Components/RecoilRespondComponent.h"
#include "TankRecoilComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFinishRespond);

UCLASS()
class TANK_API UTankRecoilComponent : public URecoilRespondComponent
{
	GENERATED_BODY()

public:
	UTankRecoilComponent(const FObjectInitializer& objectInit);
	virtual void RecoilRespond(const FRotator& direction, float recoil) override;

	UPROPERTY(BlueprintAssignable)
	FOnFinishRespond OnFinishRespond;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

	UPROPERTY(EditAnywhere, Category = "Recoil")
	float RecoilStiffness = 400.0f;

	UPROPERTY(EditAnywhere, Category = "Recoil")
	float RecoilDamping = 30.0f;

private:
	FVector mAxis = FVector();
	float mImpactFactor = 0.0f;
	float mRecoilAngVel = 0.0f;
	float mRecoilAngle = 0.0f;
};