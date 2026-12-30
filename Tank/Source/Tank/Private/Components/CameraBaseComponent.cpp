#include "Components/CameraBaseComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

UCameraBaseComponent::UCameraBaseComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryComponentTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(this);
	SpringArm->SetRelativeLocation(FVector(-580.0f, 0, 350.0f));

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	Camera->SetRelativeRotation(FRotator(-7.0f, 0.0f, 0.0f));
}

void UCameraBaseComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UCameraBaseComponent::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* tickFunc)
{
	Super::TickComponent(deltaTime, tickType, tickFunc);

	float yaw = mMouseXInput * YawSensitivity;
	float pitch = mMouseYInput * PitchSensitivity;
	Rotate(yaw, pitch);
}

void UCameraBaseComponent::Rotate(float yaw, float pitch)
{
	FRotator rot = GetRelativeRotation();
	rot.Yaw += yaw;
	rot.Pitch += pitch;
	rot.Pitch = FMath::ClampAngle(rot.Pitch, MinPitch, MaxPitch);

	SetRelativeRotation(rot);
}