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
	UDamageSystemComponent(const FObjectInitializer& objectInit);

	void SetCollision(class UPrimitiveComponent* comp) { CollisionComp = comp; }
	void SetDamageCauser(class AActor* causer) { DamageCauser = causer; }

	UPROPERTY(BlueprintAssignable, Category = "Damage")
	FOnCompHit OnCompHit;

protected:
	virtual void BeginPlay() override;
	virtual void CauseDamage(class AActor* otherActor, const FHitResult& hit, class AController* controller) {}

	UPROPERTY(VisibleAnywhere, Category = "Collision")
	class UPrimitiveComponent* CollisionComp;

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
};

