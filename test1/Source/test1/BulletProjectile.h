#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "BulletPool.h"
#include "BulletProjectile.generated.h"

UCLASS()
class TEST1_API ABulletProjectile : public AActor
{
	GENERATED_BODY()

public:
	ABulletProjectile();

	UFUNCTION(BlueprintCallable, Category = "Bullet")
		void SpawnFromPool(const FTransform& BulletTransform);

	UFUNCTION(BlueprintCallable, Category = "Bullet")
		void ReturnToPool();

	void SetMyPool(ABulletPool* owner) { mOwner = owner; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		class USphereComponent* CollisionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		class UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		class UStaticMeshComponent* MeshComp;

	UFUNCTION()
		void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
			UPrimitiveComponent* OtherComp, FVector NormalImpulse,
			const FHitResult& Hit);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Projectile")
		float LifeSpan = 1.5f;

	UPROPERTY()
		ABulletPool* mOwner;

private:
	FTimerHandle LifeSpanTimer;
};