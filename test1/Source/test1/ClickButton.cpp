#include "ClickButton.h"
#include "ScoreBoard.h"

AClickButton::AClickButton()
{
	PrimaryActorTick.bCanEverTick = false;
	ScorePreClick = 1;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	
	ButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ButtonMesh"));
	ButtonMesh->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube"));
	if (CubeMesh.Succeeded())
	{
		ButtonMesh->SetStaticMesh(CubeMesh.Object);
	}

	ButtonMesh->SetCollisionProfileName(FName("BlockAllDynamic"));
	ButtonMesh->SetGenerateOverlapEvents(true);
}

void AClickButton::BeginPlay()
{
	Super::BeginPlay();
}

void AClickButton::OnButtonClicked()
{
	ScoreBoardRef->AddScore(ScorePreClick);

	SetActorScale3D(FVector(0.8f, 0.8f, 0.8f));

	GetWorldTimerManager().SetTimer(mClickTimer,
		[this]() {
			SetActorScale3D(FVector(1.0f, 1.0f, 1.0f));
		},
		0.1f, false
	);
}

void AClickButton::OnResetScore()
{
	ScoreBoardRef->ResetScore();
}