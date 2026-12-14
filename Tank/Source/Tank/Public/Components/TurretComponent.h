#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "TurretComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TANK_API UTurretComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	UTurretComponent();
	void RotationCompensation(float input);
	void TurnTo(FRotator target, float deltaTime);

	void SetMouseXInput(float input) { mMouseXInput = input; }

protected:
	virtual void BeginPlay() override;	
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret")
	class UStaticMeshComponent* TurretMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Turret")
	float YawSensitivity = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Turret")
	float MaxTurnSpeed = 120.0f;

private:
	void RotateYaw(float yaw);

	float mMouseXInput = 0.0f;
};
