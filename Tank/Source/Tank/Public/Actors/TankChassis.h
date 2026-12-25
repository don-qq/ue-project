#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "TankChassis.generated.h"

UCLASS()
class TANK_API ATankChassis : public APawn
{
	GENERATED_BODY()

public:
	ATankChassis();
	
	void SetForwardInput(float input) { mForwardInput = input; }
	void SetTurnInput(float input) { mTurnInput = input; }

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float deltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* input) override;

	UPROPERTY(VisibleAnywhere, Category = "Tank")
	class UBoxComponent* CollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UTurretComponent* Turret;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UTankViewComponent* TankView;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UGunBarrelComponent* GunBarrel;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UTankDamageComponent* DamageComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UParticleBaseComponent* TankTrailLeft;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UParticleBaseComponent* TankTrailRight;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UTankRecoilComponent* TankRecoilComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tank")
	float MoveSpeed = 400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tank")
	float TurnSpeed = 90.0f;

	UFUNCTION()
	void HandleCompHit();

	UFUNCTION()
	void HandleShellShoot(const FRotator& direction, float recoil);

	UFUNCTION()
	void ResetMesh();
	
private:
	void CalculateComponentInput(float deltaTime);

	float mForwardInput = 0;
	float mTurnInput = 0;
	bool mHitFlag = false;
	bool mLastHitFlag = false;
};
