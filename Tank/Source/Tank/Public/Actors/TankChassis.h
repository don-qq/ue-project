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
	virtual void Tick(float deltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* input) override;

	void SetForwardInput(float input) { mForwardInput = input; }
	void SetTurnInput(float input) { mTurnInput = input; }

	UFUNCTION(BlueprintCallable, Category = "Tank")
	void SetTurret(class UTurretComponent* comp) { Turret = comp; }

	UFUNCTION(BlueprintCallable, Category = "Tank")
	void SetGunBarrel(class UGunBarrelComponent* comp) { GunBarrel = comp; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tank")
	class UStaticMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tank")
	class UTurretComponent* Turret;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tank")
	class UGunBarrelComponent* GunBarrel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tank")
	float MoveSpeed = 400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tank")
	float TurnSpeed = 90.0f;
	
private:
	float mForwardInput = 0;
	float mTurnInput = 0;
};
