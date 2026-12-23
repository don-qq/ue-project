#pragma once
#include "Components/DamageSystemComponent.h"
#include "ProjectileDamageComponent.generated.h"

UCLASS()
class TANK_API UProjectileDamageComponent : public UDamageSystemComponent
{
	GENERATED_BODY()

public:
	UProjectileDamageComponent(const FObjectInitializer& objectInit);

	void SetIsExplodable(bool is) { IsExplodable = is; }

protected:
	virtual void BeginPlay() override;
	virtual void CauseDamage(class AActor* otherActor, const FHitResult& hit, class AController* controller) override;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float DirectDamage = 80.0f;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float RadialDamage = 50.0f;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float ExplosionRadius = 500.0f;

	UPROPERTY(EditAnywhere, Category = "Damage")
	bool IsExplodable = false;

private:
	bool mHasHit = false;
};

