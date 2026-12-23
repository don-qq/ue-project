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
	virtual void OnCompHit() override;

	UPROPERTY(VisibleAnywhere, Category = "Shell")
	class UParticleSystemComponent* ShellSpark;

	UPROPERTY(VisibleAnywhere, Category = "Shell")
	class UParticleSystemComponent* ShellExplosion;

	UPROPERTY(EditAnywhere, Category = "Shell")
	class UParticleSystem* ShellSparkMat;

	UPROPERTY(EditAnywhere, Category = "Shell")
	class UParticleSystem* ShellExplosionMat;
};

