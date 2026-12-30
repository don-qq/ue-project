#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TankPlayerController.generated.h"

class AActor;

UCLASS()
class TANK_API ATankPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	void SetCrosshairActive(bool active);
	void SetFillProgress(float progress);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float deltaTime) override;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<class UUserWidget> CrosshairClass;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	class UUserWidget* Crosshair;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<class URingProgressWidget> RingProgressClass;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	class URingProgressWidget* RingProgress;

	UPROPERTY(EditAnywhere, Category = "UI")
	float ShowHealthBarTime = 1.5f;

private:
	void ShowAimedHealthBar();

	bool mIsCrosshairHide = true;
	float mFillProgress = 1.0f;
	float mShowHealthBarTimer = 0.0f;

	TWeakObjectPtr<AActor> mLastAimed = nullptr;
};

