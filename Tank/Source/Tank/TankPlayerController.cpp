#include "TankPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/RingProgressWidget.h"
#include "Engine/World.h"
#include "Actors/BasicShapeActor.h"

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

void ATankPlayerController::Tick(float deltaTime)
{
	Super::Tick(deltaTime);

	mShowHealthBarTimer -= deltaTime;
	ShowAimedHealthBar();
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

void ATankPlayerController::ShowAimedHealthBar()
{
	FVector viewLocation;
	FRotator viewRotation;
	GetPlayerViewPoint(viewLocation, viewRotation);
	const FVector traceEnd = viewLocation + viewRotation.Vector() * 6000.0f;

	FCollisionQueryParams params;
	params.AddIgnoredActor(this);
	
	APawn* pawn = GetPawn();
	if(pawn) params.AddIgnoredActor(pawn);

	FHitResult hit;
	FCollisionShape box = FCollisionShape::MakeBox(FVector(5.0f, 100.0f, 50.0f));
	GetWorld()->SweepSingleByChannel(hit, viewLocation, traceEnd, viewRotation.Quaternion(), ECC_Visibility, box, params);

	ABasicShapeActor* target = Cast<ABasicShapeActor>(hit.GetActor());
	if(target)
	{
		ABasicShapeActor* last = Cast<ABasicShapeActor>(mLastAimed.Get());
		if(last != target)
		{
			if(last) last->ShowHealthBar(false);
			target->ShowHealthBar(true);
		}
		
		mShowHealthBarTimer = ShowHealthBarTime;
		mLastAimed = target;
	}

	if(mShowHealthBarTimer < 0.0f)
	{
		auto close = [this](){ mLastAimed = nullptr; };

		ABasicShapeActor* last = Cast<ABasicShapeActor>(mLastAimed.Get());
		if(last)
		{
			last->ShowHealthBar(false);
			close();
		}
	}
}