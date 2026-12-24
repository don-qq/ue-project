#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "Enums/EParticleBaseType.h"
#include "ParticleBaseComponent.generated.h"

UCLASS()
class TANK_API UParticleBaseComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UParticleBaseComponent(const FObjectInitializer& objectInit);

	void SetParticleType(EParticleType type) { ParticleType = type; }
	void Play(bool isPlay);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Particle")
	class UParticleSystemComponent* ParticleComp;

	UPROPERTY(EditAnywhere, Category = "Particle")
	EParticleType ParticleType = EParticleType::None;
};

