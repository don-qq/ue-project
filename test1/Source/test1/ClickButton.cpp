#include "ClickButton.h"
#include "Kismet/GameplayStatics.h"
#include "test1GameModeBase.h"

AClickButton::AClickButton()
	: mButtonHealth(2)
	, mCanClick(true)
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

	static ConstructorHelpers::FObjectFinder<UMaterial> WhiteMat(TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	if (WhiteMat.Succeeded())
	{
		ButtonMesh->SetMaterial(0, WhiteMat.Object);
	}

	ButtonMesh->SetCollisionProfileName(FName("BlockAllDynamic"));
	ButtonMesh->SetGenerateOverlapEvents(true);

	ButtonMesh->SetRelativeScale3D(FVector(1.1f, 1.1f, 1.1f));
}

void AClickButton::BeginPlay()
{
	Super::BeginPlay();
}

void AClickButton::OnButtonClicked()
{
	if (mCanClick == false) return;

	mButtonHealth -= 1;
	if (mButtonHealth <= 0)
	{
		auto myGameMode = Cast<Atest1GameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
		myGameMode->AddScore();
		
		GetWorldTimerManager().ClearTimer(mClickTimer);
		Destroy();
		return;
	}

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