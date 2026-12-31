#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBarWidget.generated.h"

class UProgressBar;
class UTextBlock;

UCLASS()
class TANK_API UHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetProgressBarPercent(float percent);
	void SetTextBlockName(const TCHAR* name);

protected:
	UPROPERTY(meta=(BindWidget))
	UProgressBar* ProgressBar_HealthBar;

	UPROPERTY(meta=(BindWidget))
	UTextBlock* TextBlock_Name;
};