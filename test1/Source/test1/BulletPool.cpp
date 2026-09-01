#include "BulletPool.h"
#include "BulletProjectile.h"

ABulletPool::ABulletPool()
	: PoolSize(100)
{
	PrimaryActorTick.bCanEverTick = false;
}

void ABulletPool::BeginPlay()
{
	Super::BeginPlay();

	InitializePool();
}

void ABulletPool::InitializePool()
{
	if (!BulletClass) return;
	
	FVector HideLocation = FVector(0, 0, -10000.f);
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	BulletPool.Reserve(PoolSize);
	for (int i = 0; i < PoolSize; ++i)
	{
		AActor* bullet = GetWorld()->SpawnActor<AActor>(BulletClass, HideLocation, FRotator::ZeroRotator, Params);
		if (bullet)
		{
			if (BulletClass->IsChildOf(ABulletProjectile::StaticClass()))
			{
				auto myBullet = Cast<ABulletProjectile>(bullet);
				myBullet->SetMyPool(this);
			}
			
			bullet->SetActorHiddenInGame(true);
			bullet->SetActorEnableCollision(false);
			BulletPool.Add(bullet);
			AvailableIndices.Add(i);
		}
	}
}

AActor* ABulletPool::GetBullet()
{
	if (AvailableIndices.Num() == 0) return nullptr;

	int32 index = AvailableIndices.Pop();
	AActor* bullet = BulletPool[index];

	bullet->SetActorHiddenInGame(false);
	bullet->SetActorEnableCollision(true);

	return bullet;
}

void ABulletPool::ReturnBullet(AActor* bullet)
{
	if (!bullet) return;

	int32 index = BulletPool.Find(bullet);
	if (index == INDEX_NONE) return;

	bullet->SetActorHiddenInGame(true);
	bullet->SetActorEnableCollision(false);
	bullet->SetActorLocation(FVector(0, 0, -10000.f));

	AvailableIndices.Add(index);
}