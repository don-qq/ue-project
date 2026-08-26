#include "ScoreBoard.h"

AScoreBoard::AScoreBoard()
{
	PrimaryActorTick.bCanEverTick = false;
	CurrentScore = 0;
	Prefix = "Score: ";

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	UStaticMeshComponent* BoardMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoardMesh"));
	BoardMesh->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMesh(TEXT("Engine/BasicShapes/Plane"));
	if (PlaneMesh.Succeeded())
	{
		BoardMesh->SetStaticMesh(PlaneMesh.Object);
	}

	ScoreText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("ScoreText"));
	ScoreText->SetupAttachment(RootComponent);
	ScoreText->SetRelativeLocation(FVector(0, 0, 10));
	ScoreText->SetRelativeRotation(FRotator(90, 0, 0));
	ScoreText->SetText(FText::FromString("Score: 0"));
	ScoreText->SetTextRenderColor(FColor::Black);
	ScoreText->SetWorldSize(50);
	ScoreText->SetHorizontalAlignment(EHTA_Center);

	UpdateDisplay();
}

void AScoreBoard::BeginPlay()
{
	Super::BeginPlay();
}

void AScoreBoard::AddScore(int32 Points)
{
	CurrentScore += Points;
	UpdateDisplay();
}

void AScoreBoard::ResetScore()
{
	CurrentScore = 0;
	UpdateDisplay();
}

void AScoreBoard::UpdateDisplay()
{
	FString NewText = Prefix + FString::FromInt(CurrentScore);
	ScoreText->SetText(FText::FromString(NewText));
}