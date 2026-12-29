#include "Actors/BasicShapeActor.h"
#include "Components/BasicShapeComponent.h"
#include "Components/WidgetComponent.h"
#include "Utils/LoadHelper.h"
#include "Blueprint/HealthBarWidget.h"
#include "Components/HealthComponent.h"

ABasicShapeActor::ABasicShapeActor(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	BasicShapeMesh = CreateDefaultSubobject<UBasicShapeComponent>(TEXT("BasicShapeMesh"));
	RootComponent = BasicShapeMesh;

	HealthBarComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarComp"));
	HealthBarComp->SetupAttachment(RootComponent);
	HealthBarComp->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
	HealthBarComp->SetWidgetSpace(EWidgetSpace::Screen);
	HealthBarComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ABasicShapeActor::BeginPlay()
{
	Super::BeginPlay();

	FLoadHelper::LoadBlueprintClass<UHealthBarWidget>(HealthBarClass, TEXT("/Game/W_HealthBar.W_HealthBar_C"));
	HealthBar = CreateWidget<UHealthBarWidget>(GetWorld(), HealthBarClass);
	HealthBar->SetProgressBar(1.0f);
	HealthBarComp->SetWidget(HealthBar);
}

void ABasicShapeActor::OnActorHealthChanged(float newHealth, float deltaHealth)
{
	float maxHealth = ActorHealth->GetMaxHealth();
	float percent = FMath::Clamp(newHealth / maxHealth, 0.0f, 1.0f);
	HealthBar->SetProgressBar(percent);
}