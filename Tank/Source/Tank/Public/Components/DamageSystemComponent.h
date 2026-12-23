#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Enums/EBasicShapeTypes.h"
#include "DamageSystemComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCompHit);

UCLASS()
class TANK_API UDamageSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDamageSystemComponent();
	void SetCollisionSize(float size);

	class UPrimitiveComponent* GetCollisionComp() { return CollisionComp; }
	void SetDamageCauser(class AActor* causer) { DamageCauser = causer; }
	void SetIsExplodable(bool is) { IsExplodable = is; }

	UPROPERTY(BlueprintAssignable, Category = "Damage")
	FOnCompHit OnCompHit;

protected:
	virtual void BeginPlay() override;
	virtual void CauseDamage(class AActor* otherActor, const FHitResult& hit, class AController* controller);

	UPROPERTY(VisibleAnywhere, Category = "Collision")
	class UPrimitiveComponent* CollisionComp;

	UPROPERTY(EditAnywhere, Category = "Collision")
	ECollisionType CollisionType = ECollisionType::Sphere;

	UPROPERTY(EditAnywhere, Category = "Collision")
	float CollisionSize = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float DirectDamage = 80.0f;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float RadialDamage = 50.0f;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float ExplosionRadius = 500.0f;

	UPROPERTY(EditAnywhere, Category = "Damage")
	bool IsExplodable = false;

	UPROPERTY(VisibleAnywhere, Category = "Damage")
	class AActor* DamageCauser = nullptr;

	UFUNCTION()
	void HandleComponentHit(
		UPrimitiveComponent* hitComp, 
		AActor* otherActor, 
		UPrimitiveComponent* otherComp, 
		FVector normalImpulse, 
		const FHitResult& hit
	);

private:
	bool mHasHit = false;
};

