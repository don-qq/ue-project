#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "GunBarrelComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TANK_API UGunBarrelComponent : public USceneComponent 
{
	GENERATED_BODY()

public:
	UGunBarrelComponent();

	void SetMouseYInput(float input) { mMouseYInput = input; }

	UFUNCTION(BlueprintCallable, Category = "GunBarrel")
	void SetGunBarrelMesh(class UStaticMeshComponent* comp) { GunBarrelMesh = comp; }

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	class UStaticMeshComponent* GunBarrelMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	float PitchSensitivity = 0.7f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	float MinPitch = -20.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GunBarrel")
	float MaxPitch = 40.0f;

private:
	float mMouseYInput = 0.0f;
};