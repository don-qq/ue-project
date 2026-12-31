#include "Actors/PawnBase.h"
#include "Components/HealthComponent.h"
#include "Components/HealthBarComponent.h"
#include "Components/BasicShapeComponent.h"
#include "../TankPlayerController.h"

APawnBase::APawnBase(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	PrimaryActorTick.bCanEverTick = false;

	HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));

	HealthBarComp = CreateDefaultSubobject<UHealthBarComponent>(TEXT("HealthBarComp"));
	HealthBarComp->SetupAttachment(RootComponent);
}

void APawnBase::BeginPlay()
{
	Super::BeginPlay();

	float maxHealth = HealthComp->GetMaxHealth();

	HealthBarComp->SetIsVisible(false);
	HealthBarComp->SetOverHeight(120.0f);
	HealthBarComp->SetMaxHealth(maxHealth, true);
	HealthBarComp->ShowActorName(*GetName());

	ATankPlayerController* controller = Cast<ATankPlayerController>(GetController());
	if (controller)
	{
		controller->SetHUDNameText(*GetName());
		controller->SetHUDHealthBarPercent(maxHealth, maxHealth);
	}

	HealthComp->OnHealthChanged.AddDynamic(this, &APawnBase::HandleHealthChanged);
	HealthComp->OnDeath.AddDynamic(this, &APawnBase::HandleDeath);
}

void APawnBase::OnPawnHealthChanged(float newHealth, float deltaHealth)
{
	HealthBarComp->SetCurHealth(newHealth);

	ATankPlayerController* controller = Cast<ATankPlayerController>(GetController());
	if(controller)
	{
		controller->SetHUDHealthBarPercent(newHealth, HealthComp->GetMaxHealth());
	}
}

void APawnBase::OnPawnDeath()
{
	Destroy();
}

void APawnBase::ShowHealthBar(bool show)
{
	HealthBarComp->SetIsVisible(show);
	ShowMeshLineStroke(show);
}

void APawnBase::ShowMeshLineStroke(bool show)
{}