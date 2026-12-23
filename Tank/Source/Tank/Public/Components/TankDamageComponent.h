#pragma once
#include "Components/DamageSystemComponent.h"
#include "TankDamageComponent.generated.h"

UCLASS()
class TANK_API UTankDamageComponent : public UDamageSystemComponent
{
	GENERATED_BODY()

public:
	UTankDamageComponent(const FObjectInitializer& objectInit);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float delatTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;
	virtual void CauseDamage(class AActor* otherActor, const FHitResult& hit, class AController* controller) override;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float ImpactDamage = 20.0f;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float ImpactCooldown = 0.1f;

private:
	float mImpactTimer = 0.0f;
};

