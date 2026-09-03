#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "ClickButton.generated.h"

UCLASS()
class TEST1_API AClickButton : public AActor
{
	GENERATED_BODY()

public:
	AClickButton();

	UFUNCTION(BlueprintCallable, Category = "Button")
		void OnButtonClicked();

	UFUNCTION(BlueprintCallable, Category = "Button")
		void OnResetScore();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* ButtonMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
		UWidgetComponent* HealthBarWidget;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable, Category = "Health")
		void UpdateHealthBar();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
		int MaxButtonHealth = 2;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Health")
		int mButtonHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Button")
		bool mCanClick;

	FTimerHandle mClickTimer;
};