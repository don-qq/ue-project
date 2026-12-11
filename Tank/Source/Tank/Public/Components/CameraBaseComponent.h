#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "CameraBaseComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TANK_API UCameraBaseComponent : public USceneComponent
{
public:
	UCameraBaseComponent();
	
	void SetMouseXInput(float input) { mMouseXInput = input; }
	void SetMouseYInput(float input) { mMouseYInput = input; }
	
protected:
	virtual void BeginPlay();
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* Camera;

	UPROPERTY(EditDefaultOnly, BlueprintReadOnly, Category = "Camera")
	FVector SpringArmLocation = FVector(-580.0f, 0, 350.0f);

	UPROPERTY(EditDefaultOnly, BlueprintReadOnly, Category = "Camera")
	FRotator CameraRotation = FRotator(0.0f, -10.0f, 0.0f);

	UPROPERTY(EditDefaultOnly, BlueprintReadOnly, Category = "Camera", meta=( MinValue = 0 ))
	float SpringLength = 300.0f;

	UPROPERTY(EditDefaultOnly, BlueprintReadOnly, Category = "Camera", meta = ( MinValue = 0 ))
	float CameraLagSpeed = 6.0f;

private:
	float mMouseXInput;
	float mMouseYInput;
};