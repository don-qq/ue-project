#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeath, class AActor*, deadActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHealthChanged, class AActor*, targetActor, float, newHealth, float, deltaHealth);

UCLASS()
class TANK_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHealthComponent();

	void SetMaxHealth(float max) { MaxHealth = max; }
	float GetMaxHealth() { return MaxHealth; }

	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnDeath OnDeath;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Health")
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, Category = "Health")
	float CurrentHealth = 0.0f;

	UFUNCTION()
	void OnOwnerTakeAnyDamage(
		class AActor* damageActor,
		float damage,
		const UDamageType* damageType,
		class AController* instigatedBy,
		class AActor* causer
	);
};

