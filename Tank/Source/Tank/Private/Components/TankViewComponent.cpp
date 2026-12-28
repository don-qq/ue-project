#include "Components/TankViewComponent.h"
#include "Components/TankRecoilComponent.h"
#include "Utils/DebugTool.h"

UTankViewComponent::UTankViewComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	ViewRecoilComp = CreateDefaultSubobject<UTankRecoilComponent>(TEXT("ViewRecoilComp"));
	ViewRecoilComp->BindComponent(this);
	ViewRecoilComp->SetRecoilRotateFactor(0.1f);
	ViewRecoilComp->SetRecoilMoveFactor(1.5f);
}

void UTankViewComponent::BeginPlay()
{
	Super::BeginPlay();

	if(ViewRecoilComp != nullptr) ViewRecoilComp->OnFinishRespond.AddDynamic(this, &UTankViewComponent::ResetView);
}

void UTankViewComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);
}

void UTankViewComponent::RotationCompensation(float yaw, float pitch)
{
	if(yaw == 0.0f && pitch == 0.0f) return;

	Rotate(-yaw, -pitch);
}

void UTankViewComponent::OnRecoilRespond(const FRotator& direction, float recoil)
{
	if (ViewRecoilComp != nullptr) ViewRecoilComp->RecoilRespond(direction, recoil);
}

void UTankViewComponent::Rotate(float yaw, float pitch)
{
	Super::Rotate(yaw, pitch);

	mCurRotator.Yaw += yaw;
	mCurRotator.Pitch += pitch;
}

void UTankViewComponent::ResetView()
{
	FDebugTool::Print(TEXT("view"));
	SetRelativeLocation(FVector(0.0f, 0.0f, 51.0f));
	SetRelativeScale3D(FVector::OneVector);
	SetRelativeRotation(mCurRotator);
}