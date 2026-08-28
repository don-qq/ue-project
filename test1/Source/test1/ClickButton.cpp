#include "ClickButton.h"
#include "Kismet/GameplayStatics.h"
#include "test1GameModeBase.h"

AClickButton::AClickButton()
{
	PrimaryActorTick.bCanEverTick = false;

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
	auto myGameMode = Cast<Atest1GameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
	myGameMode->AddScore();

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
	auto myGameMode = Cast<Atest1GameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
	if(myGameMode) myGameMode->ResetScore();
}