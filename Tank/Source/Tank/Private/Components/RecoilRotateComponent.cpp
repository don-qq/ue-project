#include "Components/RecoilRotateComponent.h"
#include "Components/SceneComponent.h"
#include "Utils/DebugTool.h"

URecoilRotateComponent::URecoilRotateComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{}

void URecoilRotateComponent::BeginPlay()
{
	Super::BeginPlay();
}

void URecoilRotateComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);

	if (BindComp != nullptr && IsResponding == true)
	{
		AActor* owner = BindComp->GetOwner();
		if (owner == nullptr) return;

		float angAcc = -RecoilStiffness * mRecoilAngle - RecoilDamping * mRecoilAngVel;
		mRecoilAngVel += angAcc * deltaTime;
		float deltaAngle = mRecoilAngVel * deltaTime;
		mRecoilAngle += deltaAngle;

		if (FMath::Abs(mRecoilAngle) < 0.05f && FMath::Abs(mRecoilAngVel) < 0.1f)
		{
			OnCompRespondFinish.Broadcast();
			mRecoilAngle = 0.0f;
			mRecoilAngVel = 0.0f;
			IsResponding = false;
			return;
		}

		FTransform compInWorld = BindComp->GetComponentTransform();
		FTransform rootInWorld = owner->GetActorTransform();
		FTransform compInRoot = compInWorld * rootInWorld.Inverse();

		FQuat recoilQuat = FQuat(mAxis, FMath::DegreesToRadians(deltaAngle));
		FTransform recoilTran(recoilQuat, FVector::ZeroVector, FVector::OneVector);

		BindComp->SetWorldTransform(compInRoot * recoilTran * rootInWorld);
	}
}

void URecoilRotateComponent::RecoilRespond(const FRotator& direction, float recoil)
{
	mAxis = -direction.Quaternion().GetRightVector();

	float scale = FMath::Clamp(1.0f - FMath::Abs(direction.Pitch) / 70.0f, 0.3f, 1.0f);
	mRecoilAngVel += recoil * scale;

	IsResponding = true;
}