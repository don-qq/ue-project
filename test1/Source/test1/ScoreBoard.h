#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TextRenderComponent.h"
#include "ScoreBoard.generated.h"

UCLASS()
class TEST1_API AScoreBoard : public AActor
{
	GENERATED_BODY()

public:
	AScoreBoard();

	UFUNCTION(BlueprintCallable, Category = "Score")
		void UpdateDisplay();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UTextRenderComponent* ScoreText;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Display")
		FString Prefix;
};