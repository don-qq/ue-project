#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "WeaponBase.generated.h"

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	Rifle			UMETA(DisplayName = "Rifle (Box)"),
	LaserGun		UMETA(DisplayName = "LaserGun (Cylinder)"),
};

UCLASS()
class TEST1_API AWeaponBase : public AActor
{
	GENERATED_BODY()
		
public:
	AWeaponBase();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
		void SetWeaponType(int Number);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
		FTransform GetMuzzleTransform() const;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
		void UpdateWeaponRecoil();

protected:
	void UpdateMeshForType();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* MeshComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
		EWeaponType WeaponType = EWeaponType::Rifle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
		float RecoilVertical = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
		float RecoilHorizontal = 0.08f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
		float RecoilRandomRatio = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
		FVector MuzzleOffset = FVector(40.f, 0.f, 0.f);

	UPROPERTY()
		TArray<UStaticMesh*> StaticMeshs;
};