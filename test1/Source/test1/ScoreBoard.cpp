#include "ScoreBoard.h"
#include "Kismet/GameplayStatics.h"
#include "test1GameModeBase.h"

AScoreBoard::AScoreBoard()
{
	PrimaryActorTick.bCanEverTick = false;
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
	ScoreText->SetText(FText::FromString(TEXT("Score: 0")));
	ScoreText->SetTextRenderColor(FColor::Black);
	ScoreText->SetWorldSize(50);
	ScoreText->SetHorizontalAlignment(EHTA_Center);
}

void AScoreBoard::BeginPlay()
{
	Super::BeginPlay();

	UpdateDisplay();
}

void AScoreBoard::UpdateDisplay()
{
	auto myGameMode = Cast<Atest1GameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
	int32 currentScore = 0;
	if(myGameMode) currentScore = myGameMode->GetScore();

	FString NewText = Prefix + FString::FromInt(currentScore);
	ScoreText->SetText(FText::FromString(NewText));
}