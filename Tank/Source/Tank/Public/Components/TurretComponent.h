#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "TurretComponent.generated.h"

UCLASS()
class TANK_API UTurretComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	UTurretComponent();
	void RotationCompensation(float input);
	void TurnTo(FRotator target, float deltaTime);
	void OnRecoilRespond(const FRotator& direction, float recoil);
	void ShowMeshLineStroke(bool show);

	void SetMouseXInput(float input) { mMouseXInput = input; }

protected:
	virtual void BeginPlay() override;	
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret")
	class UStaticMeshComponent* TurretMesh;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UTankRecoilComponent* TurretRecoilComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Turret")
	float YawSensitivity = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Turret")
	float MaxTurnSpeed = 120.0f;

	UFUNCTION()
	void ResetMesh();

private:
	void RotateYaw(float yaw);

	float mMouseXInput = 0.0f;
};
