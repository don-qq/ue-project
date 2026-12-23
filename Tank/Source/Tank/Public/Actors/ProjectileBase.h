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

	void SetShooter(AActor* shooter);

protected:
	virtual void BeginPlay() override;
	virtual void OnCompHit();

	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	class USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	class UBasicShapeComponent* BasicShapeComp;

	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	class UProjectileMovementComponent* ProjectileMove;

	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	class UProjectileDamageComponent* DamageComp;

	UPROPERTY(EditAnywhere, Category = "Projectile")
	float SphereRadius = 6.0f;

	UPROPERTY(EditAnywhere, Category = "LifeSpan")
	float LifeSpan = 5.0f;

	UPROPERTY(EditAnywhere, Category = "LifeSpan")
	float LifeSpanAfterHit = 0.01f;

	UFUNCTION()
	void HandleCompHit();
};

