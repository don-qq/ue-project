#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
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

protected:
	virtual void BeginPlay() override;

	FTimerHandle mClickTimer;
};