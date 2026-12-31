#include "Components/HealthBarComponent.h"
#include "Components/WidgetComponent.h"
#include "Blueprint/HealthBarWidget.h"
#include "Utils/LoadHelper.h"

UHealthBarComponent::UHealthBarComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	HealthBarWidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidgetComp"));
	HealthBarWidgetComp->SetupAttachment(this);
	HealthBarWidgetComp->SetRelativeLocation(FVector(0.0f, 0.0f, OverHeight));
	HealthBarWidgetComp->SetWidgetSpace(EWidgetSpace::Screen);
	HealthBarWidgetComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void UHealthBarComponent::BeginPlay()
{
	Super::BeginPlay();

	FLoadHelper::LoadBlueprintClass(HealthBarWidgetClass, TEXT("/Game/W_HealthBar.W_HealthBar_C"));
	HealthBarWidget = CreateWidget<UHealthBarWidget>(GetWorld(), HealthBarWidgetClass);
	HealthBarWidgetComp->SetWidget(HealthBarWidget);
}

void UHealthBarComponent::UpdateHealthBar(bool resetCurHealth)
{
	if(resetCurHealth)
	{
		mCurHealth = mMaxHealth;
	}

	float percent = 0.0f;
	if(mMaxHealth != 0.0f) percent = mCurHealth / mMaxHealth;
	HealthBarWidget->SetProgressBarPercent(percent);

	HealthBarWidgetComp->SetRelativeLocation(FVector(0.0f, 0.0f, OverHeight));

	HealthBarWidgetComp->SetVisibility(mIsVisible);
}

void UHealthBarComponent::ShowActorName(const TCHAR* name)
{
	HealthBarWidget->SetTextBlockName(name);
}