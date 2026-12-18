#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TankPlayerController.generated.h"

UCLASS()
class TANK_API ATankPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	void SetCrosshairActive(bool active);
	void SetFillProgress(float progress);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<class UUserWidget> CrosshairClass;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	class UUserWidget* Crosshair;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<class URingProgressWidget> RingProgressClass;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	class URingProgressWidget* RingProgress;

private:
	bool mIsCrosshairHide = true;
	float mFillProgress = 1.0f;
};

