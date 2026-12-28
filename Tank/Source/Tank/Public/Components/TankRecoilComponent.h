#pragma once
#include "Components/ActorComponent.h"
#include "TankRecoilComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFinishRespond);

UCLASS()
class TANK_API UTankRecoilComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTankRecoilComponent();
	void RecoilRespond(const FRotator& direction, float recoil);

	void BindComponent(class USceneComponent* comp) { BindComp = comp; }
	void SetRecoilRotateFactor(float factor) { RecoilRotateFactor = factor; }
	void SetRecoilMoveFactor(float factor) { RecoilMoveFactor = factor; }

	UPROPERTY(BlueprintAssignable)
	FOnFinishRespond OnFinishRespond;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class USceneComponent* BindComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class URecoilRotateComponent* RecoilRotateComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class URecoilMoveComponent* RecoilMoveComp;

	UPROPERTY(EditAnywhere, Category = "Recoil")
	float RecoilRotateFactor = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Recoil")
	float RecoilMoveFactor = 1.0f;

private:
	UFUNCTION()
	void RotateFinish() { mIsRotateFinish = true; AllFinish(); }

	UFUNCTION()
	void MoveFinish() { mIsMoveFinish = true; AllFinish(); }

	void AllFinish();

	bool mIsRotateFinish = true;
	bool mIsMoveFinish = true;
};