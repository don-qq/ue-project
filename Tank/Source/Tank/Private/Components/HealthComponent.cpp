#include "Components/HealthComponent.h"
#include "GameFramework/Actor.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	mCurrentHealth = MaxHealth;

	AActor* owner = GetOwner();
	if(owner != nullptr)
	{
		owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::OnOwnerTakeAnyDamage);
	}
}

void UHealthComponent::OnOwnerTakeAnyDamage(AActor* damageActor, float damage, const UDamageType* damageType, AController* instigatedBy, AActor* causer)
{
	if(mCurrentHealth <= 0.0f) return;
	
	float old = mCurrentHealth;
	mCurrentHealth = FMath::Clamp(mCurrentHealth - damage, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(damageActor, mCurrentHealth, mCurrentHealth - old);

	if(mCurrentHealth <= 0.0f)
	{
		OnDeath.Broadcast(damageActor);
	}
}