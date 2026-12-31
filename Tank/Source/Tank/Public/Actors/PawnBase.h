#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PawnBase.generated.h"

class UHealthComponent;
class UHealthBarComponent;

UCLASS()
class TANK_API APawnBase : public APawn
{
	GENERATED_BODY()

public:
	APawnBase(const FObjectInitializer& objectInit);

	void ShowHealthBar(bool show);
	
protected:
	virtual void BeginPlay() override;
	virtual void OnPawnHealthChanged(float newHealth, float deltaHealth);
	virtual void OnPawnDeath();
	virtual void ShowMeshLineStroke(bool show);

	UFUNCTION()
	void HandleHealthChanged(AActor* target, float newHealth, float deltaHealth) { if(target == this) OnPawnHealthChanged(newHealth, deltaHealth); }

	UFUNCTION()
	void HandleDeath(AActor* target) { if(target == this) OnPawnDeath(); }

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UHealthComponent* HealthComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UHealthBarComponent* HealthBarComp;

	UPROPERTY(EditAnywhere, Category = "Health")
	bool HealthEnabled = true;
};