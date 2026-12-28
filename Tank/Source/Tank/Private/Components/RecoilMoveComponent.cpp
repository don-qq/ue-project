#include "Components/RecoilMoveComponent.h"
#include "Components/SceneComponent.h"
#include "Utils/DebugTool.h"

URecoilMoveComponent::URecoilMoveComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{}

void URecoilMoveComponent::BeginPlay()
{
	Super::BeginPlay();
}

void URecoilMoveComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);

	if(BindComp != nullptr && IsResponding == true)
	{
		AActor* owner = BindComp->GetOwner();
		if(owner == nullptr) return;

		float acceleration = -(RecoilStiffness * mRecoilPos + RecoilDamping * mRecoilVel);
		mRecoilVel += acceleration * deltaTime;
		float deltaPos = mRecoilVel * deltaTime;
		mRecoilPos += deltaPos;

		if (FMath::Abs(mRecoilPos) < 0.05f && FMath::Abs(mRecoilVel) < 0.1f)
		{
			OnCompRespondFinish.Broadcast();
			mRecoilVel = 0.0f;
			mRecoilPos = 0.0f;
			IsResponding = false;
			return;
		}

		FTransform compInWorld = BindComp->GetComponentTransform();
		FTransform rootInWorld = owner->GetActorTransform();
		FTransform compInRoot = compInWorld * rootInWorld.Inverse();

		FVector recoilMove = mForward * deltaPos;
		FTransform recoilTran = FTransform(FRotator::ZeroRotator, recoilMove, FVector::OneVector);

		BindComp->SetWorldTransform(compInRoot * recoilTran * rootInWorld);
	}
}

void URecoilMoveComponent::RecoilRespond(const FRotator& direction, float recoil)
{
	mForward = -direction.Vector();

	float scale = FMath::Clamp(1.0f - FMath::Abs(direction.Pitch) / 70.0f, 0.3f, 1.0f);
	mRecoilVel = recoil * scale;

	IsResponding = true;
}