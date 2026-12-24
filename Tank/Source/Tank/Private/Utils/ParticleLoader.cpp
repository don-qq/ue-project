#include "Utils/ParticleLoader.h"
#include "Particles/ParticleSystemComponent.h"

const FString FParticleLoader::PARTICLE_ROOT = TEXT("/Game/");

const TMap<EParticleType, FString> FParticleLoader::ParticleRes = {
	{ EParticleType::ShellTrail, TEXT("M_ShellSpark.M_ShellSpark") },
	{ EParticleType::ShellExplosion, TEXT("M_ShellExplosion.M_ShellExplosion") },
	{ EParticleType::TankTrail, TEXT("M_ShellSpark.M_ShellSpark") },
};

UParticleSystem* FParticleLoader::LoadRes(UParticleSystemComponent* comp, EParticleType type)
{
	if (comp == nullptr) return nullptr;

	if (type == EParticleType::None)
	{
		comp->SetTemplate(nullptr);
	}

	else if (const FString* item = ParticleRes.Find(type))
	{
		FString path = PARTICLE_ROOT + *item;
		UParticleSystem* found = GetRes<UParticleSystem>(path);

		if (found != nullptr)
		{
			comp->SetTemplate(found);
			return found;
		}
	}

	return nullptr;
}