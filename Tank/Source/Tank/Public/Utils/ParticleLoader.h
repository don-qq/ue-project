#pragma once
#include "Utils/LoadHelper.h"
#include "Enums/EParticleBaseType.h"

class FParticleLoader : public FLoadHelper
{
public:
	static class UParticleSystem* LoadRes(class UParticleSystemComponent* comp, EParticleType type);

private:
	static const FString PARTICLE_ROOT;
	static const TMap<EParticleType, FString> ParticleRes;
};