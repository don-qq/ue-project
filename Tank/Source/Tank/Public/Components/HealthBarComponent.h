#pragma once
#include "Components/SceneComponent.h"
#include "HealthBarComponent.generated.h"

class UWidgetComponent;
class UHealthBarWidget;

UCLASS()
class TANK_API UHealthBarComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UHealthBarComponent();
	void ShowActorName(const TCHAR* name);

	void SetMaxHealth(float max, bool resetCurHealth = false) { mMaxHealth = max; UpdateHealthBar(resetCurHealth); }
	void SetCurHealth(float cur) { mCurHealth = cur; UpdateHealthBar(); }
	void SetOverHeight(float height) { OverHeight = height; UpdateHealthBar(); }
	void SetIsVisible(bool b) { mIsVisible = b; UpdateHealthBar(); }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UWidgetComponent* HealthBarWidgetComp;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UHealthBarWidget> HealthBarWidgetClass;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	UHealthBarWidget* HealthBarWidget;

	UPROPERTY(EditAnywhere, Category = "UI")
	float OverHeight = 120.0f;

private:
	void UpdateHealthBar(bool resetCurHealth = false);

	float mMaxHealth = 0.0f;
	float mCurHealth = 0.0f;
	bool mIsVisible = true;
};