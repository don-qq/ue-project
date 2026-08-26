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
		void AddScore(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "Score")
		void ResetScore();

	UFUNCTION(BlueprintCallable, Category = "Score")
		int32 GetCurrentScore() const { return CurrentScore; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UTextRenderComponent* ScoreText;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
		void UpdateDisplay();

	UPROPERTY(EditAnywhere, Category = "Display")
		FString Prefix;

	int32 CurrentScore;
};