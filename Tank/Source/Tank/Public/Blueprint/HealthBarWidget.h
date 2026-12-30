#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBarWidget.generated.h"

class UProgressBar;

UCLASS()
class TANK_API UHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetProgressBarPercent(float percent);

protected:
	UPROPERTY(meta=(BindWidget))
	UProgressBar* HealthBar;
};