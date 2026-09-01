#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BulletPool.generated.h"

UCLASS()
class TEST1_API ABulletPool : public AActor
{
	GENERATED_BODY()
		
public:
	ABulletPool();

	UFUNCTION(BlueprintCallable, Category = "BulletPool")
		void InitializePool();

	UFUNCTION(BlueprintCallable, Category = "BulletPool")
		AActor* GetBullet();

	UFUNCTION(BlueprintCallable, Category = "BulletPool")
		void ReturnBullet(AActor* bullet);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BulletPool")
		TSubclassOf<AActor> BulletClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BulletPool")
		int32 PoolSize;

	UPROPERTY()
		TArray<AActor*> BulletPool;

	TArray<int32> AvailableIndices;
};