#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/Actor.h"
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

	UFUNCTION(BlueprintImplementableEvent, Category = "Button")
		void OnSpawnButton(const FTransform& newButtonTransform);

	UFUNCTION(BlueprintImplementableEvent, Category = "Score")
		void OnDisplayScore(const int32 currentScore);

	UFUNCTION(BlueprintCallable, Category = "BulletPool")
		AActor* GetBulletPool() const { return mBulletPool; };

protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Button")
		FTransform GetRandomButtonTransform() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BulletPool")
		TSubclassOf<AActor> BulletPoolClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Button")
		int MaxButtonNum = 1;

private:
	int32 mCurrentScore;

	FTimerHandle mSpawnButtonTimer;

	UPROPERTY()
		AActor* mBulletPool;
};
