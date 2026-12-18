#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProjectileBase.generated.h"

UCLASS()
class TANK_API AProjectileBase : public AActor
{
	GENERATED_BODY()

public:
	AProjectileBase(const FObjectInitializer& objectInit);

	void SetShooter(AActor* shooter) { Shooter = shooter; }

protected:
	virtual void BeginPlay() override;
	virtual void CauseDamage(AActor* otherActor, const FHitResult& hit, AController* controller);
	
	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	class USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	class UStaticMeshComponent* ProjectileMesh;

	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	class UProjectileMovementComponent* ProjectileMove;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float DirectDamage = 80.0f;

	UPROPERTY(EditAnywhere, Category = "LifeSpan")
	float LifeSpan = 5.0f;

	UPROPERTY(EditAnywhere, Category = "LifeSpan")
	float LifeSpanAfterHit = 0.01f;

	UPROPERTY()
	AActor* Shooter = nullptr;

	UFUNCTION()
	void OnHitCallback(UPrimitiveComponent* hitComp, AActor* otherActor, UPrimitiveComponent* otherComp, FVector normalImpulse, const FHitResult& hit);

private:
	bool mHasExploded = false;
};

