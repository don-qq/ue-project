#include "Components/ParticleBaseComponent.h"
#include "Particles/ParticleSystemComponent.h"
#include "Utils/ParticleLoader.h"

UParticleBaseComponent::UParticleBaseComponent(const FObjectInitializer& objectInit)
: Super(objectInit)
{
	ParticleComp = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ParticleComponent"));
	ParticleComp->SetupAttachment(this);
	ParticleComp->bAutoActivate = false;

}

void UParticleBaseComponent::BeginPlay()
{
	Super::BeginPlay();

	FParticleLoader::LoadRes(ParticleComp, ParticleType);
}

void UParticleBaseComponent::Play(bool isPlay)
{
	if(ParticleComp == nullptr) return;

	if(isPlay == true)
	{
		ParticleComp->Activate();
	}

	else
	{
		ParticleComp->Deactivate();
	}
}