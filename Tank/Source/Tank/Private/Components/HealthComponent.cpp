#include "Components/HealthComponent.h"
#include "GameFramework/Actor.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;

	AActor* owner = GetOwner();
	if(owner != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("add dynamic success: OnTakeAnyDamage, %s"), *owner->GetName());
		owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::OnOwnerTakeAnyDamage);
	}
}

void UHealthComponent::OnOwnerTakeAnyDamage(AActor* damageActor, float damage, const UDamageType* damageType, AController* instigatedBy, AActor* causer)
{
	if(CurrentHealth <= 0.0f) return;
	UE_LOG(LogTemp, Warning, TEXT("on take any damage succes: %s"), *damageActor->GetName());
	UE_LOG(LogTemp, Warning, TEXT("causer is: %s"), *causer->GetName());
	
	float old = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth - damage, 0.0f, MaxHealth);

	// UE_LOG(LogTemp, Warning, TEXT("on health broadcast: %p"), &OnHealthChanged);
	OnHealthChanged.Broadcast(damageActor, CurrentHealth, CurrentHealth - old);

	if(CurrentHealth <= 0.0f)
	{
		// UE_LOG(LogTemp, Warning, TEXT("causer is: %p"), &OnDeath);
		OnDeath.Broadcast(damageActor);
	}
}