#include "test1GameModeBase.h"
#include "ClickButton.h"

Atest1GameModeBase::Atest1GameModeBase()
	: mCurrentScore(0)
{}

void Atest1GameModeBase::BeginPlay()
{
	Super::BeginPlay();

	SpawnNewButton();
}

void Atest1GameModeBase::AddScore()
{
	mCurrentScore += 1;
	
	FTimerHandle spawnButtonTimer;
	GetWorldTimerManager().SetTimer(spawnButtonTimer, 
		this, &Atest1GameModeBase::SpawnNewButton, 
		0.2f, false);
}

void Atest1GameModeBase::ResetScore()
{
	mCurrentScore = 0;
}

void Atest1GameModeBase::SpawnNewButton()
{
	float randomX = FMath::RandRange(-2000.f, -100.f);
	float randomY = FMath::RandRange(-530.f, -40.f);
	FVector buttonPosition(randomX, randomY, 80.f);
	
	float randomYaw = FMath::RandRange(0.f, 360.f);
	FRotator buttonRotation(0.f, randomYaw, 0.f);

	FActorSpawnParameters spawnParams;
	spawnParams.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	auto NewButton = GetWorld()->SpawnActor<AClickButton>(buttonPosition, buttonRotation, spawnParams);
}