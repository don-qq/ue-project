#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "TankPawn.generated.h"

UCLASS()
class TANK_API ATankPawn : public APawn
{
	GENERATED_BODY()

public:
	ATankPawn();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float deltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* input) override;

	void UpdateForwardInput(float input) { mForwardInput = input; }
	void UpdateTurnInput(float input) { mTurnInput = input; }

	UFUNCTION()
	void HandleCompHit();

	UFUNCTION()
	void HandleShellShoot(const FRotator& direction, float recoil);

	UFUNCTION()
	void HandleRecoilFinish();

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UBoxComponent* BoxCollisionComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UBasicShapeComponent* ChassisMeshComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UTurretComponent* TurretComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UGunBarrelComponent* GunBarrelComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UTankViewComponent* ViewComp;
	
	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UTankDamageComponent* DamageComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UTankRecoilComponent* RecoilComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UParticleBaseComponent* LeftTrailComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UParticleBaseComponent* RightTrailComp;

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