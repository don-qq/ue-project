#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TankPlayerController.generated.h"

class AActor;
class UUserWidget;
class URingProgressWidget;
class UPlayerHUDWidget;

UCLASS()
class TANK_API ATankPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	void SetCrosshairActive(bool active);
	void SetFillProgress(float progress);
	void SetHUDNameText(const TCHAR* name);
	void SetHUDHealthBarPercent(float curHealth, float maxHealth);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float deltaTime) override;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> CrosshairClass;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	UUserWidget* Crosshair;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<URingProgressWidget> RingProgressClass;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	URingProgressWidget* RingProgress;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UPlayerHUDWidget> PlayerHUDWidgetClass;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	UPlayerHUDWidget* PlayerHUDWidget;

	UPROPERTY(EditAnywhere, Category = "UI")
	float ShowHealthBarTime = 1.5f;

private:
	void ShowAimedHealthBar();

	bool mIsCrosshairHide = true;
	float mFillProgress = 1.0f;
	float mShowHealthBarTimer = 0.0f;

	TWeakObjectPtr<AActor> mLastAimed = nullptr;
};

