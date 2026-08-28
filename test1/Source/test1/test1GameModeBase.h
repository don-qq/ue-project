#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "test1GameModeBase.generated.h"

UCLASS()
class TEST1_API Atest1GameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	Atest1GameModeBase();

	UFUNCTION(BlueprintCallable, Category = "Score")
		void AddScore();

	UFUNCTION(BlueprintCallable, Category = "Score")
		void ResetScore();

	UFUNCTION(BlueprintCallable, Category = "Score")
		int32 GetScore() const { return mCurrentScore; }

private:
	int32 mCurrentScore;
};
