#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "CameraBaseComponent.generated.h"

UCLASS()
class TANK_API UCameraBaseComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UCameraBaseComponent(const FObjectInitializer& objectInit);
	
	void SetMouseXInput(float input) { mMouseXInput = input; }
	void SetMouseYInput(float input) { mMouseYInput = input; }
	
protected:
	virtual void BeginPlay();
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc);

	virtual void Rotate(float yaw, float pitch);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	FVector SpringArmLocation = FVector(-580.0f, 0, 350.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	FRotator CameraRotation = FRotator(-10.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta=( MinValue = 0 ))
	float SpringLength = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta=( MinValue = 0 ))
	float CameraLagSpeed = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float YawSensitivity = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float PitchSensitivity = 0.7f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float MinPitch = -20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float MaxPitch = 40.0f;

private:
	float mMouseXInput = 0.0f;
	float mMouseYInput = 0.0f;
};