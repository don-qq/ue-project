#include "TankPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/RingProgressWidget.h"

void ATankPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if(CrosshairClass != nullptr)
	{
		Crosshair = CreateWidget<UUserWidget>(this, CrosshairClass);
		SetCrosshairActive(true);
	}

	if (RingProgressClass != nullptr)
	{
		RingProgress = CreateWidget<URingProgressWidget>(this, RingProgressClass);
		RingProgress->AddToViewport();
		SetFillProgress(0.0f);
	}
}

void ATankPlayerController::SetCrosshairActive(bool active)
{
	if(mIsCrosshairHide == !active) return;
	mIsCrosshairHide = !active;

	if(Crosshair != nullptr)
	{
		if(active == true) Crosshair->AddToViewport();
		else Crosshair->RemoveFromViewport();
	}
}

void ATankPlayerController::SetFillProgress(float progress)
{
	if(FMath::IsNearlyEqual(progress, mFillProgress)) return;
	mFillProgress = progress;

	if(RingProgress != nullptr) RingProgress->SetProgress(progress);
}