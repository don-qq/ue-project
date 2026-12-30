#include "Blueprint/HealthBarWidget.h"
#include "Components/ProgressBar.h"

void UHealthBarWidget::SetProgressBarPercent(float percent)
{
	if(HealthBar) HealthBar->SetPercent(FMath::Clamp(percent, 0.0f, 1.0f));
}