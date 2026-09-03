#include "test1GameModeBase.h"

Atest1GameModeBase::Atest1GameModeBase()
	: mCurrentScore(0)
{}

void Atest1GameModeBase::BeginPlay()
{
	Super::BeginPlay();

	if (BulletPoolClass)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		mBulletPool = GetWorld()->SpawnActor<AActor>(BulletPoolClass,
			FVector::ZeroVector, FRotator::ZeroRotator, Params);
	}

	OnDisplayScore(mCurrentScore);
	int ButtonNum = MaxButtonNum;
	while(ButtonNum--) OnSpawnButton(GetRandomButtonTransform());
}

void Atest1GameModeBase::AddScore()
{
	mCurrentScore += 1;
	OnDisplayScore(mCurrentScore);

	GetWorldTimerManager().SetTimer(mSpawnButtonTimer, 
		[this] {
			OnSpawnButton(GetRandomButtonTransform());
		},
		0.2f, false);
}

void Atest1GameModeBase::ResetScore()
{
	mCurrentScore = 0;
	OnDisplayScore(mCurrentScore);
}

FTransform Atest1GameModeBase::GetRandomButtonTransform() const
{
	float randomX = FMath::RandRange(-2000.f, -100.f);
	float randomY = FMath::RandRange(-1530.f, 960.f);
	FVector buttonPosition(randomX, randomY, 80.f);

	float randomYaw = FMath::RandRange(0.f, 360.f);
	FRotator buttonRotation(0.f, randomYaw, 0.f);

	return FTransform(buttonRotation, buttonPosition);
}