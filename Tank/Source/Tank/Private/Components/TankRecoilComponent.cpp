#include "Components/TankRecoilComponent.h"
#include "Components/RecoilRotateComponent.h"
#include "Components/RecoilMoveComponent.h"
#include "Utils/DebugTool.h"
#include "Utils/TimeTool.h"

UTankRecoilComponent::UTankRecoilComponent()
{
	RecoilRotateComp = CreateDefaultSubobject<URecoilRotateComponent>(TEXT("RecoilRotateComp"));
	RecoilMoveComp = CreateDefaultSubobject<URecoilMoveComponent>(TEXT("RecoilMoveComp"));
}

void UTankRecoilComponent::BeginPlay()
{
	Super::BeginPlay();

	if(RecoilRotateComp != nullptr)
	{
		RecoilRotateComp->BindComponent(BindComp);
		RecoilRotateComp->OnCompRespondFinish.AddDynamic(this, &UTankRecoilComponent::RotateFinish);
	}

	if(RecoilMoveComp != nullptr)
	{
		RecoilMoveComp->BindComponent(BindComp);
		RecoilMoveComp->OnCompRespondFinish.AddDynamic(this, &UTankRecoilComponent::MoveFinish);
	}
}

void UTankRecoilComponent::RecoilRespond(const FRotator& direction, float recoil)
{
	if(RecoilRotateComp != nullptr && mIsRotateFinish == true)
	{
		mIsRotateFinish = false;
		RecoilRotateComp->RecoilRespond(direction, recoil * RecoilRotateFactor);
	}

	if(RecoilMoveComp != nullptr && mIsMoveFinish == true)
	{
		FTimeTool::TimeOut(GetWorld(), 0.05f, [this, direction, recoil](){
			mIsMoveFinish = false;
			RecoilMoveComp->RecoilRespond(direction, recoil * RecoilMoveFactor);
		});
	}
}

void UTankRecoilComponent::AllFinish()
{
	FDebugTool::Print(TEXT("finish"));
	if(mIsRotateFinish == true && mIsMoveFinish == true)
	{
		FDebugTool::Print(TEXT("all finish"));
		OnFinishRespond.Broadcast();
	}
}