#include "Components/TankRecoilComponent.h"
#include "Components/SceneComponent.h"
#include "Utils/DebugTool.h"
#include "Utils/VectorTool.h"
#include "GameFramework/Actor.h"

UTankRecoilComponent::UTankRecoilComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{}

void UTankRecoilComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UTankRecoilComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);

	if(BindComp != nullptr && IsResponding == true)
	{
		AActor* owner = BindComp->GetOwner();
		if (owner == nullptr) return;

		float angAcc = -RecoilStiffness * mRecoilAngle - RecoilDamping * mRecoilAngVel;
		mRecoilAngVel += angAcc * deltaTime;
		float deltaAngle = mRecoilAngVel * deltaTime;
		mRecoilAngle += deltaAngle;

		if (FMath::Abs(mRecoilAngle) < 0.05f && FMath::Abs(mRecoilAngVel) < 0.1f)
		{
			OnFinishRespond.Broadcast();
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

void UTankRecoilComponent::RecoilRespond(const FRotator& direction, float recoil)
{
	// FDebugTool::Print(TEXT("direction, ptich: %f, yaw: %f, roll: %f"), direction.Pitch, direction.Yaw, direction.Roll);
	mAxis = -direction.Quaternion().GetRightVector();

	// FDebugTool::Print(TEXT("axis, x: %f, y: %f, z: %f"), mAxis.X, mAxis.Y, mAxis.Z);
	mImpactFactor = FMath::Clamp(1.0f - FMath::Abs(direction.Pitch) / 70.0f, 0.3f, 1.0f);
	mRecoilAngVel += mImpactFactor * recoil;

	IsResponding = true;
}