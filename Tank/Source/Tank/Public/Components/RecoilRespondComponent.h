#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RecoilRespondComponent.generated.h"

UCLASS()
class TANK_API URecoilRespondComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URecoilRespondComponent(const FObjectInitializer& objectInit);
	virtual void RecoilRespond(const FRotator& direction, float recoil);

	void BindComponent(class USceneComponent* comp) { BindComp = comp; }

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class USceneComponent* BindComp;

	bool IsResponding = false;
};