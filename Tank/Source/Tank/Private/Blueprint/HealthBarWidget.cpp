#include "Blueprint/HealthBarWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UHealthBarWidget::SetProgressBarPercent(float percent)
{
	ProgressBar_HealthBar->SetPercent(FMath::Clamp(percent, 0.0f, 1.0f));
}

void UHealthBarWidget::SetTextBlockName(const TCHAR* name)
{
	TextBlock_Name->SetText(FText::FromString(name));
}