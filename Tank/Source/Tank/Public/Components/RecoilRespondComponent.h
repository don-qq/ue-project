#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RecoilRespondComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCompRespondFinish);

UCLASS()
class TANK_API URecoilRespondComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URecoilRespondComponent(const FObjectInitializer& objectInit);
	virtual void RecoilRespond(const FRotator& direction, float recoil);

	void BindComponent(class USceneComponent* comp) { BindComp = comp; }
	void SetRecoilStiffness(float stiffness) { RecoilStiffness = stiffness; }
	void SetRecoilDamping(float damping) { RecoilDamping = damping; }

	UPROPERTY(BlueprintAssignable)
	FOnCompRespondFinish OnCompRespondFinish;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class USceneComponent* BindComp;

	UPROPERTY(EditAnywhere, Category = "Recoil")
	float RecoilStiffness = 400.0f;

	UPROPERTY(EditAnywhere, Category = "Recoil")
	float RecoilDamping = 30.0f;

	bool IsResponding = false;
};