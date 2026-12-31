#include "Blueprint/PlayerHUDWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UPlayerHUDWidget::SetHealthBarPercent(float percent)
{
	percent = FMath::Clamp(percent, 0.0f, 1.0f);
	ProgressBar_HealthBar->SetPercent(percent);

	FLinearColor color(1.0f - percent, percent, 0.0f, 1.0f);
	ProgressBar_HealthBar->SetFillColorAndOpacity(color);
}

void UPlayerHUDWidget::SetNameText(const TCHAR* name)
{
	TextBlock_Name->SetText(FText::FromString(name));
}