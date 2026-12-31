#pragma once
#include "CoreMinimal.h"
#include "Actors/PawnBase.h"
#include "TankPawn.generated.h"

class UBoxComponent;
class UBasicShapeComponent;
class UTurretComponent;
class UGunBarrelComponent;
class UTankViewComponent;
class UTankDamageComponent;
class UTankRecoilComponent;
class UParticleBaseComponent;

UCLASS()
class TANK_API ATankPawn : public APawnBase
{
	GENERATED_BODY()

public:
	ATankPawn(const FObjectInitializer& objectInit);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float deltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* input) override;
	virtual void ShowMeshLineStroke(bool show) override;

	void UpdateForwardInput(float input) { mForwardInput = input; }
	void UpdateTurnInput(float input) { mTurnInput = input; }

	UFUNCTION()
	void HandleCompHit();

	UFUNCTION()
	void HandleShellShoot(const FRotator& direction, float recoil);

	UFUNCTION()
	void HandleRecoilFinish();

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBoxComponent* BoxCollisionComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBasicShapeComponent* ChassisMeshComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UTurretComponent* TurretComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UGunBarrelComponent* GunBarrelComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UTankViewComponent* ViewComp;
	
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UTankDamageComponent* DamageComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UTankRecoilComponent* RecoilComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UParticleBaseComponent* LeftTrailComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UParticleBaseComponent* RightTrailComp;

	UPROPERTY(EditAnywhere, Category = "Speed")
	float MoveSpeed = 400.0f;

	UPROPERTY(EditAnywhere, Category = "Speed")
	float TurnSpeed = 90.0f;

private:
	void CaculateCompInput(float deltaTime);

	float mForwardInput = 0.0f;
	float mTurnInput = 0.0f;
	bool mIsOnLand = false;
};