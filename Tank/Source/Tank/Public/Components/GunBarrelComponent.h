#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "GunBarrelComponent.generated.h"

UCLASS()
class TANK_API UGunBarrelComponent : public USceneComponent 
{
	GENERATED_BODY()

public:
	UGunBarrelComponent();
	void TurnTo(FRotator target, float deltaTime);
	void ShootShell();

	void SetMouseYInput(float input) { mMouseYInput = input; }

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	class UStaticMeshComponent* GunBarrelMesh;

	UPROPERTY(EditAnywhere, Category = "GunBarrel")
	TSubclassOf<class ATankShell> ShellClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	float PitchSensitivity = 0.7f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	float MinPitch = -20.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	float MaxPitch = 40.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	float MaxTurnSpeed = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	float ShootShellCooldown = 2.0f;

	UPROPERTY()
	class ATankPlayerController* TankController;

private:
	float mMouseYInput = 0.0f;
	float mShootShellTimer = 0.0f;
};