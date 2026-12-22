#pragma once
#include "Actors/ProjectileBase.h"
#include "TankShell.generated.h"

UCLASS()
class TANK_API ATankShell : public AProjectileBase
{
	GENERATED_BODY()

public:
	ATankShell(const FObjectInitializer& objectInit);

protected:
	virtual void BeginPlay() override;
	virtual void CauseDamage(AActor* other, const FHitResult& hit, AController* controller) override;

	UPROPERTY(VisibleAnywhere, Category = "Shell")
	class UParticleSystemComponent* ShellSpark;

	UPROPERTY(VisibleAnywhere, Category = "Shell")
	class UParticleSystemComponent* ShellExplosion;

	UPROPERTY(EditAnywhere, Category = "Shell")
	class UParticleSystem* ShellSparkMat;

	UPROPERTY(EditAnywhere, Category = "Shell")
	class UParticleSystem* ShellExplosionMat;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float RadialDamage = 50.0f;

	UPROPERTY(EditAnywhere, Category = "Damage")
	float ExplosionRadius = 500.0f;
};

