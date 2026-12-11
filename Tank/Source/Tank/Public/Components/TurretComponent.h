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

	void SetMouseXInput(float input) { mMouseXInput = input; }

	UFUNCTION(BlueprintCallable, Category = "Turret")
	void SetTurretMesh(class UStaticMeshComponent* comp) { TurretMesh = comp; }

protected:
	virtual void BeginPlay() override;	
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret")
	class UStaticMeshComponent* TurretMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Turret")
	float YawSensitivity = 0.8f;

private:
	void RotateYaw(float yaw);

	float mMouseXInput = 0.0f;
};
