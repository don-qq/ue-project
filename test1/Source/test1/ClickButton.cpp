#include "ClickButton.h"
#include "Kismet/GameplayStatics.h"
#include "test1GameModeBase.h"
#include "Components/ProgressBar.h"

AClickButton::AClickButton()
	: MaxButtonHealth(2)
	, mButtonHealth(0)
	, mCanClick(true)
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	
	// Mesh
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

	// HealthBar
	HealthBarWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidget"));
	HealthBarWidget->SetupAttachment(RootComponent);
	HealthBarWidget->SetRelativeLocation(FVector(0, 0, 120));
	HealthBarWidget->SetWidgetSpace(EWidgetSpace::Screen);
	HealthBarWidget->SetDrawSize(FVector2D(200, 30));
}

void AClickButton::BeginPlay()
{
	Super::BeginPlay();

	mButtonHealth = MaxButtonHealth;
	UpdateHealthBar();
}

void AClickButton::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	GetWorldTimerManager().ClearTimer(mClickTimer);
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
	UpdateHealthBar();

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

void AClickButton::UpdateHealthBar()
{
	if (!HealthBarWidget) return;

	auto Widget = Cast<UUserWidget>(HealthBarWidget->GetWidget());
	if (!Widget) return;

	auto ProgressBar = Cast<UProgressBar>(Widget->GetWidgetFromName(TEXT("HealthProgressBar")));
	if (!ProgressBar) return;

	float Percent = mButtonHealth / (float)MaxButtonHealth;
	ProgressBar->SetPercent(FMath::Clamp(Percent, 0.0f, 1.0f));

	if (Percent > 0.75f)
	{
		ProgressBar->SetFillColorAndOpacity(FLinearColor::Green);
	}
	else if (Percent > 0.5f)
	{
		ProgressBar->SetFillColorAndOpacity(FLinearColor::Yellow);
	}
	else if (Percent > 0.25f)
	{
		ProgressBar->SetFillColorAndOpacity(FLinearColor(1.0f, 0.5f, 0.0f, 1.0f));
	}
	else
	{
		ProgressBar->SetFillColorAndOpacity(FLinearColor::Red);
	}
}