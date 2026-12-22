#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorBase.generated.h"

UCLASS()
class TANK_API AActorBase : public AActor
{
	GENERATED_BODY()

public:
	AActorBase(const FObjectInitializer& objectInit);

protected:
	virtual void BeginPlay() override;
	virtual void OnActorHealthChanged(float newHealth, float deltaHealth);
	virtual void OnActorDeath();

	UPROPERTY(EditAnywhere, Category = "Health")
	bool HasHealth = true;

	UPROPERTY(VisibleAnywhere, Category = "Health")
	class UHealthComponent* ActorHealth;

	UFUNCTION()
	void HandleHealthChanged(AActor* targetActor, float newHealth, float deltaHealth);

	UFUNCTION()
	void HandleDeath(AActor* deadActor);
};

