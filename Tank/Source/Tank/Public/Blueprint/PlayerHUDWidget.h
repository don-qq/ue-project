#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;

UCLASS()
class TANK_API UPlayerHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetHealthBarPercent(float percent);
	void SetNameText(const TCHAR* name);

private:
	UPROPERTY(meta=(BindWidget))
	UProgressBar* ProgressBar_HealthBar;

	UPROPERTY(meta=(BindWidget))
	UTextBlock* TextBlock_Name;
};